/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — MpiEnvironment and ParallelDispatcher bridge
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * ========================================================================== */

#include "mosaiq/lindhard/concurrency/MpiEnvironment.hpp"
#include "mosaiq/lindhard/concurrency/ParallelDispatcher.hpp"

#include "lindhard/concurrency/detail/KokkosBackend.hpp"
#include "lindhard/concurrency/detail/MpiBackend.hpp"

#include <stdexcept>
#include <vector>

namespace mosaiq::lindhard::concurrency {
namespace {

MpiEnvironment* g_instance = nullptr;

}  // namespace

struct MpiEnvironment::Impl {
    detail::WorldCommunicator world{};
    bool owns_finalize{false};
};

MpiEnvironment::MpiEnvironment(int& argc, char**& argv, bool start_kokkos)
{
    if (g_instance != nullptr) {
        throw std::logic_error("MpiEnvironment: singleton already constructed");
    }
    impl_ = new Impl{};
    impl_->owns_finalize = detail::start_mpi(argc, argv);
    if (start_kokkos) {
        detail::start_kokkos();
    }
    g_instance = this;
}

MpiEnvironment::~MpiEnvironment()
{
    detail::stop_kokkos();
    if (impl_->owns_finalize) {
        detail::stop_mpi();
    }
    g_instance = nullptr;
    delete impl_;
}

bool MpiEnvironment::available() noexcept
{
#ifdef MOSAIQ_LINDHARD_HAS_MPI
    return true;
#else
    return false;
#endif
}

MpiEnvironment* MpiEnvironment::current() noexcept
{
    return g_instance;
}

const IMpiCommunicator& MpiEnvironment::world_comm() const noexcept
{
    return impl_->world;
}

int MpiEnvironment::rank() const noexcept
{
    return impl_->world.rank();
}

int MpiEnvironment::size() const noexcept
{
    return impl_->world.size();
}

int MpiEnvironment::host_threads() const noexcept
{
    return detail::kokkos_threads();
}

std::string_view MpiEnvironment::host_backend() const noexcept
{
    return detail::kokkos_backend_name();
}

void MpiEnvironment::abort(int code) const
{
    detail::abort_mpi(code);
}

DistributedKPointMesh::DistributedKPointMesh(std::size_t count, int ranks)
    : count_{count}
    , ranks_{ranks}
{
    if (ranks <= 0) {
        throw std::invalid_argument("DistributedKPointMesh: ranks must be positive");
    }
}

IndexRange DistributedKPointMesh::local_range(int rank) const
{
    if (rank < 0 || rank >= ranks_) {
        throw std::out_of_range("DistributedKPointMesh: rank out of range");
    }
    const auto p = static_cast<std::size_t>(ranks_);
    const auto r = static_cast<std::size_t>(rank);
    return IndexRange{count_ * r / p, count_ * (r + 1) / p};
}

int DistributedKPointMesh::owner(std::size_t k) const
{
    if (k >= count_) {
        throw std::out_of_range("DistributedKPointMesh: index out of range");
    }
    for (int r = 0; r < ranks_; ++r) {
        const IndexRange range = local_range(r);
        if (k >= range.begin && k < range.end) {
            return r;
        }
    }
    throw std::logic_error("DistributedKPointMesh: unowned index");
}

int ParallelDispatcher::ranks() const noexcept
{
    const MpiEnvironment* env = MpiEnvironment::current();
    return (backend_ == Backend::MpiKokkos && env != nullptr) ? env->size() : 1;
}

bool ParallelDispatcher::uses_kokkos() const noexcept
{
    return backend_ != Backend::Serial && detail::kokkos_running();
}

void ParallelDispatcher::map_rows(std::size_t rows,
                                  std::size_t width,
                                  std::span<double> out,
                                  const RowKernel& kernel) const
{
    if (width == 0 || out.size() != rows * width) {
        throw std::invalid_argument("ParallelDispatcher: row buffer size mismatch");
    }
    if (rows == 0) {
        return;
    }
    const int p = ranks();
    const int me = p > 1 ? MpiEnvironment::current()->rank() : 0;
    const DistributedKPointMesh mesh{rows, p};
    const IndexRange local = mesh.local_range(me);

    if (uses_kokkos()) {
        detail::map_rows_kokkos_host(local, rows, width, out.data(), kernel);
    } else {
        detail::map_rows_serial(local, width, out.data(), kernel);
    }

    if (p > 1) {
        std::vector<std::size_t> offsets(static_cast<std::size_t>(p) + 1, 0);
        for (int r = 0; r < p; ++r) {
            offsets[static_cast<std::size_t>(r) + 1] = mesh.local_range(r).end * width;
        }
        detail::allgather_blocks(out.data(), offsets);
    }
}

DistributedKOmegaMesh::DistributedKOmegaMesh(std::size_t n_k, std::size_t n_w, int ranks)
    : n_k_{n_k}
    , n_w_{n_w}
    , ranks_{ranks}
{
    if (ranks <= 0) {
        throw std::invalid_argument("DistributedKOmegaMesh: ranks must be positive");
    }
    const auto p = static_cast<std::size_t>(ranks);
    // Whole k rows per rank while that keeps the imbalance under 3%.
    split_w_ = p > 1 && n_w > 1 && (n_k % p != 0) && (n_k < 32 * p);
}

IndexRange DistributedKOmegaMesh::local_range(int rank) const
{
    if (split_w_) {
        return DistributedKPointMesh{n_k_ * n_w_, ranks_}.local_range(rank);
    }
    const IndexRange r = DistributedKPointMesh{n_k_, ranks_}.local_range(rank);
    return IndexRange{r.begin * n_w_, r.end * n_w_};
}

void ParallelDispatcher::map_kw(std::size_t n_k,
                                std::size_t n_w,
                                std::size_t width,
                                std::span<double> out,
                                const CellKernel& kernel) const
{
    if (width == 0 || out.size() != n_k * n_w * width) {
        throw std::invalid_argument("ParallelDispatcher: cell buffer size mismatch");
    }
    if (out.empty()) {
        return;
    }
    const int p = ranks();
    const int me = p > 1 ? MpiEnvironment::current()->rank() : 0;
    const DistributedKOmegaMesh mesh{n_k, n_w, p};
    const IndexRange local = mesh.local_range(me);
    if (uses_kokkos()) {
        detail::map_kw_kokkos_host(local, n_k, n_w, width, out.data(), kernel);
    } else {
        detail::map_kw_serial(local, n_w, width, out.data(), kernel);
    }
    if (p > 1) {
        std::vector<std::size_t> offsets(static_cast<std::size_t>(p) + 1, 0);
        for (int r = 0; r < p; ++r) {
            offsets[static_cast<std::size_t>(r) + 1] = mesh.local_range(r).end * width;
        }
        detail::allgather_blocks(out.data(), offsets);
    }
}

bool ParallelDispatcher::kokkos_runtime_available() noexcept
{
#ifdef MOSAIQ_LINDHARD_HAS_KOKKOS
    return true;
#else
    return false;
#endif
}

bool ParallelDispatcher::mpi_runtime_available() noexcept
{
    return MpiEnvironment::available();
}

}  // namespace mosaiq::lindhard::concurrency

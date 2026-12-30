/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE — RAII parallel runtime
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 *
 * Mirrors MosaiQ-Keldysh MpiEnvironment / IMpiCommunicator. Following
 * docs/08 §6.4, the Kokkos runtime starts after MPI and stops before it.
 * Without the backends this is a stub with rank 0 / size 1.
 * ========================================================================== */

#pragma once

#include <string_view>

namespace mosaiq::lindhard::concurrency {

class IMpiCommunicator {
public:
    virtual ~IMpiCommunicator() = default;

    [[nodiscard]] virtual int rank() const noexcept = 0;
    [[nodiscard]] virtual int size() const noexcept = 0;
};

/// Process-wide runtime lifetime. Construct once in `main`.
class MpiEnvironment {
public:
    MpiEnvironment(int& argc, char**& argv, bool start_kokkos = true);
    ~MpiEnvironment();

    MpiEnvironment(const MpiEnvironment&) = delete;
    MpiEnvironment& operator=(const MpiEnvironment&) = delete;
    MpiEnvironment(MpiEnvironment&&) = delete;
    MpiEnvironment& operator=(MpiEnvironment&&) = delete;

    [[nodiscard]] static bool available() noexcept;
    [[nodiscard]] static MpiEnvironment* current() noexcept;

    [[nodiscard]] const IMpiCommunicator& world_comm() const noexcept;
    [[nodiscard]] int rank() const noexcept;
    [[nodiscard]] int size() const noexcept;
    [[nodiscard]] int host_threads() const noexcept;
    [[nodiscard]] std::string_view host_backend() const noexcept;

    /// Stops every rank when one rank fails inside a collective region.
    [[noreturn]] void abort(int code) const;

private:
    struct Impl;
    Impl* impl_{nullptr};
};

}  // namespace mosaiq::lindhard::concurrency

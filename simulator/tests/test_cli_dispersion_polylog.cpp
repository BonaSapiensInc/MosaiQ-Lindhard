/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * * This software is licensed under the MosaiQ-Lindhard Source Code License Agreement.
 * Free for non-commercial personal and academic research use only.
 * Commercial, governmental, and public institutional use requires a
 * separate paid license. See LICENSE file for details.
 * * Contact: kim.ingee@bonasapiens.com
 * ========================================================================== */

/// CLI contract for scalar dispersion and PolyLog quarantine.
/// Dispersion stays at 6 columns. PolyLog zeros stay in their own file and only
/// on explicit request. A Zeta scalar run must not write PolyLog chi values.

#include <cassert>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <sstream>
#include <string>
#include <string_view>
#include <vector>

namespace {

namespace fs = std::filesystem;

[[nodiscard]] std::string shell_quote(const fs::path& path)
{
    std::string quoted{"'"};
    for (const char ch : path.string()) {
        if (ch == '\'') {
            quoted += "'\\''";
        } else {
            quoted += ch;
        }
    }
    quoted += '\'';
    return quoted;
}

[[nodiscard]] int run_cli(const fs::path& simulator,
                          const fs::path& workdir,
                          std::string_view args)
{
    const std::string command = "cd " + shell_quote(workdir) + " && " +
                                shell_quote(simulator) + " " + std::string(args);
    const int status = std::system(command.c_str());
    if (status == -1) {
        return -1;
    }
    return status;
}

[[nodiscard]] std::vector<std::string> data_rows(const fs::path& path)
{
    std::ifstream in(path);
    assert(in && "cannot open CLI output");
    std::vector<std::string> rows;
    std::string line;
    while (std::getline(in, line)) {
        if (line.empty() || line.front() == '#') {
            continue;
        }
        rows.push_back(line);
    }
    return rows;
}

[[nodiscard]] std::size_t column_count(const std::string& row)
{
    std::istringstream in(row);
    std::string token;
    std::size_t count = 0;
    while (in >> token) {
        ++count;
    }
    return count;
}

[[nodiscard]] std::string header_text(const fs::path& path)
{
    std::ifstream in(path);
    assert(in && "cannot open CLI header");
    std::ostringstream out;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.front() != '#') {
            break;
        }
        out << line << '\n';
    }
    return out.str();
}

void require_columns(const fs::path& path, std::size_t expected)
{
    const auto rows = data_rows(path);
    assert(!rows.empty());
    for (const auto& row : rows) {
        assert(column_count(row) == expected);
    }
}

[[nodiscard]] std::string file_bytes(const fs::path& path)
{
    std::ifstream in(path, std::ios::binary);
    assert(in && "cannot open CLI output for byte identity");
    return std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
}

}  // namespace

int main(int argc, char* argv[])
{
    assert(argc == 2 && "usage: test_cli_dispersion_polylog <mosaiq_simulator>");
    const fs::path simulator = fs::absolute(argv[1]);
    assert(fs::exists(simulator));

    const fs::path workdir =
        fs::temp_directory_path() / "mosaiq_lindhard_cli_dispersion_polylog";
    fs::remove_all(workdir);
    fs::create_directories(workdir / "output");

    const int zeta_status = run_cli(
        simulator,
        workdir,
        "--scalar-diagnostic --pathway zeta-rpa --gamma 100 2.0 10000");
    assert(zeta_status == 0);

    const fs::path dispersion = workdir / "output" / "output_zeta_rpa_dispersion.dat";
    const fs::path zeta_scalar = workdir / "output" / "output_zeta_rpa_scalar.dat";
    const fs::path polylog_roots = workdir / "output" / "output_polylog_rpa_roots.dat";
    const fs::path polylog_scalar = workdir / "output" / "output_polylog_rpa_scalar.dat";

    assert(fs::exists(dispersion));
    assert(fs::exists(zeta_scalar));
    assert(!fs::exists(polylog_roots));
    assert(!fs::exists(polylog_scalar));

    const std::string dispersion_header = header_text(dispersion);
    assert(dispersion_header.find("q omega_RPA omega_Zeta ImEps_RPA ImEps_Zeta BohmGross") !=
           std::string::npos);
    assert(dispersion_header.find("omega_PolyLog") == std::string::npos);
    assert(dispersion_header.find("ImEps_PL") == std::string::npos);
    require_columns(dispersion, 6);

    const std::string zeta_header = header_text(zeta_scalar);
    assert(zeta_header.find("ReChiZeta ImChiZeta Wzeta") != std::string::npos);
    assert(zeta_header.find("ReChiPL") == std::string::npos);
    assert(zeta_header.find("PolyLog") == std::string::npos);
    require_columns(zeta_scalar, 11);

    const std::string zeta_bytes_before = file_bytes(zeta_scalar);
    assert(!zeta_bytes_before.empty());

    const int polylog_status = run_cli(
        simulator,
        workdir,
        "--scalar-diagnostic --pathway polylog-rpa --gamma 100 2.0 10000");
    assert(polylog_status == 0);

    assert(fs::exists(dispersion));
    assert(fs::exists(polylog_roots));
    assert(fs::exists(polylog_scalar));
    assert(fs::exists(zeta_scalar));
    assert(file_bytes(zeta_scalar) == zeta_bytes_before);

    const std::string dispersion_header_after = header_text(dispersion);
    assert(dispersion_header_after.find("q omega_RPA omega_Zeta ImEps_RPA ImEps_Zeta BohmGross") !=
           std::string::npos);
    assert(dispersion_header_after.find("omega_PolyLog") == std::string::npos);
    assert(dispersion_header_after.find("ImEps_PL") == std::string::npos);
    require_columns(dispersion, 6);

    const std::string roots_header = header_text(polylog_roots);
    assert(roots_header.find("not plasmons") != std::string::npos);
    assert(roots_header.find(
               "q omega_root ImEps upward_zeros width_over_omega omega_over_omega_p s "
               "evaluator_error status") != std::string::npos);
    require_columns(polylog_roots, 9);

    const std::string polylog_header = header_text(polylog_scalar);
    assert(polylog_header.find("ReChiPL ImChiPL s") != std::string::npos);
    require_columns(polylog_scalar, 11);

    const std::string zeta_header_after = header_text(zeta_scalar);
    assert(zeta_header_after.find("ReChiZeta ImChiZeta Wzeta") != std::string::npos);
    assert(zeta_header_after.find("ReChiPL") == std::string::npos);
    assert(zeta_header_after.find("PolyLog") == std::string::npos);
    require_columns(zeta_scalar, 11);

    fs::remove_all(workdir);
    std::cout << "CLI dispersion layout and PolyLog root-file contract OK.\n";
    return 0;
}

/* ==========================================================================
 * MOSAIQ-LINDHARD ENGINE
 * Copyright (c) 2026 Bona Sapiens, Inc. All rights reserved.
 * * This software is licensed under the MosaiQ-Lindhard Source Code License Agreement.
 * Free for non-commercial personal and academic research use only.
 * Commercial, governmental, and public institutional use requires a
 * separate paid license. See LICENSE file for details.
 * * Contact: kim.ingee@bonasapiens.com
 * ========================================================================== */

/// CLI contract for gamma-sweep pathway filenames, copy overwrite, PolyLog
/// refusal, and restoration of the default output_Sq_gamma.dat name.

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

[[nodiscard]] std::string file_bytes(const fs::path& path)
{
    std::ifstream in(path, std::ios::binary);
    assert(in && "cannot open CLI output for byte identity");
    return std::string(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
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

void require_columns(const fs::path& path, std::size_t expected)
{
    const auto rows = data_rows(path);
    assert(!rows.empty());
    for (const auto& row : rows) {
        assert(column_count(row) == expected);
    }
}

void require_pathway_header(const fs::path& path, std::string_view pathway)
{
    const std::string header = header_text(path);
    const std::string needle = std::string("# ResponsePathway = ") + std::string(pathway);
    assert(header.find(needle) != std::string::npos);
}

constexpr std::string_view kTinySweepFlags =
    "--omega-cut 1 --omega-step 0.5 --q-max 0.1 --gamma-sweep 2.0 10";

}  // namespace

int main(int argc, char* argv[])
{
    assert(argc == 2 && "usage: test_cli_gamma_sweep_contract <mosaiq_simulator>");
    const fs::path simulator = fs::absolute(argv[1]);
    assert(fs::exists(simulator));

    const fs::path workdir =
        fs::temp_directory_path() / "mosaiq_lindhard_cli_gamma_sweep_contract";
    fs::remove_all(workdir);
    fs::create_directories(workdir / "output");

    const fs::path output_dir = workdir / "output";
    const fs::path default_file = output_dir / "output_Sq_gamma.dat";
    const fs::path standard_file = output_dir / "output_Sq_gamma_standard.dat";
    const fs::path zeta_file = output_dir / "output_Sq_gamma_zeta.dat";
    const fs::path experimental_file = output_dir / "output_Sq_gamma_zeta_experimental.dat";

    const int polylog_status = run_cli(
        simulator,
        workdir,
        std::string("--pathway polylog-rpa ") + std::string(kTinySweepFlags));
    assert(polylog_status != 0);
    assert(polylog_status != -1);
    assert(!fs::exists(default_file));
    assert(!fs::exists(standard_file));
    assert(!fs::exists(zeta_file));
    assert(!fs::exists(experimental_file));

    const int zeta_status = run_cli(
        simulator,
        workdir,
        std::string("--pathway zeta-rpa ") + std::string(kTinySweepFlags));
    assert(zeta_status == 0);
    assert(fs::exists(default_file));
    assert(fs::exists(zeta_file));
    assert(!fs::exists(standard_file));
    assert(!fs::exists(experimental_file));
    require_pathway_header(default_file, "ZetaRPA");
    require_pathway_header(zeta_file, "ZetaRPA");
    require_columns(default_file, 5);
    require_columns(zeta_file, 5);
    assert(file_bytes(default_file) == file_bytes(zeta_file));

    const std::string zeta_copy_bytes = file_bytes(zeta_file);
    assert(!zeta_copy_bytes.empty());

    const int zeta_overwrite_status = run_cli(
        simulator,
        workdir,
        std::string("--pathway zeta-rpa ") + std::string(kTinySweepFlags));
    assert(zeta_overwrite_status == 0);
    assert(file_bytes(default_file) == file_bytes(zeta_file));
    assert(file_bytes(zeta_file) == zeta_copy_bytes);

    const int standard_status = run_cli(
        simulator,
        workdir,
        std::string("--pathway standard-rpa ") + std::string(kTinySweepFlags));
    assert(standard_status == 0);
    assert(fs::exists(default_file));
    assert(fs::exists(standard_file));
    assert(fs::exists(zeta_file));
    require_pathway_header(default_file, "StandardRPA");
    require_pathway_header(standard_file, "StandardRPA");
    require_columns(default_file, 4);
    require_columns(standard_file, 4);
    assert(file_bytes(default_file) == file_bytes(standard_file));
    assert(file_bytes(default_file) != zeta_copy_bytes);
    assert(file_bytes(zeta_file) == zeta_copy_bytes);

    fs::copy_file(zeta_file, default_file, fs::copy_options::overwrite_existing);
    assert(file_bytes(default_file) == zeta_copy_bytes);
    require_pathway_header(default_file, "ZetaRPA");

    const int experimental_status = run_cli(
        simulator,
        workdir,
        std::string("--pathway zeta-rpa-experimental ") + std::string(kTinySweepFlags));
    assert(experimental_status == 0);
    assert(fs::exists(default_file));
    assert(fs::exists(experimental_file));
    require_pathway_header(default_file, "ZetaRPA_Experimental");
    require_pathway_header(experimental_file, "ZetaRPA_Experimental");
    require_columns(default_file, 5);
    require_columns(experimental_file, 5);
    assert(file_bytes(default_file) == file_bytes(experimental_file));
    assert(file_bytes(zeta_file) == zeta_copy_bytes);

    fs::remove_all(workdir);
    std::cout << "CLI gamma-sweep pathway, overwrite, and restore contract OK.\n";
    return 0;
}

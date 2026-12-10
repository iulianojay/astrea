

# File main.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**trace**](dir_e30098dbada9bbfb44888190c04e2af0.md) **>** [**trace**](dir_f04035ba8afac2675c737f654641e7b5.md) **>** [**drivers**](dir_ede4f445fc3b272c23592e211659caf8.md) **>** [**main.cpp**](main_8cpp.md)

[Go to the documentation of this file](main_8cpp.md)


```C++
/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2025-2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <cstdio>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <set>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

#ifdef _WIN32
#include <io.h>
#else
#include <unistd.h>
#endif

#include <trace/analysis/analysis.hpp>
#include <trace/trace.hpp>

using namespace astrea;
using namespace trace;

namespace {

bool stdout_is_terminal()
{
#ifdef _WIN32
    return _isatty(_fileno(stdout)) != 0;
#else
    return isatty(fileno(stdout)) != 0;
#endif
}

void print_usage(std::ostream& out) { out << "Usage: trace <config.json>\n       trace --help\n"; }

void print_help()
{
    print_usage(std::cout);
    std::cout << R"(
Runs a coverage and revisit analysis described by a JSON configuration file: propagates a Walker
constellation, finds when its sensors can see a grid of ground points, and reports revisit statistics.

The configuration has these blocks:
  analysis        Analysis window and time step: sim_time_days, resolution_min, epoch
  constellation   Walker constellation: altitude_km, inclination_deg, n_sats, n_planes, phasing,
                  anchor_raan_deg, anchor_true_anomaly_deg
  sensors         Sensors carried by every satellite: name, fov, and an optional boresight
  grounds         Ground grid, over a latitude/longitude box or named countries and oceans
  output          What to save and where: outdir, db_name, print_progress, save_results, run_plotter
  monte_carlo     Optional sweep over values of any of the settings above

Relative paths in the configuration are resolved against the working directory.

Examples:       )"
              << (std::filesystem::path(_TRACE_ROOT_) / "examples").string() << R"(
Documentation:  https://iulianojay.github.io/astrea/tools/trace/
)";
}

} // namespace

int main(int argc, char* argv[])
{
    if (argc == 2 && (std::string(argv[1]) == "--help" || std::string(argv[1]) == "-h")) {
        print_help();
        return 0;
    }
    if (argc != 2) {
        print_usage(std::cerr);
        std::cerr << "Run 'trace --help' for more information.\n";
        return 1;
    }

    const std::string path = argv[1];
    std::ifstream f(path);
    if (!f) {
        std::cerr << "[trace] Error: cannot open config file: " << path << "\n";
        return 1;
    }

    nlohmann::json root;
    std::vector<MonteCarloRun> runs;
    std::vector<TraceConfig> configs;
    try {
        root = nlohmann::json::parse(f);
        runs = expand_monte_carlo(root);
        // Build every config before running anything so a bad value fails fast, not hours into a sweep.
        for (const auto& run : runs) {
            configs.emplace_back(run.config);
        }
    }
    catch (const std::exception& e) {
        std::cerr << "[trace] Error: invalid config " << path << ": " << e.what() << "\n";
        return 1;
    }

    const bool isMonteCarlo = !runs.front().parameters.empty();
    if (isMonteCarlo) { std::cout << "[trace] Monte Carlo: " << runs.size() << " runs" << std::endl; }

    // Every run of a sweep writes to the same database, so each database is replaced once, before any run, and the
    // input file is kept with the results it produced.
    std::set<std::filesystem::path> outdirs;
    std::set<std::filesystem::path> databases;
    std::set<std::filesystem::path> summaryDatabases;
    for (const auto& config : configs) {
        const auto& output = config.outputSettings;
        if (!output.saveResults) { continue; }
        outdirs.insert(output.outdir);
        databases.insert(std::filesystem::path(output.outdir) / output.dbName);
        if (output.runPlotter) { summaryDatabases.insert(std::filesystem::path(output.outdir) / output.dbName); }
    }
    try {
        for (const auto& outdir : outdirs) {
            if (isMonteCarlo) {
                // Results of an earlier sweep written with one directory per run would otherwise sit beside these
                const auto removed = clear_previous_monte_carlo_results(outdir);
                if (removed > 0) {
                    std::cout << "[trace] Removed " << removed << " results from a previous Monte Carlo sweep" << std::endl;
                }
            }
            std::filesystem::create_directories(outdir);
            const std::filesystem::path copy = outdir / std::filesystem::path(path).filename();
            if (!std::filesystem::exists(copy) || !std::filesystem::equivalent(path, copy)) {
                std::filesystem::copy_file(path, copy, std::filesystem::copy_options::overwrite_existing);
            }
        }
        for (const auto& database : databases) {
            for (const char* suffix : { "", "-wal", "-shm" }) {
                std::filesystem::remove(database.string() + suffix);
            }
        }
    }
    catch (const std::exception& e) {
        std::cerr << "[trace] Error: cannot prepare the output directory: " << e.what() << "\n";
        return 1;
    }

    // Each run's progress line overwrites the previous one on a terminal, unless the run prints progress of its own
    const bool isTerminal = stdout_is_terminal();
    bool lineOpen         = false;
    const auto endLine    = [&lineOpen]() {
        if (lineOpen) { std::cout << std::endl; }
        lineOpen = false;
    };

    // Runs are sequential because each analysis already uses every core.
    std::size_t nFailed = 0;
    for (const auto& run : runs) {
        try {
            if (isMonteCarlo) {
                const bool overwrite = isTerminal && !configs[run.index].outputSettings.printProgress;
                if (overwrite) { std::cout << "\r\033[K"; }
                else {
                    endLine();
                }
                std::cout << "[trace] Monte Carlo run " << run.index + 1 << "/" << runs.size() << ":";
                for (const auto& [chain, value] : run.parameters) {
                    std::cout << " " << chain << "=" << value;
                }
                if (overwrite) {
                    std::cout << std::flush;
                    lineOpen = true;
                }
                else {
                    std::cout << std::endl;
                }
            }

            RunInfo info;
            info.index   = static_cast<int>(run.index);
            info.config  = run.config;
            info.plotRun = !isMonteCarlo; // A sweep is summarised across runs instead
            for (const auto& [chain, value] : run.parameters) {
                info.parameters[chain] = value;
            }
            run_trace_analysis(configs[run.index], info);
        }
        catch (const std::exception& e) {
            ++nFailed;
            endLine(); // Keep the failed run's line, followed by its error
            std::cerr << "[trace] Error: run " << run.index << " failed: " << e.what() << "\n";
        }
    }
    endLine();

    // Summary plots across runs follow the same switch as the per-run plots.
    if (isMonteCarlo) {
        for (const auto& database : summaryDatabases) {
            plot_monte_carlo_results(database, configs.front().outputSettings.printProgress);
        }
    }

    if (nFailed > 0) {
        std::cerr << "[trace] " << nFailed << " of " << runs.size() << " runs failed\n";
        return 1;
    }
    return 0;
}
```



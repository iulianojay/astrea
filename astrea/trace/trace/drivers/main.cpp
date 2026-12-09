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

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include <nlohmann/json.hpp>

#include <trace/analysis/analysis.hpp>
#include <trace/trace.hpp>

using namespace astrea;
using namespace trace;

namespace {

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
    if (isMonteCarlo) {
        std::cout << "[trace] Monte Carlo: " << runs.size() << " runs" << std::endl;
        try {
            const std::filesystem::path outdir = root.at("output").at("outdir").get<std::string>();
            // A previous sweep's leftovers would otherwise mix with this one, e.g. when it had more points or a run fails.
            const auto removed = clear_previous_monte_carlo_results(outdir);
            if (removed > 0) {
                std::cout << "[trace] Removed " << removed << " results from a previous Monte Carlo sweep" << std::endl;
            }
            std::filesystem::create_directories(outdir);
            std::ofstream manifest(outdir / "monte_carlo_manifest.json");
            manifest << monte_carlo_manifest(runs).dump(4) << "\n";
        }
        catch (const std::exception& e) {
            std::cerr << "[trace] Error: cannot write Monte Carlo manifest: " << e.what() << "\n";
            return 1;
        }
    }

    // Runs are sequential because each analysis already uses every core.
    std::size_t nFailed = 0;
    for (const auto& run : runs) {
        try {
            if (isMonteCarlo) {
                static bool firstCall = true;
                if (firstCall) {
                    firstCall = false;
                    std::cout << std::endl;
                }
                std::cout << "\r[trace] Monte Carlo run " << run.index + 1 << "/" << runs.size() << ":";
                for (const auto& [chain, value] : run.parameters) {
                    std::cout << " " << chain << "=" << value;
                }
                std::cout << std::endl;
            }
            run_trace_analysis(configs[run.index]);
        }
        catch (const std::exception& e) {
            ++nFailed;
            std::cerr << "[trace] Error: run " << run.index << " failed: " << e.what() << "\n";
        }
    }

    // Summary plots across runs follow the same switch as the per-run plots.
    if (isMonteCarlo) {
        const auto& output = root.at("output");
        if (output.at("save_results").get<bool>() && output.at("run_plotter").get<bool>()) {
            plot_monte_carlo_results(output.at("outdir").get<std::string>(), output.at("print_progress").get<bool>());
        }
    }

    if (nFailed > 0) {
        std::cerr << "[trace] " << nFailed << " of " << runs.size() << " runs failed\n";
        return 1;
    }
    return 0;
}

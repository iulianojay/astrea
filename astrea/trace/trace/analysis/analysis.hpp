/**
 * @file analysis.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for trace analysis functions in the astrea trace library.
 * @date 2025-08-03
 *
 * @copyright Copyright (c) 2025-2026 Jay Iuliano
 *
 * The GNU Lesser General Public License (LGPL)
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 *
 */
#pragma once

#include <filesystem>

#include <nlohmann/json.hpp>

#include <trace/analysis/TraceConfig.hpp>
#include <trace/analysis/stats/AccessStats.hpp>
#include <trace/analysis/stats/FoldsOfCoverage.hpp>
#include <trace/risesets/AccessArray.hpp>

namespace astrea {
namespace trace {

/**
 * @brief Aggregated results returned by run_trace_analysis.
 */
struct AnalysisResult {
    AccessArray accesses;  //!< Array of access events
    AccessStats stats;     //!< Statistics of the access events
    FoldsOfCoverage folds; //!< Folds of coverage
};

/**
 * @brief Identifies one run of an analysis in its results database.
 */
struct RunInfo {
    int index                 = 0;                        //!< Run number; 0 for an analysis without a sweep
    nlohmann::json parameters = nlohmann::json::object(); //!< Swept lookup chains and their values for this run
    nlohmann::json config;                                //!< The complete configuration of the run, as given
    bool plotRun = true;                                  //!< Whether to plot this run's maps when plotting is enabled
};

/**
 * @brief Run a full trace analysis (propagation + access + statistics) from a TraceConfig.
 *
 * Builds the constellation, attaches sensors, builds the coverage grid, propagates the satellites, runs the access
 * analyzer, and returns the aggregated statistics. When the configuration saves results, they are written to its
 * database as run `run.index`, replacing any earlier results of that run but leaving other runs in place, and the
 * run's maps are plotted if enabled.
 *
 * @param config The TraceConfig containing all settings for the analysis.
 * @param run Which run this is, recorded with the results.
 */
AnalysisResult run_trace_analysis(const TraceConfig& config, const RunInfo& run = {});

/**
 * @brief Plot summary metrics across a Monte Carlo sweep by running pytrace/monte_carlo.py on its results database.
 *
 * Plots and a summary CSV are written to a "plots" directory next to the database. Failures are reported to stderr
 * rather than thrown.
 *
 * @param dbPath The results database holding every run of the sweep.
 * @param printProgress Whether to print the command and timing.
 */
void plot_monte_carlo_results(const std::filesystem::path& dbPath, const bool printProgress);

} // namespace trace
} // namespace astrea

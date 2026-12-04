/**
 * @file MonteCarlo.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Expands a trace configuration with a "monte_carlo" block into one configuration per parameter combination.
 * @date 2026-12-03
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

#include <cstddef>
#include <filesystem>
#include <string>
#include <utility>
#include <vector>

#include <nlohmann/json.hpp>

namespace astrea {
namespace trace {

/**
 * @brief One fully resolved configuration produced by expand_monte_carlo.
 */
struct MonteCarloRun {
    std::size_t index;                                          //!< Position of this run in the sweep
    nlohmann::json config;                                      //!< Complete trace config with the "monte_carlo" block removed
    std::vector<std::pair<std::string, nlohmann::json>> parameters; //!< Swept (lookup chain, value) pairs for this run
};

/**
 * @brief Expand a trace config into one config per combination of the values in its "monte_carlo" block.
 *
 * The block maps a lookup chain to an array of candidate values:
 *
 *     "monte_carlo": {
 *         "constellation-altitude_km": [550, 555, 560],
 *         "sensors-fov-half_cross_track_deg": [10, 11, 12]
 *     }
 *
 * A uniform list can be written as a range instead of an array. The end is included when it falls on a step, and the
 * values are integers when start, end and spacing are all integers:
 *
 *     "constellation-altitude_km": { "start": 500, "end": 600, "spacing": 10 }   // [500, 510, ..., 600]
 *
 * Every combination is run (the Cartesian product, 9 runs above). Chain segments are separated by '-' and walk the
 * config the same way the keys are nested. Through an array, a numeric segment selects that element
 * ("sensors-0-name"); any other segment applies to every element that contains the rest of the path, so
 * "sensors-fov-half_cross_track_deg" updates every rectangular sensor and skips circular ones.
 *
 * Every chain must match something in the base config, so a mistyped key is an error rather than a silently ignored sweep.
 * The block is expanded once, as written: chains cannot reach into the block itself, and a swept value that happens
 * to contain a "monte_carlo" key is inserted verbatim rather than expanded again.
 * Combinations are ordered by chain (alphabetically) with the last chain varying fastest.
 *
 * When the block is absent or empty, a single run holding the unmodified config is returned. Otherwise each run's
 * "output.outdir" becomes "<outdir>/run_NNNN" so runs never overwrite each other.
 *
 * @param baseConfig The parsed trace config, optionally containing a "monte_carlo" block.
 * @return std::vector<MonteCarloRun> The runs to execute, in order.
 * @throws std::runtime_error If the block is malformed or a chain matches nothing.
 */
std::vector<MonteCarloRun> expand_monte_carlo(const nlohmann::json& baseConfig);

/**
 * @brief Delete the output of a previous sweep so a smaller or failed sweep cannot be mixed with stale results.
 *
 * Conservative by design: it reads "<outdir>/monte_carlo_manifest.json" and removes only the "run_NNNN" directories
 * that manifest lists, plus the "monte_carlo_*.png" and "monte_carlo_summary.csv" files in "<outdir>/plots".
 * Anything else in the directory is left alone, and nothing is removed when there is no readable manifest.
 *
 * @param outdir The base output directory of the sweep.
 * @return std::size_t Number of run directories and plot files removed.
 */
std::size_t clear_previous_monte_carlo_results(const std::filesystem::path& outdir);

/**
 * @brief Summarize a sweep as JSON so each run's output directory can be traced back to its parameter values.
 *
 * @param runs The runs returned by expand_monte_carlo.
 * @return nlohmann::json {"runs": [{"run": i, "outdir": "...", "parameters": {chain: value, ...}}, ...]}
 */
nlohmann::json monte_carlo_manifest(const std::vector<MonteCarloRun>& runs);

} // namespace trace
} // namespace astrea

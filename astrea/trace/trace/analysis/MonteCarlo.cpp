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

#include <trace/analysis/MonteCarlo.hpp>

#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <limits>
#include <sstream>
#include <stdexcept>

namespace astrea {
namespace trace {

namespace {

constexpr const char* MONTE_CARLO_KEY = "monte_carlo";
constexpr const char* LEGACY_KEY      = "monte-carlo";
constexpr const char* MANIFEST_NAME   = "monte_carlo_manifest.json";

std::vector<std::string> split_chain(const std::string& chain)
{
    std::vector<std::string> segments;
    std::stringstream stream(chain);
    std::string segment;
    while (std::getline(stream, segment, '-')) {
        if (segment.empty()) { throw std::runtime_error("monte_carlo: empty segment in lookup chain '" + chain + "'"); }
        segments.push_back(segment);
    }
    if (segments.empty()) { throw std::runtime_error("monte_carlo: empty lookup chain"); }
    return segments;
}

bool is_index(const std::string& segment)
{
    return std::all_of(segment.begin(), segment.end(), [](const unsigned char c) { return std::isdigit(c); });
}

/// Replace every value the chain reaches from depth onward and return how many were replaced.
std::size_t assign(nlohmann::json& node, const std::vector<std::string>& chain, const std::size_t depth, const nlohmann::json& value)
{
    if (depth == chain.size()) {
        node = value;
        return 1;
    }

    const std::string& segment = chain[depth];
    if (node.is_array()) {
        if (is_index(segment)) {
            const std::size_t index = std::stoull(segment);
            return index < node.size() ? assign(node[index], chain, depth + 1, value) : 0;
        }
        std::size_t replaced = 0;
        for (auto& element : node) { replaced += assign(element, chain, depth, value); }
        return replaced;
    }
    if (node.is_object() && node.contains(segment)) { return assign(node[segment], chain, depth + 1, value); }
    return 0;
}

/// Largest number of values a single {start, end, spacing} range may expand to, to catch a mistyped spacing early.
constexpr std::size_t MAX_RANGE_VALUES = 1'000'000;

/// Expand {"start": a, "end": b, "spacing": d} into the inclusive uniform list a, a+d, a+2d, ... up to b.
/// Values are integers when all three fields are integers, so integer-valued settings (e.g. n_sats) stay integers.
nlohmann::json expand_range(const std::string& chain, const nlohmann::json& range)
{
    const auto fail = [&](const std::string& reason) { return std::runtime_error("monte_carlo: '" + chain + "' " + reason); };

    constexpr std::array<const char*, 3> fields = { "start", "end", "spacing" };
    for (const char* field : fields) {
        if (!range.contains(field) || !range.at(field).is_number()) { throw fail(std::string("range needs a numeric '") + field + "'"); }
    }
    if (range.size() != fields.size()) { throw fail("range accepts only 'start', 'end' and 'spacing'"); }

    const double start   = range.at("start").get<double>();
    const double end     = range.at("end").get<double>();
    const double spacing = range.at("spacing").get<double>();
    if (spacing == 0.0) { throw fail("range spacing cannot be zero"); }
    if ((end - start) * spacing < 0.0) { throw fail("range spacing has the wrong sign to get from start to end"); }

    // The tolerance keeps an end that is an exact multiple of the spacing from being dropped by rounding error.
    const double steps = (end - start) / spacing;
    const double count = std::floor(steps + 1e-9 * std::max(1.0, std::abs(steps))) + 1.0;
    if (count > static_cast<double>(MAX_RANGE_VALUES)) { throw fail("range expands to too many values"); }

    const bool integral = range.at("start").is_number_integer() && range.at("end").is_number_integer() &&
                          range.at("spacing").is_number_integer();
    nlohmann::json values = nlohmann::json::array();
    for (std::size_t ii = 0; ii < static_cast<std::size_t>(count); ++ii) {
        if (integral) { values.push_back(range.at("start").get<std::int64_t>() + static_cast<std::int64_t>(ii) * range.at("spacing").get<std::int64_t>()); }
        else {
            // Multiplying rather than accumulating avoids drift; 12 significant digits drops representation noise (0.30000000000000004).
            std::array<char, 40> text{};
            std::snprintf(text.data(), text.size(), "%.12g", start + static_cast<double>(ii) * spacing);
            values.push_back(std::strtod(text.data(), nullptr));
        }
    }
    return values;
}

/// The candidate values for one chain: either an explicit array or a {start, end, spacing} range.
nlohmann::json candidate_values(const std::string& chain, const nlohmann::json& spec)
{
    const nlohmann::json values = spec.is_object() ? expand_range(chain, spec) : spec;
    if (!values.is_array() || values.empty()) {
        throw std::runtime_error("monte_carlo: '" + chain + "' must be a non-empty array of values or a {start, end, spacing} range");
    }
    return values;
}

std::string run_name(const std::size_t index, const std::size_t nRuns)
{
    const std::size_t width = std::max<std::size_t>(4, std::to_string(nRuns - 1).size());
    std::string digits      = std::to_string(index);
    return "run_" + std::string(width - digits.size(), '0') + digits;
}

} // namespace

std::vector<MonteCarloRun> expand_monte_carlo(const nlohmann::json& baseConfig)
{
    // TraceConfig ignores unknown keys, so a misspelt block would otherwise silently run a single unswept config.
    if (baseConfig.contains(LEGACY_KEY)) {
        throw std::runtime_error(std::string("monte_carlo: the block is named '") + MONTE_CARLO_KEY + "', not '" + LEGACY_KEY + "'");
    }

    nlohmann::json base = baseConfig;
    nlohmann::json sweep;
    if (base.contains(MONTE_CARLO_KEY)) {
        sweep = base.at(MONTE_CARLO_KEY);
        base.erase(MONTE_CARLO_KEY);
    }

    if (sweep.is_null() || (sweep.is_object() && sweep.empty())) { return { MonteCarloRun{ 0, base, {} } }; }
    if (!sweep.is_object()) { throw std::runtime_error("monte_carlo: must be an object mapping lookup chains to arrays of values or ranges"); }

    // Validate every chain against the base config up front so a typo fails before any run starts.
    std::vector<std::string> chains;
    std::vector<std::vector<std::string>> segments;
    std::vector<nlohmann::json> axes;
    std::size_t nRuns = 1;
    for (const auto& [chain, spec] : sweep.items()) {
        const nlohmann::json values = candidate_values(chain, spec);
        segments.push_back(split_chain(chain));
        // The block is removed from the base config, so it is expanded exactly once and never targets itself.
        if (segments.back().front() == MONTE_CARLO_KEY) {
            throw std::runtime_error("monte_carlo: '" + chain + "' cannot target the monte_carlo block itself");
        }
        nlohmann::json probe = base;
        if (assign(probe, segments.back(), 0, values.front()) == 0) {
            throw std::runtime_error("monte_carlo: '" + chain + "' does not match anything in the config");
        }
        if (nRuns > std::numeric_limits<std::size_t>::max() / values.size()) {
            throw std::runtime_error("monte_carlo: too many parameter combinations");
        }
        nRuns *= values.size();
        chains.push_back(chain);
        axes.push_back(values);
    }

    const std::filesystem::path baseOutdir = base.at("output").at("outdir").get<std::string>();

    std::vector<MonteCarloRun> runs;
    runs.reserve(nRuns);
    for (std::size_t run = 0; run < nRuns; ++run) {
        MonteCarloRun entry{ run, base, {} };

        // Mixed-radix decode of the run index, last chain fastest.
        std::size_t remainder = run;
        for (std::size_t iChain = chains.size(); iChain-- > 0;) {
            const auto& values = axes[iChain];
            const auto& value  = values[remainder % values.size()];
            remainder /= values.size();
            assign(entry.config, segments[iChain], 0, value);
            entry.parameters.emplace_back(chains[iChain], value);
        }
        std::reverse(entry.parameters.begin(), entry.parameters.end());

        entry.config["output"]["outdir"] = (baseOutdir / run_name(run, nRuns)).string();
        runs.push_back(std::move(entry));
    }
    return runs;
}

std::size_t clear_previous_monte_carlo_results(const std::filesystem::path& outdir)
{
    namespace fs = std::filesystem;
    std::size_t removed = 0;

    nlohmann::json manifest;
    {
        std::ifstream file(outdir / MANIFEST_NAME);
        if (!file) { return 0; }
        manifest = nlohmann::json::parse(file, nullptr, false);
    }
    if (!manifest.is_object() || !manifest.contains("runs") || !manifest.at("runs").is_array()) { return 0; }

    std::error_code ec;
    for (const auto& run : manifest.at("runs")) {
        if (!run.is_object() || !run.contains("outdir") || !run.at("outdir").is_string()) { continue; }
        // The recorded path may be relative to a different working directory, so locate the run by its name.
        const std::string name = fs::path(run.at("outdir").get<std::string>()).filename().string();
        const bool isRunName   = name.size() > 4 && name.starts_with("run_") &&
                               std::all_of(name.begin() + 4, name.end(), [](const unsigned char c) { return std::isdigit(c); });
        if (isRunName && fs::is_directory(outdir / name, ec) && fs::remove_all(outdir / name, ec) > 0) { ++removed; }
    }

    const fs::path plots = outdir / "plots";
    if (fs::is_directory(plots, ec)) {
        for (const auto& entry : fs::directory_iterator(plots, ec)) {
            const std::string name = entry.path().filename().string();
            const bool ours = name == "monte_carlo_summary.csv" || (name.starts_with("monte_carlo_") && name.ends_with(".png"));
            if (ours && entry.is_regular_file(ec) && fs::remove(entry.path(), ec)) { ++removed; }
        }
    }
    return removed;
}

nlohmann::json monte_carlo_manifest(const std::vector<MonteCarloRun>& runs)
{
    nlohmann::json manifest = { { "runs", nlohmann::json::array() } };
    for (const auto& run : runs) {
        nlohmann::json parameters = nlohmann::json::object();
        for (const auto& [chain, value] : run.parameters) { parameters[chain] = value; }
        manifest["runs"].push_back({ { "run", run.index },
                                     { "outdir", run.config.at("output").at("outdir") },
                                     { "parameters", parameters } });
    }
    return manifest;
}

} // namespace trace
} // namespace astrea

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

// Measures how the access analysis resolution affects which access windows are found and how precisely their edges
// are located, against an independent brute-force reference, and writes the results as a Markdown report.
//
// Usage: access_resolution_study <report.md> [revision]
//
// Run it through scripts/run_access_resolution_study.sh (or `make access_resolution_study`), which builds it and
// regenerates docs/tools/trace/access_resolution_report.md.

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <format>
#include <fstream>
#include <iostream>
#include <map>
#include <string>
#include <thread>
#include <vector>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <astro/astro.hpp>
#include <trace/trace.hpp>

using namespace astrea;
using namespace astrea::astro;
using namespace astrea::trace;
using namespace mp_units;
using namespace mp_units::si;

using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::h;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::ms;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;
using mp_units::si::unit_symbols::us;

namespace {

// Scenario
const Distance ORBIT_RADIUS     = 7000.0 * km;
const Angle INCLINATION         = 53.0 * deg;
const std::size_t N_SATS        = 12;
const std::size_t N_PLANES      = 3;
const Unitless PHASING          = 1.0 * one;
const Time DURATION             = 6.0 * h;
const Angle GRID_SPACING        = 3.0 * deg;
const Angle GRID_LATITUDE_LIMIT = 60.0 * deg;
const std::vector<Angle> CONE_HALF_ANGLES{ 10.0 * deg, 30.0 * deg, 50.0 * deg };

// Method
const std::vector<Time> STEPS{ 10.0 * s, 30.0 * s, 60.0 * s, 120.0 * s, 300.0 * s };
const Time REFERENCE_STEP   = 1.0 * s;
const Time TRUTH_BRACKET    = 0.5 * s;   // Half-width searched around each reference edge for the brute-force edge
const Time TRUTH_TOLERANCE  = 10.0 * us; // Precision of the brute-force edges
const Time MATCH_SLACK      = 1.0 * s;   // Windows match when they overlap to within this
const std::size_t N_REPEATS = 3;         // Runtimes are the best of this many runs
const std::vector<double> DURATION_BINS_S{ 0.0, 1.0, 5.0, 15.0, 30.0, 60.0, 120.0, 300.0 };

// Windows in seconds from the epoch, the units used throughout the report
struct Window {
    double rise;
    double set;
};

std::vector<Window> windows_of(const RiseSetArray& risesets)
{
    std::vector<Window> windows;
    for (std::size_t ii = 0; ii + 1 < risesets.size(); ii += 2) {
        windows.push_back({ risesets[ii].numerical_value_in(s), risesets[ii + 1].numerical_value_in(s) });
    }
    return windows;
}

bool overlaps(const Window& a, const Window& b)
{
    const double slack = MATCH_SLACK.numerical_value_in(s);
    return a.rise < b.set + slack && a.set > b.rise - slack;
}

std::size_t duration_bin(const double duration)
{
    return static_cast<std::size_t>(
        std::upper_bound(DURATION_BINS_S.begin(), DURATION_BINS_S.end(), duration) - DURATION_BINS_S.begin() - 1
    );
}

double nearest_rank(std::vector<double> values, const double fraction)
{
    if (values.empty()) { return 0.0; }
    std::sort(values.begin(), values.end());
    return values[static_cast<std::size_t>(fraction * static_cast<double>(values.size() - 1))];
}

/// Percentage with just enough decimals that an incomplete count never rounds to 100%.
std::string percent(const std::size_t found, const std::size_t total)
{
    if (total == 0) { return "&ndash;"; }
    if (found == total) { return "100%"; }
    const double value = 100.0 * static_cast<double>(found) / static_cast<double>(total);
    for (int decimals = 1; decimals < 6; ++decimals) {
        const std::string text = std::format("{:.{}f}", value, decimals);
        if (std::stod(text) < 100.0) { return text + "%"; }
    }
    return std::format("{:.6f}%", value);
}

struct ResolutionResult {
    Time step;
    double runtime;
    std::size_t windows = 0;
    std::size_t matched = 0;
    std::size_t extra   = 0;
    std::vector<double> edgeErrorsMs;
    std::vector<double> missedDurations;
    std::vector<std::size_t> foundByBin = std::vector<std::size_t>(DURATION_BINS_S.size(), 0);
};

struct ConeResult {
    Angle halfAngle;
    Distance footprintRadius;
    Time crossingTime;
    std::size_t gridPoints              = 0;
    std::size_t referenceWindows        = 0;
    std::size_t unbracketedEdges        = 0;
    std::vector<std::size_t> totalByBin = std::vector<std::size_t>(DURATION_BINS_S.size(), 0);
    std::vector<ResolutionResult> resolutions;
};

ConeResult run_cone(const Angle& halfAngle)
{
    ConeResult result;
    result.halfAngle = halfAngle;

    // Footprint radius at zero elevation and the time the ground track takes to cross it
    const Distance earthRadius = get_equatorial_radius<planets::Earth>();
    const Angle footprint      = asin(ORBIT_RADIUS / earthRadius * sin(halfAngle)) - halfAngle;
    const auto meanMotion      = sqrt(get_mu<planets::Earth>() / (ORBIT_RADIUS * ORBIT_RADIUS * ORBIT_RADIUS));
    result.footprintRadius     = earthRadius * footprint / (1.0 * rad);
    result.crossingTime        = footprint / (meanMotion * (1.0 * rad));

    Date epoch;
    const Date endDate = epoch + DURATION;
    ViewerConstellation constellation(epoch, ORBIT_RADIUS, INCLINATION, N_SATS, N_PLANES, PHASING);
    Integrator integrator;
    constellation.propagate(endDate, integrator);

    CircularFieldOfView fov(halfAngle);
    std::map<std::size_t, const Viewer*> viewers;
    for (auto& shell : constellation.get_shells()) {
        for (auto& plane : shell.get_planes()) {
            for (auto& sat : plane.get_all_spacecraft()) {
                sat.attach_payload(SensorParameters(&fov));
                viewers[sat.get_id()] = &sat;
            }
        }
    }

    Grid<planets::Earth> grid({ -GRID_LATITUDE_LIMIT, GRID_LATITUDE_LIMIT }, { -180.0 * deg, 180.0 * deg }, GridType::UNIFORM, GRID_SPACING);
    std::map<std::size_t, EcefRadiusVec> grounds;
    for (const auto& point : grid) {
        grounds[point.get_id()] = point.get_position();
    }
    result.gridPoints = grid.size();

    const auto analyse = [&](const Time& step, double& runtime) {
        AccessArray accesses;
        runtime = std::numeric_limits<double>::infinity();
        for (std::size_t repeat = 0; repeat < N_REPEATS; ++repeat) {
            AccessAnalyzer analyzer(step, epoch, endDate);
            const auto start = std::chrono::steady_clock::now();
            accesses         = analyzer.find_accesses(constellation, grid);
            runtime = std::min(runtime, std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count());
        }
        return accesses;
    };

    // Brute-force visibility, independent of the analyzer: the public per-sensor check evaluated straight from the
    // ephemeris, plus the horizon
    const auto visible = [&](const Viewer& viewer, const EcefRadiusVec& ground, const Time& time) {
        const Date date = epoch + time;
        const auto sat  = viewer.get_position(date).in_frame<frames::earth::earth_fixed>(date);
        if (sat.dot(ground) < ground.dot(ground)) { return false; }
        const auto lineOfSight = (ground - sat).in_frame<frames::earth::icrf>(date);
        for (const auto& sensor : static_cast<const SensorPlatform&>(viewer).get_payloads()) {
            if (sensor.contains(lineOfSight, date)) { return true; }
        }
        return false;
    };

    // Reference windows from a fine run, with every edge then located independently by bisecting the brute force
    std::cout << "[study] " << halfAngle.in(deg) << " cone: reference run" << std::endl;
    double referenceRuntime     = 0.0;
    const AccessArray reference = analyse(REFERENCE_STEP, referenceRuntime);
    std::map<IdPair, std::vector<Window>> truth;
    for (const auto& [pair, risesets] : reference) {
        const Viewer& viewer        = *viewers.at(pair.sender);
        const EcefRadiusVec& ground = grounds.at(pair.receiver);
        for (Window window : windows_of(risesets)) {
            for (double* edge : { &window.rise, &window.set }) {
                const Time edgeTime = *edge * s;
                if (edgeTime <= Time::zero() || edgeTime >= DURATION) { continue; }
                Time lower              = std::max(edgeTime - TRUTH_BRACKET, Time::zero());
                Time upper              = std::min(edgeTime + TRUTH_BRACKET, DURATION);
                const bool lowerVisible = visible(viewer, ground, lower);
                if (lowerVisible == visible(viewer, ground, upper)) {
                    ++result.unbracketedEdges;
                    continue;
                }
                while (upper - lower > TRUTH_TOLERANCE) {
                    const Time mid                                                 = lower + (upper - lower) / 2.0;
                    (visible(viewer, ground, mid) == lowerVisible ? lower : upper) = mid;
                }
                *edge = (lower + (upper - lower) / 2.0).numerical_value_in(s);
            }
            truth[pair].push_back(window);
            ++result.totalByBin[duration_bin(window.set - window.rise)];
            ++result.referenceWindows;
        }
    }

    const double duration = DURATION.numerical_value_in(s);
    for (const Time& step : STEPS) {
        std::cout << "[study] " << halfAngle.in(deg) << " cone: " << step << " step" << std::endl;
        ResolutionResult resolution;
        resolution.step            = step;
        const AccessArray accesses = analyse(step, resolution.runtime);

        for (const auto& [pair, windows] : truth) {
            const std::vector<Window> found =
                accesses.contains(pair) ? windows_of(accesses.at(pair.sender, pair.receiver)) : std::vector<Window>{};
            for (const Window& window : windows) {
                const auto match =
                    std::find_if(found.begin(), found.end(), [&](const Window& w) { return overlaps(w, window); });
                if (match == found.end()) {
                    resolution.missedDurations.push_back(window.set - window.rise);
                    continue;
                }
                ++resolution.matched;
                ++resolution.foundByBin[duration_bin(window.set - window.rise)];
                if (window.rise > 0.0) {
                    resolution.edgeErrorsMs.push_back(1.0e3 * std::abs(match->rise - window.rise));
                }
                if (window.set < duration) {
                    resolution.edgeErrorsMs.push_back(1.0e3 * std::abs(match->set - window.set));
                }
            }
        }
        for (const auto& [pair, risesets] : accesses) {
            const auto known = truth.find(pair);
            for (const Window& window : windows_of(risesets)) {
                ++resolution.windows;
                const bool isKnown =
                    known != truth.end() && std::any_of(known->second.begin(), known->second.end(), [&](const Window& w) {
                        return overlaps(w, window);
                    });
                if (!isKnown) { ++resolution.extra; }
            }
        }
        result.resolutions.push_back(std::move(resolution));
    }
    return result;
}

std::string duration_bin_label(const std::size_t bin)
{
    const auto label = [](const double seconds) {
        return seconds < 60.0 ? std::format("{:g} s", seconds) : std::format("{:g} min", seconds / 60.0);
    };
    if (bin + 1 == DURATION_BINS_S.size()) { return "&ge; " + label(DURATION_BINS_S[bin]); }
    if (bin == 0) { return "&lt; " + label(DURATION_BINS_S[1]); }
    return label(DURATION_BINS_S[bin]) + "&ndash;" + label(DURATION_BINS_S[bin + 1]);
}

void write_report(const std::string& path, const std::string& revision, const std::vector<ConeResult>& cones)
{
    std::ofstream out(path);
    if (!out) { throw std::runtime_error("Cannot write the report to " + path); }

    const auto today = std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now());
    out << "# Access Resolution Benchmark\n\n";
    out << "<!-- Generated by scripts/run_access_resolution_study.sh. Do not edit by hand. -->\n\n";
    out << "This report measures how the [access analysis](access_analysis.md) time step affects which access windows "
           "are found and how precisely their edges are located. Regenerate it with `make "
           "access_resolution_study`.\n\n";
    out << std::format("Generated {:%Y-%m-%d} from revision `{}`, using {} hardware threads.\n\n", today, revision, std::thread::hardware_concurrency());

    out << "## Setup\n\n";
    out << std::format(
        "- **Constellation**: {} satellites in {} planes (Walker {}/{}/{:g}) at a {:g} km orbit radius and {:g}&deg; "
        "inclination.\n",
        N_SATS,
        N_PLANES,
        N_SATS,
        N_PLANES,
        PHASING.numerical_value_in(one),
        ORBIT_RADIUS.numerical_value_in(km),
        INCLINATION.numerical_value_in(deg)
    );
    out << std::format(
        "- **Ground**: a uniform {:g}&deg; grid between &plusmn;{:g}&deg; latitude ({} points).\n",
        GRID_SPACING.numerical_value_in(deg),
        GRID_LATITUDE_LIMIT.numerical_value_in(deg),
        cones.front().gridPoints
    );
    out << std::format("- **Duration**: {:g} hours.\n", DURATION.numerical_value_in(h));
    out << "- **Sensors**: one nadir-pointing cone per satellite, with a separate run for each half-angle.\n";
    out << std::format(
        "- **Reference**: the analyzer at a {:g} s step, with every edge then located independently by bisecting a "
        "brute-force visibility test (`Sensor::contains` plus the horizon, evaluated directly from the ephemeris) to "
        "{:g} &micro;s within &plusmn;{:g} s. Edges the brute force cannot bracket keep their reference time.\n",
        REFERENCE_STEP.numerical_value_in(s),
        TRUTH_TOLERANCE.numerical_value_in(us),
        TRUTH_BRACKET.numerical_value_in(s)
    );
    out << std::format(
        "- **Matching**: a reference window is found when a window of the tested run overlaps it to within {:g} s. "
        "Edge "
        "error is the distance from the brute-force edge, excluding edges at the start and end of the analysis "
        "window.\n",
        MATCH_SLACK.numerical_value_in(s)
    );
    out << std::format("- **Runtime**: the best of {} runs of the grid access analysis, excluding propagation.\n\n", N_REPEATS);

    out << "## Summary\n\n";
    out << "Share of reference windows found, with the step as a multiple of the footprint crossing time $T_c$ in "
           "brackets.\n\n";
    out << "| Cone half-angle ($T_c$) |";
    for (const Time& step : STEPS) {
        out << std::format(" {:g} s |", step.numerical_value_in(s));
    }
    out << "\n| --- |";
    for (std::size_t ii = 0; ii < STEPS.size(); ++ii) {
        out << " --- |";
    }
    out << "\n";
    for (const auto& cone : cones) {
        out << std::format("| {:g}&deg; ({:.0f} s) |", cone.halfAngle.numerical_value_in(deg), cone.crossingTime.numerical_value_in(s));
        for (const auto& resolution : cone.resolutions) {
            out << std::format(
                " {} ({:.2g}) |",
                percent(resolution.matched, cone.referenceWindows),
                (resolution.step / cone.crossingTime).numerical_value_in(one)
            );
        }
        out << "\n";
    }
    out << "\n";

    for (const auto& cone : cones) {
        out << std::format("## {:g}&deg; cone\n\n", cone.halfAngle.numerical_value_in(deg));
        out << std::format(
            "Footprint radius {:.0f} km, crossing time $T_c$ = {:.1f} s. {} reference windows",
            cone.footprintRadius.numerical_value_in(km),
            cone.crossingTime.numerical_value_in(s),
            cone.referenceWindows
        );
        out << (cone.unbracketedEdges > 0 ? std::format(", {} edges not bracketed by the brute force.\n\n", cone.unbracketedEdges) : ".\n\n");

        out << "| Step | Step / $T_c$ | Runtime | Found | Missed | Extra | Longest missed | Edge error median | 95th "
               "pct | 99th pct | Max |\n";
        out << "| --- | --- | --- | --- | --- | --- | --- | --- | --- | --- | --- |\n";
        for (const auto& resolution : cone.resolutions) {
            const auto& missed = resolution.missedDurations;
            out << std::format(
                "| {:g} s | {:.2g} | {:.3f} s | {} ({}) | {} | {} | {} | {:.2f} ms | {:.2f} ms | {:.2f} ms | {:.2f} ms "
                "|\n",
                resolution.step.numerical_value_in(s),
                (resolution.step / cone.crossingTime).numerical_value_in(one),
                resolution.runtime,
                resolution.matched,
                percent(resolution.matched, cone.referenceWindows),
                missed.size(),
                resolution.extra,
                missed.empty() ? std::string("&ndash;") :
                                 std::format("{:.2f} s", *std::max_element(missed.begin(), missed.end())),
                nearest_rank(resolution.edgeErrorsMs, 0.5),
                nearest_rank(resolution.edgeErrorsMs, 0.95),
                nearest_rank(resolution.edgeErrorsMs, 0.99),
                nearest_rank(resolution.edgeErrorsMs, 1.0)
            );
        }
        out << "\nWindows found by access duration:\n\n| Step |";
        for (std::size_t bin = 0; bin < DURATION_BINS_S.size(); ++bin) {
            out << " " << duration_bin_label(bin) << " |";
        }
        out << "\n| --- |";
        for (std::size_t bin = 0; bin < DURATION_BINS_S.size(); ++bin) {
            out << " --- |";
        }
        out << "\n";
        for (const auto& resolution : cone.resolutions) {
            out << std::format("| {:g} s |", resolution.step.numerical_value_in(s));
            for (std::size_t bin = 0; bin < DURATION_BINS_S.size(); ++bin) {
                out << " "
                    << (cone.totalByBin[bin] == 0 ? std::string("&ndash;") :
                                                    std::format("{}/{}", resolution.foundByBin[bin], cone.totalByBin[bin]))
                    << " |";
            }
            out << "\n";
        }
        out << "\n";
    }
}

} // namespace

int main(int argc, char* argv[])
{
    if (argc < 2 || argc > 3) {
        std::cerr << "Usage: " << argv[0] << " <report.md> [revision]\n";
        return 1;
    }
    const std::string reportPath = argv[1];
    const std::string revision   = argc == 3 ? argv[2] : "unknown";

    try {
        std::vector<ConeResult> cones;
        for (const Angle& halfAngle : CONE_HALF_ANGLES) {
            cones.push_back(run_cone(halfAngle));
        }
        write_report(reportPath, revision, cones);
    }
    catch (const std::exception& e) {
        std::cerr << "[study] Error: " << e.what() << "\n";
        return 1;
    }
    std::cout << "[study] Wrote " << reportPath << std::endl;
    return 0;
}

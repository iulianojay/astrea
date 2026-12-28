/**
 * @file plotting.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Plotting utilities for Sims-Flanagan trajectories
 * @date 2026-12-28
 *
 * @copyright Copyright (c) 2026 Jay Iuliano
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
#include <string>
#include <vector>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/sims-flanagan/model.hpp>

namespace astrea {
namespace hermes {
namespace plotting {

/**
 * @brief Where in the trajectory a burn is applied
 */
enum class BurnLocation {
    DEPARTURE, //!< The first node of the trajectory
    INTERNAL,  //!< A node between two subsegments of the same segment
    JUNCTION,  //!< A node between two segments
    ARRIVAL    //!< The last node of the trajectory
};

/**
 * @brief A burn to draw as an arrow
 */
struct BurnArrow {
    BurnLocation location;    //!< Where in the trajectory the burn is applied
    std::size_t segmentIndex; //!< The segment the burn node belongs to (the earlier one for junctions)
    astro::RadiusVector<astro::frames::primary> position; //!< The position of the burn node
    astro::VelocityVector<astro::frames::primary> deltaV; //!< The burn
};

/**
 * @brief The drawable content of one segment
 */
struct SegmentTrace {
    bool isForward;                                                 //!< Whether the segment is forward-propagating
    astro::StateHistory history;                                    //!< The densely propagated arc of the segment
    std::vector<astro::RadiusVector<astro::frames::primary>> nodes; //!< The positions of the segment's m + 1 nodes
};

/**
 * @brief A position discontinuity at the junction between two segments
 */
struct JunctionGap {
    std::size_t segmentIndex;                         //!< The index of the earlier of the two segments
    astro::RadiusVector<astro::frames::primary> from; //!< The junction position as propagated by the earlier segment
    astro::RadiusVector<astro::frames::primary> to;   //!< The junction position as propagated by the later segment
};

/**
 * @brief Everything needed to draw a Sims-Flanagan trajectory
 */
struct TrajectoryPlotData {
    std::vector<SegmentTrace> segments; //!< One trace per segment, in segment order
    std::vector<BurnArrow> burns;       //!< Every non-zero burn, in node order
    std::vector<JunctionGap> gaps;      //!< Junctions whose two sides do not coincide
};

/**
 * @brief Options for plot_trajectory
 */
struct TrajectoryPlotSettings {
    std::string title = "Sims-Flanagan Trajectory"; //!< The figure title
    std::vector<astro::StateHistory> references; //!< Additional histories (e.g. departure and target orbits) drawn as thin grey lines
    double maxArrowFraction = 0.10; //!< Length of the largest burn arrow as a fraction of the plotted extent
    double minArrowFraction = 0.02; //!< Floor on the length of any non-zero burn arrow, so small burns stay visible
    Distance minJunctionGap = 1.0 * mp_units::si::unit_symbols::km; //!< Junction mismatches smaller than this are not drawn
};

/**
 * @brief Propagate a trajectory and collect everything needed to plot it
 *
 * @param trajectory The trajectory to plot. It is re-propagated, which updates its node states.
 * @param integrator The integrator to use for propagating the trajectory
 * @param vehicle The vehicle to use for propagating the trajectory
 * @param minJunctionGap Junction mismatches smaller than this are not reported
 * @return TrajectoryPlotData The drawable content of the trajectory
 */
TrajectoryPlotData build_plot_data(
    Trajectory& trajectory,
    astro::Integrator& integrator,
    astro::Vehicle& vehicle,
    const Distance& minJunctionGap = 1.0 * mp_units::si::unit_symbols::km
);

/**
 * @brief Plot a Sims-Flanagan trajectory and save it to a file
 *
 * The figure has a 3-D view and a top-down (X-Y) view, without a legend. Each segment has its own colour; forward
 * segments are solid lines and backward segments are dashed. Segment boundary nodes are drawn as large squares and
 * internal subsegment nodes as dots, both ringed in black. Burns are red arrows whose lengths are proportional to their
 * magnitudes. Junction position mismatches are black dotted lines. Reference histories are thin grey lines and the
 * central body is a black dot at the origin.
 *
 * @param data The drawable content of the trajectory
 * @param outfile The path to save the figure to
 * @param settings The plot options
 */
void plot_trajectory(const TrajectoryPlotData& data, const std::filesystem::path& outfile, const TrajectoryPlotSettings& settings = {});

/**
 * @brief Propagate and plot a Sims-Flanagan trajectory, saving it to a file
 *
 * @param trajectory The trajectory to plot. It is re-propagated, which updates its node states.
 * @param integrator The integrator to use for propagating the trajectory
 * @param vehicle The vehicle to use for propagating the trajectory
 * @param outfile The path to save the figure to
 * @param settings The plot options
 */
void plot_trajectory(
    Trajectory& trajectory,
    astro::Integrator& integrator,
    astro::Vehicle& vehicle,
    const std::filesystem::path& outfile,
    const TrajectoryPlotSettings& settings = {}
);

} // namespace plotting
} // namespace hermes
} // namespace astrea

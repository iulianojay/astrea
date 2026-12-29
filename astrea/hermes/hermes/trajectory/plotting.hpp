/**
 * @file plotting.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Plotting utilities for shared hermes trajectories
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

#include <hermes/trajectory/Trajectory.hpp>

namespace astrea {
namespace hermes {
namespace plotting {

/**
 * @brief Where in the trajectory a burn is applied
 */
enum class BurnLocation {
    DEPARTURE, //!< The first boundary of the trajectory
    INTERNAL,  //!< A boundary between two arcs of the same segment
    JUNCTION,  //!< A boundary between two segments
    ARRIVAL    //!< The last boundary of the trajectory
};

/**
 * @brief A burn to draw as an arrow
 */
struct BurnArrow {
    BurnLocation location;                                //!< Where in the trajectory the burn is applied
    std::size_t boundary;                                 //!< The trajectory boundary the burn is applied at
    astro::RadiusVector<astro::frames::primary> position; //!< The position of the burn (the stored boundary position)
    astro::VelocityVector<astro::frames::primary> deltaV; //!< The burn's velocity change
};

/**
 * @brief The thrust direction of one constant-thrust interval, drawn at the middle of the interval
 */
struct ThrustArrow {
    std::size_t arc;                                      //!< The thrusting arc
    astro::RadiusVector<astro::frames::primary> position; //!< Where the arrow is drawn (the interval midpoint)
    astro::Direction<astro::frames::primary> direction;   //!< The inertial thrust direction at the midpoint
    Acceleration acceleration;                            //!< The thrust acceleration magnitude
};

/**
 * @brief The drawable content of one segment (a run of consecutive arcs with the same segment id)
 */
struct SegmentTrace {
    bool isForward;                             //!< Whether the segment's arcs were computed forward
    std::vector<astro::StateHistory> histories; //!< The densely propagated arcs of the segment
    std::vector<astro::RadiusVector<astro::frames::primary>> nodes; //!< The arc boundary positions, first to last
};

/**
 * @brief A position discontinuity (defect) at a trajectory boundary
 */
struct JunctionGap {
    std::size_t boundary;                             //!< The trajectory boundary with the mismatch
    astro::RadiusVector<astro::frames::primary> from; //!< The boundary position at the end of the arriving arc
    astro::RadiusVector<astro::frames::primary> to;   //!< The boundary position at the start of the leaving arc
};

/**
 * @brief Everything needed to draw a trajectory
 */
struct TrajectoryPlotData {
    std::vector<SegmentTrace> segments; //!< One trace per segment, in segment order
    std::vector<BurnArrow> burns;       //!< Every non-zero burn, in node order
    std::vector<JunctionGap> gaps;      //!< Boundaries whose two sides do not coincide
    std::vector<ThrustArrow> thrust;    //!< One arrow per constant-thrust interval
};

/**
 * @brief Options for plot_trajectory
 */
struct TrajectoryPlotSettings {
    std::string title = "Trajectory"; //!< The figure title
    std::vector<astro::StateHistory> references; //!< Additional histories (e.g. departure and target orbits) drawn as thin grey lines
    double maxArrowFraction    = 0.10; //!< Length of the largest burn arrow as a fraction of the plotted extent
    double minArrowFraction    = 0.02; //!< Floor on the length of any non-zero burn arrow, so small burns stay visible
    double thrustArrowFraction = 0.05; //!< Length of the strongest thrust arrow as a fraction of the plotted extent
    std::size_t maxThrustArrows = 100; //!< At most this many thrust arrows are drawn, evenly spaced through the intervals
    Distance minJunctionGap = 1.0 * mp_units::si::unit_symbols::km; //!< Boundary mismatches smaller than this are not drawn
};

/**
 * @brief Propagate a trajectory's arcs and collect everything needed to plot it
 *
 * Arcs are densely propagated from their seed sides; zero-magnitude impulses are skipped; thrust arrows are evaluated
 * at the midpoint of every thrust interval by propagating to it.
 *
 * @param trajectory The trajectory to plot
 * @param integrator The integrator to use for propagating the trajectory
 * @param spacecraft The spacecraft flying the trajectory (thrusting arcs fly their profiles with it)
 * @param minJunctionGap Boundary position mismatches smaller than this are not reported
 * @return TrajectoryPlotData The drawable content of the trajectory
 */
TrajectoryPlotData build_plot_data(
    const Trajectory& trajectory,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    const Distance& minJunctionGap = 1.0 * mp_units::si::unit_symbols::km
);

/**
 * @brief Plot a trajectory and save it to a file
 *
 * The figure has a 3-D view and a top-down (X-Y) view, without a legend. Each segment (run of arcs sharing a segment
 * id) has its own colour; forward segments are solid lines and backward segments are dashed. Segment end points are
 * drawn as large squares and the boundaries between arcs within a segment as dots, both ringed in black. Burns are red
 * arrows whose lengths are proportional to their magnitudes. Thrust directions on thrusting arcs are orange arrows at
 * the middle of each constant-thrust interval (thinned to at most maxThrustArrows), sized by thrust acceleration.
 * Junction position mismatches are black dotted lines. Reference histories are thin grey lines and the central body is a black dot at the origin.
 *
 * @param data The drawable content of the trajectory
 * @param outfile The path to save the figure to (the format follows the extension)
 * @param settings The plot options; minJunctionGap is not used here because the gaps are already in data
 */
void plot_trajectory(const TrajectoryPlotData& data, const std::filesystem::path& outfile, const TrajectoryPlotSettings& settings = {});

/**
 * @brief Propagate and plot a trajectory, saving it to a file
 *
 * Equivalent to build_plot_data (with settings.minJunctionGap) followed by plot_trajectory on the result.
 *
 * @param trajectory The trajectory to plot
 * @param integrator The integrator to use for propagating the trajectory
 * @param spacecraft The spacecraft flying the trajectory (thrusting arcs fly their profiles with it)
 * @param outfile The path to save the figure to
 * @param settings The plot options
 */
void plot_trajectory(
    const Trajectory& trajectory,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    const std::filesystem::path& outfile,
    const TrajectoryPlotSettings& settings = {}
);

} // namespace plotting
} // namespace hermes
} // namespace astrea

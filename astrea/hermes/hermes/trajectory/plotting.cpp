/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <hermes/trajectory/plotting.hpp>

#include <algorithm>
#include <array>
#include <limits>

#include <matplot/matplot.h>

#include <hermes/trajectory/propagation.hpp>

namespace astrea {
namespace hermes {
namespace plotting {

using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::s;

namespace {

//! {alpha, r, g, b} with alpha = 0 for opaque; matplot ignores colours set through its 3-element overload
using Color = std::array<float, 4>;

//! Segment colours, cycled when there are more segments than entries

constexpr std::array<Color, 6> SEGMENT_COLORS = {
    Color{ 0.0f, 0.000f, 0.447f, 0.741f }, Color{ 0.0f, 0.929f, 0.694f, 0.125f }, Color{ 0.0f, 0.466f, 0.674f, 0.188f },
    Color{ 0.0f, 0.494f, 0.184f, 0.556f }, Color{ 0.0f, 0.301f, 0.745f, 0.933f }, Color{ 0.0f, 0.850f, 0.325f, 0.098f },
};
constexpr Color BURN_COLOR      = { 0.0f, 0.85f, 0.0f, 0.0f }; //!< Impulsive burn arrows (red)
constexpr Color THRUST_COLOR    = { 0.0f, 1.0f, 0.55f, 0.0f }; //!< Continuous-thrust arrows (orange)
constexpr Color BLACK           = { 0.0f, 0.0f, 0.0f, 0.0f };  //!< Central body, marker rings and junction gaps
constexpr Color REFERENCE_COLOR = { 0.0f, 0.6f, 0.6f, 0.6f };  //!< Reference histories (grey)

/**
 * @brief Raw km coordinates for matplot, which cannot take quantities
 */
struct Coordinates {
    std::vector<double> x; //!< X coordinates (km)
    std::vector<double> y; //!< Y coordinates (km)
    std::vector<double> z; //!< Z coordinates (km)

    /**
     * @brief Append a position as raw km values
     *
     * @param r The position to append, in the primary frame
     */
    void push_back(const astro::RadiusVector<astro::frames::primary>& r)
    {
        x.push_back(r.get_x().numerical_value_in(km));
        y.push_back(r.get_y().numerical_value_in(km));
        z.push_back(r.get_z().numerical_value_in(km));
    }
};

/**
 * @brief Convert the positions of a state history to raw km coordinates
 *
 * @param history The history to convert
 * @return Coordinates The position of every state, in history order
 */
Coordinates convert_to_coordinates(const astro::StateHistory& history)
{
    Coordinates coords;
    for (const auto& state : history) {
        coords.push_back(state.get_position());
    }
    return coords;
}

/**
 * @brief Convert a list of positions to raw km coordinates
 *
 * @param positions The positions to convert, in the primary frame
 * @return Coordinates The positions, in the same order
 */
Coordinates convert_to_coordinates(const std::vector<astro::RadiusVector<astro::frames::primary>>& positions)
{
    Coordinates coords;
    for (const auto& position : positions) {
        coords.push_back(position);
    }
    return coords;
}

/**
 * @brief Compute the largest axis-aligned span of the propagated segments, used to size the burn and thrust arrows
 *
 * Only segment histories are considered (not references, nodes or arrows).
 *
 * @param data The drawable content of the trajectory
 * @return Distance The largest extent along X, Y or Z, or zero if there are no states
 */
Distance compute_plotted_extent(const TrajectoryPlotData& data)
{
    std::array<Distance, 3> lo;
    std::array<Distance, 3> hi;
    lo.fill(std::numeric_limits<Distance>::max());
    hi.fill(std::numeric_limits<Distance>::lowest());
    for (const auto& segment : data.segments) {
        for (const auto& history : segment.histories) {
            for (const auto& state : history) {
                const auto r = state.get_position();
                const std::array<Distance, 3> components{ r.get_x(), r.get_y(), r.get_z() };
                for (std::size_t ii = 0; ii < 3; ++ii) {
                    lo[ii] = std::min(lo[ii], components[ii]);
                    hi[ii] = std::max(hi[ii], components[ii]);
                }
            }
        }
    }

    Distance extent = Distance::zero();
    for (std::size_t ii = 0; ii < 3; ++ii) {
        if (hi[ii] > lo[ii]) { extent = std::max(extent, hi[ii] - lo[ii]); }
    }
    return extent;
}

/**
 * @brief Draw the trajectory into one set of axes
 *
 * Draws, in order: reference histories, the central body, segment lines and nodes, junction gaps, burn arrows and
 * thrust arrows. For the 2-D view the axis limits are set to a square around everything drawn.
 *
 * @param ax The axes to draw into
 * @param data The drawable content of the trajectory
 * @param settings The plot options (references and arrow sizing)
 * @param is3d True to draw the 3-D view, false to draw the top-down (X-Y) view
 */
void draw_trajectory_view(const matplot::axes_handle& ax, const TrajectoryPlotData& data, const TrajectoryPlotSettings& settings, bool is3d)
{
    using namespace matplot;

    // gnuplot's 2-D autoscale ignores arrow tips, so the top-down view's limits are set from everything drawn
    std::array<double, 2> lo{ std::numeric_limits<double>::max(), std::numeric_limits<double>::max() };
    std::array<double, 2> hi{ std::numeric_limits<double>::lowest(), std::numeric_limits<double>::lowest() };
    const auto extend_bounds = [&](const Coordinates& c) {
        for (std::size_t ii = 0; ii < c.x.size(); ++ii) {
            lo = { std::min(lo[0], c.x[ii]), std::min(lo[1], c.y[ii]) };
            hi = { std::max(hi[0], c.x[ii]), std::max(hi[1], c.y[ii]) };
        }
    };

    // Draws a polyline (or marker set) in either view and returns its handle
    const auto draw_line = [&](const Coordinates& c, std::string_view spec) {
        extend_bounds(c);
        return is3d ? ax->plot3(c.x, c.y, c.z, spec) : ax->plot(c.x, c.y, spec);
    };

    // Draws arrows from tails along the given vectors, with exact lengths (matplot otherwise rescales them)
    const auto draw_arrow_set = [&](const Coordinates& tails, const Coordinates& vectors) {
        Coordinates tips;
        for (std::size_t ii = 0; ii < tails.x.size(); ++ii) {
            tips.x.push_back(tails.x[ii] + vectors.x[ii]);
            tips.y.push_back(tails.y[ii] + vectors.y[ii]);
            tips.z.push_back(tails.z[ii] + vectors.z[ii]);
        }
        extend_bounds(tips);
        return is3d ? ax->quiver3(tails.x, tails.y, tails.z, vectors.x, vectors.y, vectors.z, 0.0, "-") :
                      ax->quiver(tails.x, tails.y, vectors.x, vectors.y, 0.0, "-");
    };

    const Distance extent = compute_plotted_extent(data);

    ax->hold(true);

    for (const auto& reference : settings.references) {
        draw_line(convert_to_coordinates(reference), "-")->color(REFERENCE_COLOR).line_width(1.5f);
    }

    // Central body at the frame origin
    draw_line(Coordinates{ { 0.0 }, { 0.0 }, { 0.0 } }, "o")->color(BLACK).marker_size(10.0f).marker_face(true);

    for (std::size_t ii = 0; ii < data.segments.size(); ++ii) {
        const auto& segment = data.segments[ii];
        const Color& color  = SEGMENT_COLORS[ii % SEGMENT_COLORS.size()];

        // Forward segments solid, backward segments dashed
        for (const auto& history : segment.histories) {
            draw_line(convert_to_coordinates(history), segment.isForward ? "-" : "--")->color(color).line_width(4.0f);
        }

        // Segment end points as large squares, arc boundaries within the segment as black-ringed dots
        const Coordinates nodes = convert_to_coordinates(segment.nodes);
        Coordinates ends;
        Coordinates internal;
        for (std::size_t jj = 0; jj < nodes.x.size(); ++jj) {
            Coordinates& target = (jj == 0 || jj + 1 == nodes.x.size()) ? ends : internal;
            target.x.push_back(nodes.x[jj]);
            target.y.push_back(nodes.y[jj]);
            target.z.push_back(nodes.z[jj]);
        }
        if (!internal.x.empty()) {
            draw_line(internal, "o")->color(BLACK).marker_size(14.0f).marker_face(true);
            draw_line(internal, "o")->color(color).marker_size(10.0f).marker_face(true);
        }
        draw_line(ends, "s")->color(BLACK).marker_size(20.0f).marker_face(true);
        draw_line(ends, "s")->color(color).marker_size(15.0f).marker_face(true);
    }

    for (const auto& gap : data.gaps) {
        Coordinates c;
        c.push_back(gap.from);
        c.push_back(gap.to);
        draw_line(c, ":")->color(BLACK).line_width(2.5f);
    }

    if (!data.burns.empty()) {
        Velocity largestBurn = Velocity::zero();
        for (const auto& burn : data.burns) {
            largestBurn = std::max(largestBurn, burn.deltaV.norm());
        }
        const Distance maxLength = settings.maxArrowFraction * extent;
        const Distance minLength = settings.minArrowFraction * extent;

        Coordinates tails;
        Coordinates vectors;
        for (const auto& burn : data.burns) {
            const Distance length = std::max(minLength, maxLength * (burn.deltaV.norm() / largestBurn));
            tails.push_back(burn.position);
            vectors.push_back(astro::RadiusVector<astro::frames::primary>(burn.deltaV.direction() * length));
        }
        draw_arrow_set(tails, vectors)->color(BURN_COLOR).line_width(3.5f);
    }

    if (!data.thrust.empty()) {
        Acceleration strongest = Acceleration::zero();
        for (const auto& arrow : data.thrust) {
            strongest = std::max(strongest, arrow.acceleration);
        }
        Coordinates tails;
        Coordinates vectors;
        // Long low-thrust solves have hundreds of intervals; draw an evenly spaced subset
        const std::size_t stride = std::max<std::size_t>(
            1, (data.thrust.size() + settings.maxThrustArrows - 1) / std::max<std::size_t>(1, settings.maxThrustArrows)
        );
        for (std::size_t ii = 0; ii < data.thrust.size(); ii += stride) {
            const ThrustArrow& arrow = data.thrust[ii];
            const Distance length    = settings.thrustArrowFraction * extent * (arrow.acceleration / strongest);
            tails.push_back(arrow.position);
            vectors.push_back(arrow.direction * length);
        }
        draw_arrow_set(tails, vectors)->color(THRUST_COLOR).line_width(2.5f);
    }

    // Square limits around everything drawn (including arrow tips) so the top-down view keeps equal axis scales
    if (!is3d && lo[0] <= hi[0]) {
        const double half = 0.55 * std::max({ hi[0] - lo[0], hi[1] - lo[1], 1.0 });
        const double xMid = 0.5 * (lo[0] + hi[0]);
        const double yMid = 0.5 * (lo[1] + hi[1]);
        ax->xlim({ xMid - half, xMid + half });
        ax->ylim({ yMid - half, yMid + half });
    }
}

/**
 * @brief Apply the title, axis labels, grid, fonts and tick formats to one set of axes
 *
 * @param ax The axes to style
 * @param title The axes title
 * @param is3d True if the axes are the 3-D view (adds a Z label), false for the top-down view (square aspect ratio)
 */
void apply_axes_style(const matplot::axes_handle& ax, const std::string& title, bool is3d)
{
    constexpr float fontSize = 16.0f;

    ax->title(title);
    ax->xlabel("X (km)");
    ax->ylabel("Y (km)");
    if (is3d) { ax->zlabel("Z (km)"); }
    ax->grid(true);
    ax->font_size(fontSize);
    ax->x_axis().tick_label_format("%g");
    ax->y_axis().tick_label_format("%g");
    if (is3d) { ax->z_axis().tick_label_format("%g"); }
    else {
        // Square limits (see draw_trajectory_view) in a square box keep the X and Y scales equal
        ax->axes_aspect_ratio(1.0f);
    }
}

} // namespace

TrajectoryPlotData
    build_plot_data(const Trajectory& trajectory, astro::Integrator& integrator, const astro::Spacecraft& spacecraft, const Distance& minJunctionGap)
{
    TrajectoryPlotData data;
    const auto& arcs                           = trajectory.get_arcs();
    std::vector<astro::StateHistory> histories = propagate_all_arcs(trajectory, integrator, spacecraft);


    // Consecutive arcs with the same segment id are drawn as one segment
    for (std::size_t ii = 0; ii < arcs.size(); ++ii) {
        const bool startsSegment = ii == 0 || arcs[ii].segment != arcs[ii - 1].segment;
        if (startsSegment) {
            data.segments.push_back(
                SegmentTrace{ .isForward = arcs[ii].direction == PropagationDirection::FORWARD,
                              .histories = {},
                              .nodes     = { arcs[ii].initialState.get_position() } }
            );
        }
        data.segments.back().histories.push_back(std::move(histories[ii]));
        data.segments.back().nodes.push_back(arcs[ii].finalState.get_position());
    }

    // Burns, classified by where they sit in the trajectory; zero-magnitude impulses are not drawn
    for (std::size_t boundary = 0; boundary < trajectory.get_boundary_count(); ++boundary) {
        const auto impulse = trajectory.get_impulse_at_boundary(boundary);
        if (!impulse || impulse->get().deltaV.norm() <= Velocity::zero()) { continue; }

        BurnLocation location = BurnLocation::INTERNAL;
        if (boundary == 0) { location = BurnLocation::DEPARTURE; }
        else if (boundary == arcs.size()) {
            location = BurnLocation::ARRIVAL;
        }
        else if (arcs[boundary - 1].segment != arcs[boundary].segment) {
            location = BurnLocation::JUNCTION;
        }

        const astro::State& at = (boundary > 0) ? arcs[boundary - 1].finalState : arcs[0].initialState;
        data.burns.push_back(
            BurnArrow{
                .location = location, .boundary = boundary, .position = at.get_position(), .deltaV = impulse->get().deltaV }
        );
    }

    // One thrust arrow per interval, at its midpoint, rotated from the local RIC frame to the primary frame
    for (std::size_t ii = 0; ii < arcs.size(); ++ii) {
        for (const auto& interval : arcs[ii].thrustProfile.get_intervals()) {
            const astro::Date middle = interval.start + (interval.end - interval.start) / 2.0;
            const astro::State state = get_state_at_epoch(trajectory, middle, integrator, spacecraft);
            const auto ricFrame = astro::frames::dynamic::ric.instantaneous(state.get_position(), state.get_velocity());
            data.thrust.push_back(
                ThrustArrow{ .arc          = ii,
                             .position     = state.get_position(),
                             .direction    = ricFrame.rotate_out_of_this_frame(interval.direction, middle),
                             .acceleration = interval.acceleration }
            );
        }
    }

    // Defect boundaries are interior, so both neighbouring arcs exist
    for (const auto& defect : trajectory.get_defects()) {
        if (defect.position < minJunctionGap) { continue; }
        data.gaps.push_back(
            JunctionGap{ .boundary = defect.boundary,
                         .from     = arcs[defect.boundary - 1].finalState.get_position(),
                         .to       = arcs[defect.boundary].initialState.get_position() }
        );
    }
    return data;
}

void plot_trajectory(const TrajectoryPlotData& data, const std::filesystem::path& outfile, const TrajectoryPlotSettings& settings)
{
    // Quiet figure; disable gnuplot's enhanced-text parsing (so labels render literally) and its warnings
    auto fig = matplot::figure(true);
    if (fig->backend() && fig->backend()->consumes_gnuplot_commands()) {
        fig->backend()->run_command("set termoption noenhanced");
        fig->backend()->run_command("unset warnings");
    }
    fig->number_title(false);
    fig->size(2800, 1400);
    fig->title(settings.title);
    fig->font_size(22.0f);

    auto ax3d = fig->add_subplot(1, 2, 0);
    draw_trajectory_view(ax3d, data, settings, true);
    apply_axes_style(ax3d, "3-D view", true);

    auto axTop = fig->add_subplot(1, 2, 1);
    draw_trajectory_view(axTop, data, settings, false);
    apply_axes_style(axTop, "Top-down view (X-Y)", false);

    fig->save(outfile.string());
}

void plot_trajectory(
    const Trajectory& trajectory,
    astro::Integrator& integrator,
    const astro::Spacecraft& spacecraft,
    const std::filesystem::path& outfile,
    const TrajectoryPlotSettings& settings
)
{
    plot_trajectory(build_plot_data(trajectory, integrator, spacecraft, settings.minJunctionGap), outfile, settings);
}

} // namespace plotting
} // namespace hermes
} // namespace astrea

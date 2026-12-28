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

#include <hermes/sims-flanagan/plotting.hpp>

#include <algorithm>
#include <array>
#include <limits>

#include <matplot/matplot.h>

namespace astrea {
namespace hermes {
namespace plotting {

using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::s;

namespace {

// {alpha, r, g, b} with alpha = 0 for opaque; matplot ignores colours set through its 3-element overload
using Color = std::array<float, 4>;

constexpr std::array<Color, 6> SEGMENT_COLORS = {
    Color{ 0.0f, 0.000f, 0.447f, 0.741f }, Color{ 0.0f, 0.929f, 0.694f, 0.125f }, Color{ 0.0f, 0.466f, 0.674f, 0.188f },
    Color{ 0.0f, 0.494f, 0.184f, 0.556f }, Color{ 0.0f, 0.301f, 0.745f, 0.933f }, Color{ 0.0f, 0.850f, 0.325f, 0.098f },
};
constexpr Color BURN_COLOR      = { 0.0f, 0.85f, 0.0f, 0.0f };
constexpr Color BLACK           = { 0.0f, 0.0f, 0.0f, 0.0f };
constexpr Color REFERENCE_COLOR = { 0.0f, 0.6f, 0.6f, 0.6f };

// Raw km coordinates for matplot, which cannot take quantities
struct Coordinates {
    std::vector<double> x;
    std::vector<double> y;
    std::vector<double> z;

    void push_back(const astro::RadiusVector<astro::frames::primary>& r)
    {
        x.push_back(r.get_x().numerical_value_in(km));
        y.push_back(r.get_y().numerical_value_in(km));
        z.push_back(r.get_z().numerical_value_in(km));
    }
};

Coordinates to_coordinates(const astro::StateHistory& history)
{
    Coordinates coords;
    for (const auto& state : history) {
        coords.push_back(state.get_position());
    }
    return coords;
}

Coordinates to_coordinates(const std::vector<astro::RadiusVector<astro::frames::primary>>& positions)
{
    Coordinates coords;
    for (const auto& position : positions) {
        coords.push_back(position);
    }
    return coords;
}

// Largest axis-aligned span of the trajectory, used to size the burn arrows
Distance plotted_extent(const TrajectoryPlotData& data)
{
    std::array<Distance, 3> lo;
    std::array<Distance, 3> hi;
    lo.fill(std::numeric_limits<Distance>::max());
    hi.fill(std::numeric_limits<Distance>::lowest());
    for (const auto& segment : data.segments) {
        for (const auto& state : segment.history) {
            const auto r = state.get_position();
            const std::array<Distance, 3> components{ r.get_x(), r.get_y(), r.get_z() };
            for (std::size_t ii = 0; ii < 3; ++ii) {
                lo[ii] = std::min(lo[ii], components[ii]);
                hi[ii] = std::max(hi[ii], components[ii]);
            }
        }
    }
    Distance extent = Distance::zero();
    for (std::size_t ii = 0; ii < 3; ++ii) {
        if (hi[ii] > lo[ii]) { extent = std::max(extent, hi[ii] - lo[ii]); }
    }
    return extent;
}

void draw_view(const matplot::axes_handle& ax, const TrajectoryPlotData& data, const TrajectoryPlotSettings& settings, bool is3d)
{
    using namespace matplot;

    // gnuplot's 2-D autoscale ignores arrow tips, so the top-down view's limits are set from everything drawn
    std::array<double, 2> lo{ std::numeric_limits<double>::max(), std::numeric_limits<double>::max() };
    std::array<double, 2> hi{ std::numeric_limits<double>::lowest(), std::numeric_limits<double>::lowest() };
    const auto extend = [&](const Coordinates& c) {
        for (std::size_t ii = 0; ii < c.x.size(); ++ii) {
            lo = { std::min(lo[0], c.x[ii]), std::min(lo[1], c.y[ii]) };
            hi = { std::max(hi[0], c.x[ii]), std::max(hi[1], c.y[ii]) };
        }
    };

    // Draws a polyline (or marker set) in either view and returns its handle
    const auto draw = [&](const Coordinates& c, std::string_view spec) {
        extend(c);
        return is3d ? ax->plot3(c.x, c.y, c.z, spec) : ax->plot(c.x, c.y, spec);
    };

    // Draws arrows from tails along the given vectors, with exact lengths (matplot otherwise rescales them)
    const auto draw_arrows = [&](const Coordinates& tails, const Coordinates& vectors) {
        Coordinates tips;
        for (std::size_t ii = 0; ii < tails.x.size(); ++ii) {
            tips.x.push_back(tails.x[ii] + vectors.x[ii]);
            tips.y.push_back(tails.y[ii] + vectors.y[ii]);
            tips.z.push_back(tails.z[ii] + vectors.z[ii]);
        }
        extend(tips);
        return is3d ? ax->quiver3(tails.x, tails.y, tails.z, vectors.x, vectors.y, vectors.z, 0.0, "-") :
                      ax->quiver(tails.x, tails.y, vectors.x, vectors.y, 0.0, "-");
    };

    const Distance extent = plotted_extent(data);

    ax->hold(true);

    for (const auto& reference : settings.references) {
        draw(to_coordinates(reference), "-")->color(REFERENCE_COLOR).line_width(1.5f);
    }

    // Central body at the frame origin
    draw(Coordinates{ { 0.0 }, { 0.0 }, { 0.0 } }, "o")->color(BLACK).marker_size(10.0f).marker_face(true);

    for (std::size_t ii = 0; ii < data.segments.size(); ++ii) {
        const auto& segment = data.segments[ii];
        const Color& color  = SEGMENT_COLORS[ii % SEGMENT_COLORS.size()];

        // Forward segments solid, backward segments dashed
        draw(to_coordinates(segment.history), segment.isForward ? "-" : "--")->color(color).line_width(4.0f);

        // Segment boundary nodes as large squares, internal subsegment nodes as black-ringed dots
        const Coordinates nodes = to_coordinates(segment.nodes);
        Coordinates ends;
        Coordinates internal;
        for (std::size_t jj = 0; jj < nodes.x.size(); ++jj) {
            Coordinates& target = (jj == 0 || jj + 1 == nodes.x.size()) ? ends : internal;
            target.x.push_back(nodes.x[jj]);
            target.y.push_back(nodes.y[jj]);
            target.z.push_back(nodes.z[jj]);
        }
        if (!internal.x.empty()) {
            draw(internal, "o")->color(BLACK).marker_size(14.0f).marker_face(true);
            draw(internal, "o")->color(color).marker_size(10.0f).marker_face(true);
        }
        draw(ends, "s")->color(BLACK).marker_size(20.0f).marker_face(true);
        draw(ends, "s")->color(color).marker_size(15.0f).marker_face(true);
    }

    for (const auto& gap : data.gaps) {
        Coordinates c;
        c.push_back(gap.from);
        c.push_back(gap.to);
        draw(c, ":")->color(BLACK).line_width(2.5f);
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
        draw_arrows(tails, vectors)->color(BURN_COLOR).line_width(3.5f);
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

void style_axes(const matplot::axes_handle& ax, const std::string& title, bool is3d)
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
        // Square limits (see draw_view) in a square box keep the X and Y scales equal
        ax->axes_aspect_ratio(1.0f);
    }
}

} // namespace

TrajectoryPlotData build_plot_data(Trajectory& trajectory, astro::Integrator& integrator, astro::Vehicle& vehicle, const Distance& minJunctionGap)
{
    TrajectoryPlotData data;
    std::vector<astro::StateHistory> histories = trajectory.propagate_segments(integrator, vehicle);
    const auto& segments                       = trajectory.get_segments();

    const auto add_burn = [&](BurnLocation location, std::size_t segmentIndex, const Node& node, const DeltaV& burn) {
        if (burn.get_delta_v().norm() > Velocity::zero()) {
            data.burns.push_back(
                BurnArrow{ .location     = location,
                           .segmentIndex = segmentIndex,
                           .position     = node.get_state_in().get_cartesian().get_position(),
                           .deltaV       = burn.get_delta_v() }
            );
        }
    };

    for (std::size_t ii = 0; ii < segments.size(); ++ii) {
        const auto& segment     = segments[ii];
        const auto& subsegments = segment.get_subsegments();

        SegmentTrace trace{ .isForward = segment.is_forward(), .history = std::move(histories[ii]), .nodes = {} };
        for (const auto& subsegment : subsegments) {
            trace.nodes.push_back(subsegment.get_initial_node().get_state_in().get_cartesian().get_position());
        }
        trace.nodes.push_back(segment.get_final_node().get_state_in().get_cartesian().get_position());
        data.segments.push_back(std::move(trace));

        if (ii == 0) {
            add_burn(BurnLocation::DEPARTURE, ii, segment.get_initial_node(), trajectory.get_initial_burn());
        }
        for (std::size_t jj = 1; jj < subsegments.size(); ++jj) {
            add_burn(BurnLocation::INTERNAL, ii, subsegments[jj].get_initial_node(), segment.get_burns()[jj - 1]);
        }
        if (ii + 1 < segments.size()) {
            add_burn(BurnLocation::JUNCTION, ii, segment.get_final_node(), trajectory.get_burns()[ii]);

            const auto from = segment.get_final_node().get_state_in().get_cartesian().get_position();
            const auto to   = segments[ii + 1].get_initial_node().get_state_in().get_cartesian().get_position();
            if ((to - from).norm() >= minJunctionGap) {
                data.gaps.push_back(JunctionGap{ .segmentIndex = ii, .from = from, .to = to });
            }
        }
        else {
            add_burn(BurnLocation::ARRIVAL, ii, segment.get_final_node(), trajectory.get_final_burn());
        }
    }
    return data;
}

void plot_trajectory(const TrajectoryPlotData& data, const std::filesystem::path& outfile, const TrajectoryPlotSettings& settings)
{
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
    draw_view(ax3d, data, settings, true);
    style_axes(ax3d, "3-D view", true);

    auto axTop = fig->add_subplot(1, 2, 1);
    draw_view(axTop, data, settings, false);
    style_axes(axTop, "Top-down view (X-Y)", false);

    fig->save(outfile.string());
}

void plot_trajectory(Trajectory& trajectory, astro::Integrator& integrator, astro::Vehicle& vehicle, const std::filesystem::path& outfile, const TrajectoryPlotSettings& settings)
{
    plot_trajectory(build_plot_data(trajectory, integrator, vehicle, settings.minJunctionGap), outfile, settings);
}

} // namespace plotting
} // namespace hermes
} // namespace astrea

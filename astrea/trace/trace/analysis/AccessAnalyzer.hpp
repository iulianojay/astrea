/**
 * @file AccessAnalyzer.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for access analysis functions in the astrea access library.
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

#include <memory>
#include <stdexcept>
#include <vector>

#include <gtl/phmap.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/frames/definitions.hpp>
#include <astro/frames/framework/CartesianVector.hpp>
#include <astro/systems/celestial_bodies/Earth/Earth.hpp>
#include <astro/systems/celestial_body_utilities.hpp>
#include <astro/time/Date.hpp>
#include <units/units.hpp>
#include <utilities/ProgressBar.hpp>

#include <trace/analysis/PositionCache.hpp>
#include <trace/analysis/SpatialIndex.hpp>
#include <trace/platforms/sensors/Sensor.hpp>
#include <trace/risesets/AccessArray.hpp>
#include <trace/risesets/RiseSetArray.hpp>
#include <trace/trace.fwd.hpp>
#include <trace/types/typedefs.hpp>

namespace astrea {
namespace trace {


template <typename T>
concept HasSize = requires(T t) {
    { t.size() } -> std::convertible_to<std::size_t>;
};

template <typename T>
concept HasSubscriptOperator = requires(T t) {
    { &t[0] } -> std::convertible_to<std::shared_ptr<astro::PayloadPlatform<Sensor>>>;
};


template <typename T>
concept IsPlatformContainer = HasSize<T> && HasSubscriptOperator<T>;

/**
 * @brief Finds access windows between viewers, ground stations, and ground grids.
 *
 * Every visibility constraint (each field of view, and the Earth blocking the line of sight) reports a signed angular
 * margin that is non-negative when the target is visible. The geometry is sampled every resolution step h; each
 * visibility change is then located between samples by root finding on the margin, interpolating the sampled positions
 * and sensor pointings with cubic Lagrange polynomials.
 *
 * Precision, with h the resolution and eps the edge tolerance:
 * - Each reported edge is within eps of where the interpolated margin crosses zero. The interpolation error shrinks as
 *   h^4 (metres for LEO at minute-scale steps); error in the propagated ephemeris itself adds to it.
 * - An access (or loss of access) lasting at least h always contains a sample, so it is never missed.
 * - A shorter one that falls entirely between two samples is found whenever the margin, oriented so that the current
 *   state is positive, is convex over the surrounding four samples (e.g. a single pass across a field of view). The
 *   secant lines of the neighbouring steps then bound the margin from below, so the search always runs; it then
 *   golden-section searches the step down to a bracket of 2 eps, by which point a sample lies within about 0.76 eps of
 *   the margin's peak. Under convexity, the longest access that can be missed is therefore about 1.5 eps.
 * - Where the margin is not convex over those samples (it changes curvature within three steps, e.g. a target grazing
 *   the corner of a rectangular field of view), an access shorter than h can be missed. The worst case is just under h,
 *   so reduce the resolution to bound it.
 * - Within the first and last steps of the analysis window, interpolated samples are added until the step without a
 *   neighbour is shorter than eps, so the same bounds hold up to eps from either end.
 * - For grids, the satellite footprint used to cull ground points is padded by half the largest ground-track motion per
 *   step, so the sample nearest to any between-sample access is still evaluated.
 *
 * Choosing the resolution: the margin stays convex over three steps while h is short compared with the footprint
 * crossing time T_c = R_E rho / v_g, where rho = asin(r / R_E sin(theta)) - theta is the footprint's Earth central angle
 * for a nadir cone of half-angle theta at radius r, and v_g is the ground-track speed (use the narrowest footprint
 * dimension for other sensors). In LEO benchmarks against brute-force truth, steps up to 2 T_c found essentially every
 * access (misses were sub-second grazes) with millisecond-level edges; between 2 and 4 T_c, 70-98% of windows were
 * found; beyond that, most accesses shorter than h were lost. See the Trace documentation for the measurements.
 */
class AccessAnalyzer {

  public:
    /**
     * @brief Constructor for AccessAnalyzer with specified resolution and date range.
     *
     * Geometry is sampled every resolution step, and each access window edge is then refined between samples to within
     * edgeTolerance, so a coarse resolution still yields precise windows. Accesses (and gaps) shorter than a step are
     * also recovered wherever the visibility margin is convex around them over the neighbouring samples.
     *
     * @param resolution The time resolution for access calculations.
     * @param startDate The start date for the analysis.
     * @param endDate The end date for the analysis.
     * @param printProgress Flag indicating whether to print progress during calculations.
     * @param edgeTolerance Maximum error of each refined access window edge.
     */
    AccessAnalyzer(
        const Time& resolution,
        const astro::Date& startDate,
        const astro::Date& endDate,
        const bool printProgress  = false,
        const Time& edgeTolerance = 1.0 * mp_units::si::unit_symbols::ms
    ) :
        _resolution(resolution),
        _edgeTolerance(edgeTolerance),
        _startDate(startDate),
        _endDate(endDate),
        _printProgress(printProgress)
    {
        if (edgeTolerance <= Time::zero()) { throw std::invalid_argument("Access edge tolerance must be positive."); }
        create_date_vector();
        build_frame_rotations();
    }

    /**
     * @brief Destructor for AccessAnalyzer.
     */
    ~AccessAnalyzer() = default;

    /**
     * @brief Find accesses between a constellation of viewers.
     *
     * @param constel The constellation of viewers.
     * @param sys The astrodynamics system used for calculations.
     * @return AccessArray A collection of accesses between viewers.
     */
    AccessArray find_internal_accesses(ViewerConstellation& constel, const bool clearPositionCache = true);

    /**
     * @brief Find accesses between a constellation of viewers and a ground architecture.
     *
     * @param constel The constellation of viewers.
     * @param grounds The ground architecture containing ground stations.
     * @param resolution The time resolution for access calculations.
     * @param startDate The start date for the analysis.
     * @param endDate The end date for the analysis.
     * @param sys The astrodynamics system used for calculations.
     * @return AccessArray A collection of accesses between viewers and ground stations.
     */
    AccessArray find_accesses(ViewerConstellation& constel, GroundArchitecture<astro::planets::Earth>& grounds, const bool includeInternalAccesses = false);

    /**
     * @brief Find accesses between a constellation of viewers and a ground architecture.
     *
     * @param constel The constellation of viewers.
     * @param grid The grid containing ground points.
     * @return AccessArray A collection of accesses between viewers and ground stations.
     */
    AccessArray find_accesses(ViewerConstellation& constel, Grid<astro::planets::Earth>& grid, const bool includeInternalAccesses = false);

  private:
    Time _resolution;             //!< Time resolution for access calculations
    Time _edgeTolerance;          //!< Maximum error of each refined access window edge
    astro::Date _startDate;       //!< Start date for access analysis
    astro::Date _endDate;         //!< End date for access analysis
    DateVector _dates;            //!< Vector of dates, created from startDate, endDate, and resolution
    std::vector<Time> _times;     //!< Time of each date since startDate
    std::vector<EciToEcefDcm> _ecefFromEci; //!< ECI->ECEF rotation at each date; computed once because it is shared by every platform
    PositionCache _positionCache; //!< Optimized contiguous cache for platform positions
    bool _printProgress;          //!< Flag to indicate whether to print progress during calculations

    /// Radius of the sphere that blocks lines of sight between platforms, including the atmosphere
    Distance _blockingRadius = astrea::astro::get_crash_radius<astro::planets::Earth>();

    // This isn't doing anything currently, but I'm not convinced it's a terrible idea to speed up the pre-checks by
    // binning the ground points using the spatial index and only checking the corners for very dense grids.
    // SpatialIndex _spatialIndex; //!< Spatial index for ground points

    /**
     * @brief Create the sample dates from the start date, end date, and resolution.
     *
     * Samples are spaced by the resolution, with the last step shortened to end exactly at the end date.
     */
    void create_date_vector();

    /**
     * @brief Compute the ECI->ECEF rotation at every date.
     *
     * The rotation (precession, nutation, Earth rotation, polar motion) is by far the most expensive part of
     * converting a position to ECEF and depends only on the date, so it is evaluated once per date instead of once per platform.
     */
    void build_frame_rotations();

    /**
     * @brief Cache the inertial positions of viewers in a constellation for all time steps.
     *
     * @param constel The constellation of viewers for which to cache positions.
     * @return ViewerRefVec A vector of pointers to the viewers in the constellation, in the same order as the position cache entries.
     */
    ViewerRefVec cache_viewers(ViewerConstellation& constel);

    /**
     * @brief Cache the inertial positions of ground stations in a ground architecture for all time steps.
     *
     * @param grounds The ground architecture containing the ground stations to cache.
     * @return GroundStationRefVec A vector of pointers to the ground stations in the
     * architecture, in the same order as the position cache entries.
     */
    GroundStationRefVec cache_ground_points(GroundArchitecture<astro::planets::Earth>& grounds);

    /**
     * @brief Cache the inertial positions of ground points in a grid for all time steps.
     *
     * @param grid The grid containing the ground points to cache.
     * @return GroundPointRefVec A vector of pointers to the ground points in the grid, in the same order as the position cache entries.
     */
    GroundPointRefVec cache_ground_points(Grid<astro::planets::Earth>& grid);

    /**
     * @brief Sample the geometry between two cached platforms in flight at every timestep.
     *
     * The line-of-sight margin treats the Earth, including its atmosphere, as a sphere of radius _blockingRadius, so
     * links that graze the atmosphere are blocked.
     */
    std::vector<AccessInfo> build_access_info(const std::size_t& id1, const std::size_t& id2) const;

    /**
     * @brief Sample the geometry between a satellite and a surface-fixed point (grid point or ground station) over a
     * contiguous run of timesteps.
     *
     * The line-of-sight margin is the satellite's elevation above the ground point's local horizontal.
     *
     * @param satIdx Position cache index of the satellite.
     * @param groundPos Earth-fixed position of the ground point.
     * @param run Inclusive range of timestep indices to sample.
     */
    std::vector<AccessInfo>
        build_ground_access_info(const std::size_t& satIdx, const EcefRadiusVec& groundPos, const std::pair<std::size_t, std::size_t>& run) const;

    /**
     * @brief Find consecutive candidate timestep intervals for each viewer and ground point.
     *
     * @param viewers       The satellite platforms.
     * @param spatialIndex  Pre-built spatial index of the ground points.
     * @param groundPoints The indexed ground points.
     * @return Per-viewer, per-ground-point vectors of inclusive timestep intervals. Each interval is padded by two
     * timesteps on either side (where available) so the refinement has samples bracketing every visibility change.
     */
    std::vector<std::vector<std::vector<std::pair<std::size_t, std::size_t>>>>
        compute_candidate_ground_points(const ViewerRefVec& viewers, const SpatialIndex& spatialIndex, const GroundPointRefVec& groundPoints) const;

    /**
     * @brief Pre-compute Earth-fixed pointing (boresight and along-track axis) for every sensor on a platform at every timestep.
     *
     * Hoists the RIC-frame construction and boresight rotation out of the inner
     * ground-point loop so the cost is O(N_sensors * N_time) instead of
     * O(N_sensors * N_time * N_groundPoints).
     *
     * @param platform The sensor platform.
     * @return PointingTable pointings[sensor_idx][time_idx] in the Earth-fixed frame.
     */
    PointingTable compute_sensor_pointings(std::shared_ptr<astro::PayloadPlatform<Sensor>> platform) const;
};

} // namespace trace
} // namespace astrea
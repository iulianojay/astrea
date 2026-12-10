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

#include <trace/analysis/AccessAnalyzer.hpp>

#include <algorithm>
#include <array>
#include <iterator>
#include <limits>
#include <mutex>
#include <numeric>
#include <optional>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <astro/platforms/space/Constellation.hpp>
#include <astro/state/State.hpp>
#include <astro/state/StateHistory.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/systems/system_utilities.hpp>
#include <astro/time/Date.hpp>
#include <astro/utilities/conversions.hpp>
#include <utilities/parallel.hpp>

#include <trace/analysis/PositionCache.hpp>
#include <trace/analysis/SpatialIndex.hpp>
#include <trace/platforms/ground/Grid.hpp>
#include <trace/platforms/ground/GroundArchitecture.hpp>
#include <trace/platforms/ground/GroundPoint.hpp>
#include <trace/platforms/ground/GroundStation.hpp>
#include <trace/platforms/vehicles/Viewer.hpp>
#include <trace/risesets/margin_rise_sets.hpp>
#include <trace/types/typedefs.hpp>

namespace astrea {

using namespace astro::frames;
using astro::Cartesian;
using astro::Date;
using astro::Keplerian;
using astro::RadiusVector;
using astro::State;
using astro::StateHistory;
using astro::VelocityVector;

namespace trace {

using namespace mp_units;
using namespace mp_units::si;

using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;


struct AccessInfo {
    std::size_t timeIndex;    // Index of the sample time
    EcefRadiusVec radius1to2; // Vector from the first object to the second object
    Angle lineOfSight;        // Earth-blocking margin: non-negative when the line of sight is clear
};

namespace {

/// Earth central angle (rho) from the sub-satellite point to the edge of the sensor
/// footprint at elevation = 0, using the sine rule on the (Earth centre, satellite,
/// footprint-edge) triangle:  rho = arcsin(R_sat * sin(theta) / R_earth) - theta.
/// Returns pi/2 if the geometry is degenerate (sinArg >= 1).
Angle footprint_earth_central_angle(const Distance satR, const Angle halfConeAngle, const Distance rEarth)
{
    const Unitless sinArg = satR / rEarth * sin(halfConeAngle);
    if (halfConeAngle >= std::numbers::pi / 2.0 * rad || sinArg >= 1.0 * mp_units::one) {
        return std::numbers::pi / 2.0 * rad;
    }
    return asin(sinArg) - halfConeAngle;
}

/// Maximum angle from nadir covered by any sensor on a platform: the boresight's offset from nadir
/// plus the sensor's off-boresight half-angle.
/// Returns 0 rad when no sensor has a valid FOV.
Angle max_sensor_half_angle(const std::shared_ptr<Viewer>& viewer)
{
    Angle maxAngle = Angle::zero();
    for (const auto& sensor : static_cast<SensorPlatform*>(viewer.get())->get_payloads()) {
        const FieldOfView* fov = sensor.get_parameters().get_fov();
        if (fov) {
            const Angle offNadir = astro::NADIR_RIC.offset_angle(sensor.get_parameters().get_boresight());
            maxAngle = std::max(maxAngle, std::min(offNadir + fov->max_half_angle(), std::numbers::pi * rad));
        }
    }
    return maxAngle;
}

/// Angle at the sphere's centre between a point and its horizon on the sphere, or zero for a point on or inside it.
Angle horizon_angle(const Distance& radius, const Distance& blockingRadius)
{
    return radius > blockingRadius ? acos(blockingRadius / radius) : Angle::zero();
}

/// Line-of-sight margin between two points over a blocking sphere centred on the origin. The points see each other
/// exactly when the angle between them at the centre is no more than the sum of their horizon angles.
Angle line_of_sight_margin(const EcefRadiusVec& position1, const EcefRadiusVec& position2, const Distance& blockingRadius)
{
    return horizon_angle(position1.norm(), blockingRadius) + horizon_angle(position2.norm(), blockingRadius) -
           position1.offset_angle(position2);
}

/// Elevation of a target above the local horizontal of a surface point, taking the geocentric radial as vertical.
Angle elevation(const EcefRadiusVec& groundPos, const EcefRadiusVec& groundToTarget)
{
    return std::numbers::pi / 2.0 * rad - groundPos.offset_angle(groundToTarget);
}

/// Cubic Lagrange interpolation weights over the (up to) four samples around a time.
struct Stencil {
    std::size_t first               = 0;  //!< Index of the first sample in the stencil
    std::size_t count               = 0;  //!< Number of samples in the stencil
    std::array<Unitless, 4> weights = {}; //!< Weight of each sample
};

Stencil lagrange_stencil(const std::vector<Time>& times, const Time& time)
{
    Stencil stencil;
    const std::size_t nTimes = times.size();
    stencil.count            = std::min<std::size_t>(4, nTimes);
    if (stencil.count == 1) {
        stencil.weights[0] = 1.0 * mp_units::one;
        return stencil;
    }

    // Centre the stencil on the interval containing the time, shifting it inwards at the ends
    const auto upper        = std::upper_bound(times.begin(), times.end(), time);
    const std::size_t lower = std::clamp<std::size_t>(std::distance(times.begin(), upper), 1, nTimes - 1) - 1;
    stencil.first           = std::min(lower > 0 ? lower - 1 : 0, nTimes - stencil.count);

    for (std::size_t kk = 0; kk < stencil.count; ++kk) {
        Unitless weight = 1.0 * mp_units::one;
        const Time& tk  = times[stencil.first + kk];
        for (std::size_t jj = 0; jj < stencil.count; ++jj) {
            if (jj == kk) { continue; }
            const Time& tj = times[stencil.first + jj];
            weight *= (time - tj) / (tk - tj);
        }
        stencil.weights[kk] = weight;
    }
    return stencil;
}

/// Interpolates a per-timestep vector series with a stencil.
template <typename SampleAt>
EcefRadiusVec interpolate(const Stencil& stencil, const SampleAt& sampleAt)
{
    EcefRadiusVec result = sampleAt(stencil.first);
    result *= stencil.weights[0];
    for (std::size_t kk = 1; kk < stencil.count; ++kk) {
        EcefRadiusVec term = sampleAt(stencil.first + kk);
        term *= stencil.weights[kk];
        result += term;
    }
    return result;
}

SensorPointing interpolate_pointing(const Stencil& stencil, const std::vector<SensorPointing>& pointings)
{
    return { interpolate(stencil, [&](const std::size_t iTime) { return pointings[iTime].boresight; }),
             interpolate(stencil, [&](const std::size_t iTime) { return pointings[iTime].alongTrack; }) };
}

/// Geometry between two platforms at one time.
struct PairGeometry {
    EcefRadiusVec radius1to2; //!< Vector from the first platform to the second
    Angle lineOfSight;        //!< Earth-blocking margin
};

/// Geometry between two cached platforms, interpolated with a stencil.
PairGeometry
    interpolate_pair_geometry(const PositionCache& cache, const std::size_t idx1, const std::size_t idx2, const Stencil& stencil, const Distance& blockingRadius)
{
    const EcefRadiusVec pos1 =
        interpolate(stencil, [&](const std::size_t iTime) { return cache.get_position_by_index(idx1, iTime); });
    const EcefRadiusVec pos2 =
        interpolate(stencil, [&](const std::size_t iTime) { return cache.get_position_by_index(idx2, iTime); });
    return { pos2 - pos1, line_of_sight_margin(pos1, pos2, blockingRadius) };
}

/// Geometry between a cached satellite and a surface-fixed ground point, interpolated with a stencil.
PairGeometry
    interpolate_ground_geometry(const PositionCache& cache, const std::size_t satIdx, const EcefRadiusVec& groundPos, const Stencil& stencil)
{
    const EcefRadiusVec satPos =
        interpolate(stencil, [&](const std::size_t iTime) { return cache.get_position_by_index(satIdx, iTime); });
    const EcefRadiusVec radius = groundPos - satPos;
    return { radius, elevation(groundPos, -radius) };
}

/// Margin of a sensor that is absent, which never sees anything.
const Angle NEVER_VISIBLE = -std::numeric_limits<Angle>::infinity();

/// Visibility margin for one sensor pairing. The second platform is a bare point when hasSensors2 is false, so only
/// sensor 1 needs to see it. Otherwise access needs one (or, if twoWay, both) of the sensors to see the other platform.
Angle sensor_pair_margin(
    const PairGeometry& geometry,
    const FieldOfView* fov1,
    const SensorPointing& pointing1,
    const bool hasSensors2,
    const FieldOfView* fov2,
    const SensorPointing& pointing2,
    const bool twoWay
)
{
    const EcefRadiusVec& r1to2 = geometry.radius1to2;
    const Angle sees1          = fov1 ? fov1->margin(pointing1.boresight, r1to2, pointing1.alongTrack) : NEVER_VISIBLE;
    if (!hasSensors2) { return std::min(geometry.lineOfSight, sees1); }

    const Angle sees2 = fov2 ? fov2->margin(pointing2.boresight, -r1to2, pointing2.alongTrack) : NEVER_VISIBLE;
    return std::min(geometry.lineOfSight, twoWay ? std::min(sees1, sees2) : std::max(sees1, sees2));
}

/// Access windows for one sensor pairing, where sensor2 is empty when the second object is a bare ground point.
struct SensorPairAccess {
    std::size_t sensor1;
    std::optional<std::size_t> sensor2;
    RiseSetArray access;
};

/// Access windows for one platform pairing.
struct PlatformPairResult {
    RiseSetArray platformAccess; ///< Union over all sensor pairings
    std::vector<SensorPairAccess> sensorAccesses;
};

std::vector<const FieldOfView*> sensor_fovs(const SensorPlatform& platform)
{
    std::vector<const FieldOfView*> fovs;
    fovs.reserve(platform.get_payloads().size());
    for (const auto& sensor : platform.get_payloads()) {
        fovs.push_back(sensor.get_parameters().get_fov());
    }
    return fovs;
}

/// Brief accesses are only found between samples with neighbours on both sides, so the first and last intervals of the
/// analysis window are searched by appending interpolated samples that approach the end geometrically, until the
/// interval without a neighbour is within the tolerance. Interpolating keeps them clear of ephemeris noise.
template <typename MarginFunction>
void add_end_samples(
    std::vector<MarginSample<Angle>>& samples,
    const MarginSample<Angle>& end,
    const MarginSample<Angle>& neighbour,
    const MarginFunction& marginAt,
    const Time& tolerance
)
{
    const Time step = neighbour.time - end.time;
    for (Time offset = step / 2.0; abs(offset) > tolerance; offset /= 2.0) {
        samples.push_back({ end.time + offset, marginAt(end.time + offset) });
    }
}

/// Evaluate every sensor pairing between two platforms (or a platform and a bare ground point when fovs2/pointings2
/// are null). Each run holds samples at consecutive timesteps; geometryAt(stencil) interpolates the pair geometry
/// between samples so every window edge can be refined. Pure, so it is safe to call concurrently.
template <typename GeometryAt>
PlatformPairResult evaluate_sensor_pairs(
    const std::vector<std::vector<AccessInfo>>& runs,
    const std::vector<Time>& times,
    const std::vector<const FieldOfView*>& fovs1,
    const PointingTable& pointings1,
    const std::vector<const FieldOfView*>* fovs2,
    const PointingTable* pointings2,
    const bool twoWay,
    const GeometryAt& geometryAt,
    const Time& tolerance
)
{
    PlatformPairResult result;
    const bool hasSensors2      = fovs2 != nullptr;
    const std::size_t nSensors2 = hasSensors2 ? fovs2->size() : 1;
    const SensorPointing unused;
    std::vector<MarginSample<Angle>> samples;

    for (std::size_t iSensor1 = 0; iSensor1 < fovs1.size(); ++iSensor1) {
        for (std::size_t iSensor2 = 0; iSensor2 < nSensors2; ++iSensor2) {
            const FieldOfView* fov1 = fovs1[iSensor1];
            const FieldOfView* fov2 = hasSensors2 ? (*fovs2)[iSensor2] : nullptr;
            if (!fov1 && !fov2) { continue; }

            const auto marginAt = [&](const Time& time) {
                const Stencil stencil          = lagrange_stencil(times, time);
                const SensorPointing pointing1 = fov1 ? interpolate_pointing(stencil, pointings1[iSensor1]) : unused;
                const SensorPointing pointing2 = fov2 ? interpolate_pointing(stencil, (*pointings2)[iSensor2]) : unused;
                return sensor_pair_margin(geometryAt(stencil), fov1, pointing1, hasSensors2, fov2, pointing2, twoWay);
            };

            RiseSetArray sensorAccess;
            for (const auto& run : runs) {
                samples.clear();
                samples.reserve(run.size());
                for (const auto& info : run) {
                    const std::size_t iTime = info.timeIndex;
                    const Angle margin      = sensor_pair_margin(
                        { info.radius1to2, info.lineOfSight },
                        fov1,
                        fov1 ? pointings1[iSensor1][iTime] : unused,
                        hasSensors2,
                        fov2,
                        fov2 ? (*pointings2)[iSensor2][iTime] : unused,
                        twoWay
                    );
                    samples.push_back({ times[iTime], margin });
                }
                if (samples.size() > 1) {
                    const auto first       = samples[0];
                    const auto second      = samples[1];
                    const auto last        = samples.back();
                    const auto penultimate = samples[samples.size() - 2];
                    if (run.front().timeIndex == 0) { add_end_samples(samples, first, second, marginAt, tolerance); }
                    if (run.back().timeIndex + 1 == times.size()) {
                        add_end_samples(samples, last, penultimate, marginAt, tolerance);
                    }
                    std::sort(samples.begin(), samples.end(), [](const auto& a, const auto& b) {
                        return a.time < b.time;
                    });
                }
                sensorAccess |= find_rise_sets(samples, marginAt, tolerance);
            }

            if (sensorAccess.size() > 0) {
                result.platformAccess |= sensorAccess;
                result.sensorAccesses.push_back(
                    { iSensor1, hasSensors2 ? std::optional<std::size_t>(iSensor2) : std::nullopt, std::move(sensorAccess) }
                );
            }
        }
    }
    return result;
}

} // anonymous namespace


void AccessAnalyzer::create_date_vector()
{
    // Uniform steps, with the last one shortened to end exactly at the end date. A remainder within the edge tolerance
    // (e.g. rounding in the date difference) is absorbed into the last step, since near-coincident samples would make
    // the interpolation between samples ill-conditioned.
    const Time duration = _endDate - _startDate;
    _times.assign(1, Time::zero());
    while (_times.back() < duration) {
        const Time next = _times.back() + _resolution;
        _times.push_back(duration - next <= _edgeTolerance ? duration : next);
    }

    // The ends are the exact input dates, since a date rebuilt from its offset can round past the end of an ephemeris
    _dates.clear();
    _dates.reserve(_times.size());
    for (const Time& time : _times) {
        _dates.emplace_back(_startDate + time);
    }
    _dates.front() = _startDate;
    _dates.back()  = _endDate;
}

void AccessAnalyzer::build_frame_rotations()
{
    _ecefFromEci.assign(_dates.size(), EciToEcefDcm::identity());
    utilities::parallel_for(_dates.size(), [&](const std::size_t iTime) {
        _ecefFromEci[iTime] = astro::frames::get_dcm_impl<earth::icrf, earth::earth_fixed>(_dates[iTime]);
    });
}

ViewerRefVec AccessAnalyzer::cache_viewers(ViewerConstellation& constel)
{
    const std::size_t nTimesteps = _dates.size();
    ViewerRefVec viewers;
    viewers.reserve(constel.size());
    std::vector<const Viewer*> sources;
    std::vector<std::size_t> platformIndices;
    sources.reserve(constel.size());
    platformIndices.reserve(constel.size());

    // Register platforms serially so the cache's storage is fixed before the parallel fill.
    for (auto& shell : constel.get_shells()) {
        for (auto& plane : shell.get_planes()) {
            for (Viewer& viewer : plane.get_all_spacecraft()) {
                viewers.push_back(std::make_shared<Viewer>(viewer));
                sources.push_back(&viewer);
                platformIndices.push_back(_positionCache.add_platform(viewer.get_id(), nTimesteps));
            }
        }
    }

    // Every (viewer, timestep) pair writes a distinct slot.
    utilities::parallel_for(sources.size() * nTimesteps, [&](const std::size_t idx) {
        const std::size_t iViewer = idx / nTimesteps;
        const std::size_t iTime   = idx % nTimesteps;
        const EcefRadiusVec rEcef = _ecefFromEci[iTime] * sources[iViewer]->get_position(_dates[iTime]);
        _positionCache.set_position(platformIndices[iViewer], iTime, rEcef);
    });
    return viewers;
}

GroundStationRefVec AccessAnalyzer::cache_ground_points(GroundArchitecture<astro::planets::Earth>& grounds)
{
    GroundStationRefVec groundStations;
    groundStations.reserve(grounds.size());
    for (auto& ground : grounds) {
        groundStations.push_back(std::make_shared<GroundStation<astro::planets::Earth>>(ground));
        const std::size_t platformIdx = _positionCache.add_platform(ground.get_id(), 1);
        _positionCache.set_position(platformIdx, 0, ground.get_position());
    }
    return groundStations;
}

GroundPointRefVec AccessAnalyzer::cache_ground_points(Grid<astro::planets::Earth>& grid)
{
    GroundPointRefVec groundPoints;
    groundPoints.reserve(grid.size());
    for (auto& groundPoint : grid) {
        groundPoints.push_back(std::make_shared<GroundPoint<astro::planets::Earth>>(groundPoint));
        const std::size_t platformIdx = _positionCache.add_platform(groundPoint.get_id(), 1);
        _positionCache.set_position(platformIdx, 0, groundPoint.get_position());
    }
    return groundPoints;
}


AccessArray AccessAnalyzer::find_internal_accesses(ViewerConstellation& constel, const bool clearPositionCache)
{
    const std::size_t nViewers = constel.size();

    // Build position cache
    if (clearPositionCache) {
        _positionCache.clear();
        _positionCache.reserve(nViewers);
    }
    ViewerRefVec viewers = cache_viewers(constel);

    AccessArray allAccesses;
    if (nViewers < 2) { return allAccesses; }

    std::vector<PointingTable> pointings(nViewers);
    std::vector<std::vector<const FieldOfView*>> fovs(nViewers);
    for (std::size_t iViewer = 0; iViewer < nViewers; ++iViewer) {
        pointings[iViewer] = compute_sensor_pointings(viewers[iViewer]);
        fovs[iViewer]      = sensor_fovs(static_cast<SensorPlatform&>(*viewers[iViewer]));
    }

    std::vector<std::pair<std::size_t, std::size_t>> workItems;
    workItems.reserve(nViewers * (nViewers - 1) / 2);
    for (std::size_t iViewer = 0; iViewer < nViewers - 1; ++iViewer) {
        for (std::size_t jViewer = iViewer + 1; jViewer < nViewers; ++jViewer) {
            workItems.emplace_back(iViewer, jViewer);
        }
    }

    utilities::ProgressBar progressBar(workItems.size(), "\tSat->Sat Access");
    std::mutex progressMutex;
    std::vector<PlatformPairResult> results(workItems.size());
    utilities::parallel_for(workItems.size(), [&](const std::size_t idx) {
        const auto& [iViewer, jViewer] = workItems[idx];
        const std::size_t idx1         = _positionCache.get_index(viewers[iViewer]->get_id());
        const std::size_t idx2         = _positionCache.get_index(viewers[jViewer]->get_id());
        const auto geometryAt          = [&](const Stencil& stencil) {
            return interpolate_pair_geometry(_positionCache, idx1, idx2, stencil, _blockingRadius);
        };
        results[idx] = evaluate_sensor_pairs(
            { build_access_info(viewers[iViewer]->get_id(), viewers[jViewer]->get_id()) },
            _times,
            fovs[iViewer],
            pointings[iViewer],
            &fovs[jViewer],
            &pointings[jViewer],
            false,
            geometryAt,
            _edgeTolerance
        );
        if (_printProgress) {
            std::lock_guard lock(progressMutex);
            progressBar();
        }
    });

    // Sequential apply: sensors and platforms are mutated here, never from worker threads.
    for (std::size_t idx = 0; idx < workItems.size(); ++idx) {
        const auto& [iViewer, jViewer]   = workItems[idx];
        const PlatformPairResult& result = results[idx];
        if (result.platformAccess.size() == 0) { continue; }

        auto& viewer1         = viewers[iViewer];
        auto& viewer2         = viewers[jViewer];
        const std::size_t id1 = viewer1->get_id();
        const std::size_t id2 = viewer2->get_id();

        auto& sensors1 = static_cast<SensorPlatform*>(viewer1.get())->get_payloads();
        auto& sensors2 = static_cast<SensorPlatform*>(viewer2.get())->get_payloads();
        for (const auto& sensorAccess : result.sensorAccesses) {
            auto& sensor1 = sensors1[sensorAccess.sensor1];
            auto& sensor2 = sensors2[*sensorAccess.sensor2];
            sensor1.add_access(sensor2.get_id(), sensorAccess.access);
            sensor2.add_access(sensor1.get_id(), sensorAccess.access);
        }

        viewer1->add_access(id2, result.platformAccess);
        viewer2->add_access(id1, result.platformAccess);
        allAccesses[id1, id2] = result.platformAccess;
        allAccesses[id2, id1] = result.platformAccess;
    }
    if (_printProgress) {
        std::cout << std::endl;
        std::cout.flush();
    }

    return allAccesses;
}

AccessArray AccessAnalyzer::find_accesses(ViewerConstellation& constel, GroundArchitecture<astro::planets::Earth>& grounds, const bool includeInternalAccesses)
{
    // https://stackoverflow.com/questions/76230522/equation-for-the-intersection-between-a-cone-and-a-sphere

    const std::size_t nViewers = constel.size();
    const std::size_t nGrounds = grounds.size();

    // Build position cache
    _positionCache.clear();
    _positionCache.reserve(nViewers + nGrounds);

    ViewerRefVec viewers               = cache_viewers(constel);
    GroundStationRefVec groundStations = cache_ground_points(grounds);

    // Internal accesses if requested
    AccessArray allAccesses = includeInternalAccesses ? find_internal_accesses(constel, false) : AccessArray();

    std::vector<PointingTable> viewerPointings(nViewers);
    std::vector<std::vector<const FieldOfView*>> viewerFovs(nViewers);
    for (std::size_t iViewer = 0; iViewer < nViewers; ++iViewer) {
        viewerPointings[iViewer] = compute_sensor_pointings(viewers[iViewer]);
        viewerFovs[iViewer]      = sensor_fovs(static_cast<SensorPlatform&>(*viewers[iViewer]));
    }
    std::vector<PointingTable> groundPointings(nGrounds);
    std::vector<std::vector<const FieldOfView*>> groundFovs(nGrounds);
    for (std::size_t iGround = 0; iGround < nGrounds; ++iGround) {
        groundPointings[iGround] = compute_sensor_pointings(groundStations[iGround]);
        groundFovs[iGround]      = sensor_fovs(*groundStations[iGround]);
    }

    utilities::ProgressBar progressBar(nViewers * nGrounds, "\tSat->Ground Arch Access");
    std::mutex progressMutex;
    std::vector<PlatformPairResult> results(nViewers * nGrounds);
    utilities::parallel_for(results.size(), [&](const std::size_t idx) {
        const std::size_t iViewer = idx / nGrounds;
        const std::size_t iGround = idx % nGrounds;

        // If the ground station has Sensors, treat it as a SensorPlatform, otherwise, treat it as a GroundPoint
        const bool groundHasSensors = !groundFovs[iGround].empty();
        const std::size_t viewerIdx    = _positionCache.get_index(viewers[iViewer]->get_id());
        const EcefRadiusVec& groundPos = _positionCache.get_position_by_id(groundStations[iGround]->get_id(), 0);

        // Ground stations are surface-fixed, so the line of sight is limited by their horizon, as for grid points
        const auto geometryAt = [&](const Stencil& stencil) {
            return interpolate_ground_geometry(_positionCache, viewerIdx, groundPos, stencil);
        };
        results[idx] = evaluate_sensor_pairs(
            { build_ground_access_info(viewerIdx, groundPos, { 0, _dates.size() - 1 }) },
            _times,
            viewerFovs[iViewer],
            viewerPointings[iViewer],
            groundHasSensors ? &groundFovs[iGround] : nullptr,
            groundHasSensors ? &groundPointings[iGround] : nullptr,
            false,
            geometryAt,
            _edgeTolerance
        );
        if (_printProgress) {
            std::lock_guard lock(progressMutex);
            progressBar();
        }
    });

    // Sequential apply: sensors and platforms are mutated here, never from worker threads.
    for (std::size_t idx = 0; idx < results.size(); ++idx) {
        const PlatformPairResult& result = results[idx];
        if (result.platformAccess.size() == 0) { continue; }

        auto& viewer                = viewers[idx / nGrounds];
        auto& groundStation         = groundStations[idx % nGrounds];
        const bool groundHasSensors = !groundStation->get_payloads().empty();
        const std::size_t viewerId  = viewer->get_id();
        const std::size_t groundId  = groundStation->get_id();

        auto& viewerSensors = static_cast<SensorPlatform*>(viewer.get())->get_payloads();
        auto& groundSensors = groundStation->get_payloads();
        for (const auto& sensorAccess : result.sensorAccesses) {
            auto& sensor = viewerSensors[sensorAccess.sensor1];
            if (sensorAccess.sensor2) {
                auto& groundSensor = groundSensors[*sensorAccess.sensor2];
                sensor.add_access(groundSensor.get_id(), sensorAccess.access);
                groundSensor.add_access(sensor.get_id(), sensorAccess.access);
            }
            else {
                sensor.add_access(groundId, sensorAccess.access);
                groundStation->add_access(sensor.get_id(), sensorAccess.access);
            }
        }

        viewer->add_access(groundId, result.platformAccess);
        groundStation->add_access(viewerId, result.platformAccess);

        allAccesses[viewerId, groundId] = result.platformAccess;
        if (groundHasSensors) { allAccesses[groundId, viewerId] = result.platformAccess; }
    }
    if (_printProgress) {
        std::cout << std::endl;
        std::cout.flush();
    }

    return allAccesses;
}

AccessArray AccessAnalyzer::find_accesses(ViewerConstellation& constel, Grid<astro::planets::Earth>& grid, const bool includeInternalAccesses)
{
    const std::size_t nViewers = constel.size();
    const std::size_t nGrounds = grid.size();

    _positionCache.clear();
    _positionCache.reserve(nViewers + nGrounds);

    ViewerRefVec viewers           = cache_viewers(constel);
    GroundPointRefVec groundPoints = cache_ground_points(grid);

    AccessArray allAccesses = includeInternalAccesses ? find_internal_accesses(constel, false) : AccessArray();

    // Pre-compute Earth-fixed pointing per viewer/sensor/timestep.
    // Hoists RIC-frame construction out of the O(N_GP) inner loop.
    std::vector<PointingTable> viewerPointings(nViewers);
    for (std::size_t iViewer = 0; iViewer < nViewers; ++iViewer) {
        viewerPointings[iViewer] = compute_sensor_pointings(viewers[iViewer]);
    }

    // Spatial culling: restrict (viewer, ground) work to pairs where the ground point
    // falls within the satellite's sensor footprint somewhere along its ground track.
    const SpatialIndex spatialIndex(groundPoints, 2.0 * deg);
    const auto candidates = compute_candidate_ground_points(viewers, spatialIndex, groundPoints);

    // Flatten candidate pairs into a linear work list for parallel dispatch.
    std::vector<std::pair<std::size_t, std::size_t>> workItems;
    for (std::size_t iViewer = 0; iViewer < nViewers; ++iViewer) {
        for (std::size_t iGround = 0; iGround < nGrounds; ++iGround) {
            if (!candidates[iViewer][iGround].empty()) { workItems.emplace_back(iViewer, iGround); }
        }
    }

    utilities::ProgressBar progressBar(workItems.size(), "\tSat->Grid Access");
    std::mutex progressMutex;

    // Parallel access computation — each work item writes to a unique index, no locking needed.
    std::vector<PlatformPairResult> results(workItems.size());
    std::vector<std::vector<const FieldOfView*>> viewerFovs(nViewers);
    for (std::size_t iViewer = 0; iViewer < nViewers; ++iViewer) {
        viewerFovs[iViewer] = sensor_fovs(static_cast<SensorPlatform&>(*viewers[iViewer]));
    }

    utilities::parallel_for(workItems.size(), [&](const std::size_t idx) {
        const auto& [iViewer, iGround] = workItems[idx];
        const std::size_t satIdx       = _positionCache.get_index(viewers[iViewer]->get_id());
        const EcefRadiusVec& groundPos = _positionCache.get_position_by_id(groundPoints[iGround]->get_id(), 0);

        std::vector<std::vector<AccessInfo>> runs;
        runs.reserve(candidates[iViewer][iGround].size());
        for (const auto& run : candidates[iViewer][iGround]) {
            runs.push_back(build_ground_access_info(satIdx, groundPos, run));
        }
        const auto geometryAt = [&](const Stencil& stencil) {
            return interpolate_ground_geometry(_positionCache, satIdx, groundPos, stencil);
        };
        results[idx] =
            evaluate_sensor_pairs(runs, _times, viewerFovs[iViewer], viewerPointings[iViewer], nullptr, nullptr, false, geometryAt, _edgeTolerance);
        if (_printProgress) {
            std::lock_guard lock(progressMutex);
            progressBar();
        }
    });
    if (_printProgress && !workItems.empty()) { std::cout << std::endl; }

    // Apply results. Viewer-side writes only touch one viewer (and its sensors) and ground-side writes only touch
    // one ground point, so each can be done in parallel without locking. The shared output map is filled serially.
    std::vector<std::size_t> viewerBegin(nViewers + 1, 0);
    std::vector<std::size_t> groundBegin(nGrounds + 1, 0);
    std::size_t nAccessed = 0;
    for (std::size_t idx = 0; idx < workItems.size(); ++idx) {
        ++viewerBegin[workItems[idx].first + 1];
        if (results[idx].platformAccess.size() > 0) {
            ++groundBegin[workItems[idx].second + 1];
            ++nAccessed;
        }
    }
    // workItems is built viewer-major, so each viewer's items are already contiguous.
    std::partial_sum(viewerBegin.begin(), viewerBegin.end(), viewerBegin.begin());
    std::partial_sum(groundBegin.begin(), groundBegin.end(), groundBegin.begin());
    std::vector<std::size_t> groundItems(nAccessed);
    {
        std::vector<std::size_t> fill(groundBegin.begin(), groundBegin.end() - 1);
        for (std::size_t idx = 0; idx < workItems.size(); ++idx) {
            if (results[idx].platformAccess.size() > 0) { groundItems[fill[workItems[idx].second]++] = idx; }
        }
    }

    // Ground-side writes read the results, so they run before the viewer pass that moves results into per-viewer arrays.
    utilities::parallel_for(nGrounds, [&](const std::size_t iGround) {
        auto& groundPoint = groundPoints[iGround];
        for (std::size_t item = groundBegin[iGround]; item < groundBegin[iGround + 1]; ++item) {
            const std::size_t idx            = groundItems[item];
            const PlatformPairResult& result = results[idx];
            auto& viewer                     = viewers[workItems[idx].first];
            const auto& sensors              = static_cast<SensorPlatform*>(viewer.get())->get_payloads();
            groundPoint->add_access(viewer->get_id(), result.platformAccess);
            for (const auto& sensorAccess : result.sensorAccesses) {
                groundPoint->add_access(sensors[sensorAccess.sensor1].get_id(), sensorAccess.access);
            }
        }
    });

    std::vector<AccessArray> viewerAccesses(nViewers);
    utilities::parallel_for(nViewers, [&](const std::size_t iViewer) {
        auto& viewer               = viewers[iViewer];
        auto& sensors              = static_cast<SensorPlatform*>(viewer.get())->get_payloads();
        const std::size_t viewerId = viewer->get_id();
        viewerAccesses[iViewer].reserve(viewerBegin[iViewer + 1] - viewerBegin[iViewer]);
        for (std::size_t idx = viewerBegin[iViewer]; idx < viewerBegin[iViewer + 1]; ++idx) {
            PlatformPairResult& result = results[idx];
            if (result.platformAccess.size() == 0) { continue; }
            const std::size_t groundId = groundPoints[workItems[idx].second]->get_id();
            viewer->add_access(groundId, result.platformAccess);
            for (const auto& sensorAccess : result.sensorAccesses) {
                sensors[sensorAccess.sensor1].add_access(groundId, sensorAccess.access);
            }
            viewerAccesses[iViewer][viewerId, groundId] = std::move(result.platformAccess);
        }
    });

    allAccesses.reserve(allAccesses.size() + nAccessed);
    for (auto& accesses : viewerAccesses) {
        allAccesses.merge(std::move(accesses));
    }

    return allAccesses;
}

std::vector<AccessInfo> AccessAnalyzer::build_access_info(const std::size_t& id1, const std::size_t& id2) const
{
    const std::size_t idx1 = _positionCache.get_index(id1);
    const std::size_t idx2 = _positionCache.get_index(id2);
    std::vector<AccessInfo> accessInfo;
    accessInfo.reserve(_dates.size());
    for (std::size_t ii = 0; ii < _dates.size(); ++ii) {
        const auto& pos1 = _positionCache.get_position_by_index(idx1, ii);
        const auto& pos2 = _positionCache.get_position_by_index(idx2, ii);
        accessInfo.push_back({ ii, pos2 - pos1, line_of_sight_margin(pos1, pos2, _blockingRadius) });
    }
    return accessInfo;
}

std::vector<AccessInfo>
    AccessAnalyzer::build_ground_access_info(const std::size_t& satIdx, const EcefRadiusVec& groundPos, const std::pair<std::size_t, std::size_t>& run) const
{
    std::vector<AccessInfo> accessInfo;
    accessInfo.reserve(run.second - run.first + 1);
    for (std::size_t ii = run.first; ii <= run.second; ++ii) {
        const EcefRadiusVec radius = groundPos - _positionCache.get_position_by_index(satIdx, ii);
        accessInfo.push_back({ ii, radius, elevation(groundPos, -radius) });
    }
    return accessInfo;
}

PointingTable AccessAnalyzer::compute_sensor_pointings(std::shared_ptr<SensorPlatform> platform) const
{
    static const astro::RadiusVector<astro::frames::dynamic::ric> IN_TRACK_RIC = { 0.0 * astrea::detail::distance_unit,
                                                                                   1.0 * astrea::detail::distance_unit,
                                                                                   0.0 * astrea::detail::distance_unit };

    const std::size_t nTimesteps = _dates.size();
    const std::size_t nSensors   = platform->get_payloads().size();
    PointingTable pointings(nSensors, std::vector<SensorPointing>(nTimesteps));

    const auto& payloads = platform->get_payloads();
    const bool anyFov    = std::any_of(payloads.begin(), payloads.end(), [](const Sensor& sensor) {
        return sensor.get_parameters().get_fov() != nullptr;
    });
    if (!anyFov) { return pointings; }

    std::vector<const Sensor*> sensors;
    sensors.reserve(nSensors);
    for (const auto& sensor : platform->get_payloads()) {
        sensors.push_back(&sensor);
    }

    utilities::parallel_for(nTimesteps, [&](const std::size_t iTime) {
        const auto& date     = _dates[iTime];
        const auto parentPos = platform->get_position(date);
        const auto parentVel = platform->get_velocity(date);
        const auto frame     = astro::frames::dynamic::ric.instantaneous(parentPos, parentVel);
        const EcefRadiusVec alongTrack = _ecefFromEci[iTime] * EciRadiusVec(frame.rotate_out_of_this_frame(IN_TRACK_RIC, date));
        for (std::size_t iSensor = 0; iSensor < nSensors; ++iSensor) {
            if (!sensors[iSensor]->get_parameters().get_fov()) { continue; }
            const EcefRadiusVec boresight =
                _ecefFromEci[iTime] *
                EciRadiusVec(frame.rotate_out_of_this_frame(sensors[iSensor]->get_parameters().get_boresight(), date));
            pointings[iSensor][iTime] = { boresight, alongTrack };
        }
    });
    return pointings;
}

std::vector<std::vector<std::vector<std::pair<std::size_t, std::size_t>>>>
    AccessAnalyzer::compute_candidate_ground_points(const ViewerRefVec& viewers, const SpatialIndex& spatialIndex, const GroundPointRefVec& groundPoints) const
{
    const std::size_t nViewers = viewers.size();
    const std::size_t nGrounds = groundPoints.size();
    const std::size_t nTimes   = _dates.size();

    std::vector<std::vector<std::vector<std::pair<std::size_t, std::size_t>>>> candidates(
        nViewers, std::vector<std::vector<std::pair<std::size_t, std::size_t>>>(nGrounds)
    );
    if (groundPoints.empty()) { return candidates; }
    Distance minGroundRadius = groundPoints.front()->get_position().norm();
    for (const auto& ground : groundPoints) {
        minGroundRadius = std::min(minGroundRadius, ground->get_position().norm());
    }
    // Each viewer fills only its own candidates[iViewer] row.
    utilities::parallel_for(nViewers, [&](const std::size_t iViewer) {
        const Angle maxHalfAngle = max_sensor_half_angle(viewers[iViewer]);
        if (maxHalfAngle <= 0.0 * deg) { return; }

        const std::size_t viewerIdx = _positionCache.get_index(viewers[iViewer]->get_id());

        // Pad the footprint by half the largest ground-track step, so the sample nearest to an access that falls
        // entirely between samples is still a candidate for the refinement to search around.
        Angle maxStep = Angle::zero();
        for (std::size_t iTime = 1; iTime < nTimes; ++iTime) {
            const auto& previous = _positionCache.get_position_by_index(viewerIdx, iTime - 1);
            maxStep = std::max(maxStep, previous.offset_angle(_positionCache.get_position_by_index(viewerIdx, iTime)));
        }
        const Angle pad = 1.0 * deg + maxStep / 2.0;

        std::vector<std::size_t> nearby; // reused across timesteps to avoid reallocating
        for (std::size_t iTime = 0; iTime < nTimes; ++iTime) {
            const auto& satPos    = _positionCache.get_position_by_index(viewerIdx, iTime);
            const Distance satR   = satPos.norm();
            const Angle footprint = footprint_earth_central_angle(satR, maxHalfAngle, minGroundRadius);
            const Angle lat       = asin(satPos.get_z() / satR);
            const Angle lon       = atan2(satPos.get_y(), satPos.get_x());
            nearby.clear();
            spatialIndex.get_nearby_ground_points(lat, lon, footprint + pad, nearby);
            for (const auto iGround : nearby) {
                auto& intervals = candidates[iViewer][iGround];
                if (!intervals.empty() && intervals.back().second + 1 == iTime) { intervals.back().second = iTime; }
                else {
                    intervals.emplace_back(iTime, iTime);
                }
            }
        }

        // Widen each interval by samples outside the footprint, which bracket any visibility change and give every
        // interval touching a candidate neighbours on both sides for the brief-access search, then merge intervals
        // that touch
        static constexpr std::size_t kPadSamples = 2;
        for (auto& intervals : candidates[iViewer]) {
            std::vector<std::pair<std::size_t, std::size_t>> padded;
            padded.reserve(intervals.size());
            for (const auto& [first, last] : intervals) {
                const std::size_t paddedFirst = first > kPadSamples ? first - kPadSamples : 0;
                const std::size_t paddedLast  = std::min(last + kPadSamples, nTimes - 1);
                if (!padded.empty() && paddedFirst <= padded.back().second + 1) { padded.back().second = paddedLast; }
                else {
                    padded.emplace_back(paddedFirst, paddedLast);
                }
            }
            intervals = std::move(padded);
        }
    });
    return candidates;
}

} // namespace trace
} // namespace astrea
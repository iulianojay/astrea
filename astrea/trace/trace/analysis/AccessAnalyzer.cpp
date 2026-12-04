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
    Time time;                // Time of access
    EcefRadiusVec radius1to2; // Vector from the first object to the second object at the time of access
    bool isOcculted;          // Flag indicating if the access is occulted
    std::size_t timeIndex = 0;
};

/// Per-viewer result for one (viewer, ground-point) work item.
struct PairResult {
    RiseSetArray platformAccess;                                      ///< Union over all sensors
    std::vector<std::pair<std::size_t, RiseSetArray>> sensorAccesses; ///< (sensor_idx, access_windows)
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

/// FieldOfView::contains only does rotation-invariant geometry, but its signature is typed to ICRF.
/// Relabelling is valid as long as every vector passed in one call shares the same underlying frame
/// (here: Earth-fixed), which lets us skip a per-pair ECEF->ICRF rotation at every timestep.
EciRadiusVec as_fov_frame(const EcefRadiusVec& v) { return EciRadiusVec(v.get_x(), v.get_y(), v.get_z()); }

/// Converts a flat (time, inView) visibility sequence into rise/set intervals.
/// Handles the bookend conditions at t=start and t=end.
RiseSetArray compute_rise_sets(const std::vector<std::pair<Time, bool>>& visibility)
{
    if (visibility.empty()) { return {}; }

    Time rise, set;
    bool insideAccess = false;
    RiseSetArray access;
    const Time start = visibility.front().first;
    const Time end   = visibility.back().first;

    for (const auto& [time, inView] : visibility) {
        if (time == start) {
            insideAccess = inView;
            if (insideAccess) { rise = start; }
            set = start;
            continue;
        }
        // At the final sample: close any open interval and stop.
        if (time == end && insideAccess && inView) {
            access.append(rise, end);
            continue;
        }

        if (insideAccess && !inView) {
            insideAccess = false;
            if (rise < set) { access.append(rise, set); } // skip zero-duration intervals
        }
        else if (insideAccess) {
            set = time;
        }
        else if (inView) {
            insideAccess = true;
            rise = set = time;
        }
    }
    return access;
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

/// Evaluate every sensor pairing between two platforms (or a platform and a bare ground point when
/// fovs2/pointings2 are null) from precomputed Earth-fixed geometry. Pure, so it is safe to call concurrently.
PlatformPairResult evaluate_sensor_pairs(
    const std::vector<AccessInfo>& accessInfo,
    const std::vector<const FieldOfView*>& fovs1,
    const PointingTable& pointings1,
    const std::vector<const FieldOfView*>* fovs2,
    const PointingTable* pointings2,
    const bool twoWay
)
{
    PlatformPairResult result;
    if (accessInfo.empty()) { return result; }

    const std::size_t nSensors2 = fovs2 ? fovs2->size() : 1;
    std::vector<std::pair<Time, bool>> visibility;
    visibility.reserve(accessInfo.size());

    for (std::size_t iSensor1 = 0; iSensor1 < fovs1.size(); ++iSensor1) {
        for (std::size_t iSensor2 = 0; iSensor2 < nSensors2; ++iSensor2) {
            const FieldOfView* fov1 = fovs1[iSensor1];
            const FieldOfView* fov2 = fovs2 ? (*fovs2)[iSensor2] : nullptr;
            if (!fov1 && !fov2) { continue; }

            visibility.clear();
            for (const auto& info : accessInfo) {
                bool inView = false;
                if (!info.isOcculted) {
                    const EciRadiusVec r1to2 = as_fov_frame(info.radius1to2);
                    bool sees1               = false;
                    if (fov1) {
                        const auto& p1 = pointings1[iSensor1][info.timeIndex];
                        sees1          = fov1->contains(as_fov_frame(p1.boresight), r1to2, as_fov_frame(p1.alongTrack));
                    }
                    if (!fovs2) { inView = sees1; }
                    else {
                        bool sees2 = false;
                        if (fov2) {
                            const auto& p2 = (*pointings2)[iSensor2][info.timeIndex];
                            sees2 = fov2->contains(as_fov_frame(p2.boresight), -r1to2, as_fov_frame(p2.alongTrack));
                        }
                        inView = twoWay ? (sees1 && sees2) : (sees1 || sees2);
                    }
                }
                visibility.emplace_back(info.time, inView);
            }

            RiseSetArray sensorAccess = compute_rise_sets(visibility);
            if (sensorAccess.size() > 0) {
                result.platformAccess |= sensorAccess;
                result.sensorAccesses.push_back(
                    { iSensor1, fovs2 ? std::optional<std::size_t>(iSensor2) : std::nullopt, std::move(sensorAccess) }
                );
            }
        }
    }
    return result;
}

} // anonymous namespace


void AccessAnalyzer::create_date_vector()
{
    // Fill
    Time time = 0.0 * s;
    _dates.clear();
    _dates.emplace_back(_startDate);
    while (_startDate + time < _endDate) {
        if (_startDate + time + _resolution >= _endDate) { time = _endDate - _startDate; }
        else {
            time += _resolution;
        }
        _dates.emplace_back(_startDate + time);
    }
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
        const auto accessInfo          = build_access_info(viewers[iViewer]->get_id(), viewers[jViewer]->get_id());
        results[idx] =
            evaluate_sensor_pairs(accessInfo, fovs[iViewer], pointings[iViewer], &fovs[jViewer], &pointings[jViewer], false);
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
        const auto accessInfo       = build_access_info(viewers[iViewer]->get_id(), groundStations[iGround]->get_id());
        results[idx]                = evaluate_sensor_pairs(
            accessInfo,
            viewerFovs[iViewer],
            viewerPointings[iViewer],
            groundHasSensors ? &groundFovs[iGround] : nullptr,
            groundHasSensors ? &groundPointings[iGround] : nullptr,
            false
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
    std::vector<PairResult> results(workItems.size());

    utilities::parallel_for(workItems.size(), [&](const std::size_t idx) {
        const auto& [iViewer, iGround] = workItems[idx];
        const auto accessInfo =
            build_ground_access_info(viewers[iViewer]->get_id(), groundPoints[iGround]->get_id(), candidates[iViewer][iGround]);

        PairResult& result  = results[idx];
        std::size_t iSensor = 0;
        for (const auto& sensor : static_cast<SensorPlatform*>(viewers[iViewer].get())->get_payloads()) {
            const FieldOfView* fov = sensor.get_parameters().get_fov();
            if (fov) {
                const RiseSetArray sensorAccess =
                    find_sensor_accesses_precomputed(accessInfo, viewerPointings[iViewer][iSensor], fov);
                if (sensorAccess.size() > 0) {
                    result.platformAccess |= sensorAccess;
                    result.sensorAccesses.emplace_back(iSensor, sensorAccess);
                }
            }
            ++iSensor;
        }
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
            const std::size_t idx    = groundItems[item];
            const PairResult& result = results[idx];
            auto& viewer             = viewers[workItems[idx].first];
            const auto& sensors      = static_cast<SensorPlatform*>(viewer.get())->get_payloads();
            groundPoint->add_access(viewer->get_id(), result.platformAccess);
            for (const auto& [iSensor, sensorAccess] : result.sensorAccesses) {
                groundPoint->add_access(sensors[iSensor].get_id(), sensorAccess);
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
            PairResult& result = results[idx];
            if (result.platformAccess.size() == 0) { continue; }
            const std::size_t groundId = groundPoints[workItems[idx].second]->get_id();
            viewer->add_access(groundId, result.platformAccess);
            for (const auto& [iSensor, sensorAccess] : result.sensorAccesses) {
                sensors[iSensor].add_access(groundId, sensorAccess);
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
        AccessInfo info;
        info.time       = _dates[ii] - _startDate;
        info.radius1to2 = pos2 - pos1;
        info.isOcculted = is_central_body_occulting(pos1, pos2, true);
        info.timeIndex  = ii;
        accessInfo.push_back(info);
    }
    return accessInfo;
}

std::vector<AccessInfo> AccessAnalyzer::build_ground_access_info(
    const std::size_t& satId,
    const std::size_t& gpId,
    const std::vector<std::pair<std::size_t, std::size_t>>& intervals
) const
{
    // Fast path for satellite-to-surface-point access: the ground position is fixed, so
    // pre-compute dot(gp, gp) once and check each timestep with the cheap elevation test
    //   dot(satPos, gpPos) >= dot(gpPos, gpPos)  ⟺  elevation >= 0°
    // This avoids the asin/acos calls inside is_central_body_occulting.
    const auto& groundPos    = _positionCache.get_position_by_id(gpId, 0);
    const auto gpDotGp       = groundPos.dot(groundPos);
    const std::size_t satIdx = _positionCache.get_index(satId);

    std::vector<AccessInfo> accessInfo;
    const auto appendExcluded = [&](std::size_t index) {
        AccessInfo info;
        info.time       = _dates[index] - _startDate;
        info.isOcculted = true;
        info.timeIndex  = index;
        accessInfo.push_back(info);
    };
    if (!intervals.empty() && intervals.front().first != 0) { appendExcluded(0); }
    for (const auto& [first, last] : intervals) {
        for (std::size_t ii = first; ii <= last; ++ii) {
            const auto& satPos = _positionCache.get_position_by_index(satIdx, ii);
            AccessInfo info;
            info.time       = _dates[ii] - _startDate;
            info.radius1to2 = groundPos - satPos;
            info.isOcculted = (satPos.dot(groundPos) < gpDotGp);
            info.timeIndex  = ii;
            accessInfo.push_back(info);
        }
        if (last + 1 < _dates.size()) { appendExcluded(last + 1); }
    }
    if (!accessInfo.empty() && accessInfo.back().timeIndex != _dates.size() - 1) { appendExcluded(_dates.size() - 1); }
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

        const std::size_t viewerId = viewers[iViewer]->get_id();
        std::vector<std::size_t> nearby; // reused across timesteps to avoid reallocating
        for (std::size_t iTime = 0; iTime < _dates.size(); ++iTime) {
            const auto& satPos    = _positionCache.get_position_by_id(viewerId, iTime);
            const Distance satR   = satPos.norm();
            const Angle footprint = footprint_earth_central_angle(satR, maxHalfAngle, minGroundRadius);
            const Angle lat       = asin(satPos.get_z() / satR);
            const Angle lon       = atan2(satPos.get_y(), satPos.get_x());
            nearby.clear();
            spatialIndex.get_nearby_ground_points(lat, lon, footprint + 1.0 * deg, nearby);
            for (const auto iGround : nearby) {
                auto& intervals = candidates[iViewer][iGround];
                if (!intervals.empty() && intervals.back().second + 1 == iTime) { intervals.back().second = iTime; }
                else {
                    intervals.emplace_back(iTime, iTime);
                }
            }
        }
    });
    return candidates;
}

RiseSetArray AccessAnalyzer::find_sensor_accesses_precomputed(
    const std::vector<AccessInfo>& accessInfo,
    const std::vector<SensorPointing>& pointingEarthFixed,
    const FieldOfView* fov
) const
{
    if (accessInfo.empty()) { return {}; }

    std::vector<std::pair<Time, bool>> visibility;
    visibility.reserve(accessInfo.size());
    for (std::size_t iTime = 0; iTime < accessInfo.size(); ++iTime) {
        const auto& info = accessInfo[iTime];
        bool inView      = false;
        if (!info.isOcculted) {
            const auto& pointing = pointingEarthFixed[info.timeIndex];
            inView =
                fov->contains(as_fov_frame(pointing.boresight), as_fov_frame(info.radius1to2), as_fov_frame(pointing.alongTrack));
        }
        visibility.emplace_back(info.time, inView);
    }
    return compute_rise_sets(visibility);
}

bool AccessAnalyzer::can_objects_ever_access_each_other(const std::size_t& id1, const std::size_t& id2, const bool atmosphereBlocks) const
{
    // in case a ground point with only one position is compared to a viewer with many positions
    for (std::size_t ii = 0; ii < _dates.size(); ++ii) {
        if (!is_central_body_occulting(_positionCache.get_position_by_id(id1, ii), _positionCache.get_position_by_id(id2, ii), atmosphereBlocks)) {
            return true;
        }
    }
    return false;
}

bool AccessAnalyzer::is_central_body_occulting(const EcefRadiusVec& position1, const EcefRadiusVec& position2, const bool atmosphereBlocks) const
{
    // NOTE: Only checking one direction. Blocking 1->2 automatically means blocking 2->1
    // NOTE: Assumes spherical central body

    // Also make EciRadiusVec a class with utilities like magnitude, etc.
    const EcefRadiusVec nadir1 = -position1;
    const Distance nadir1Mag   = nadir1.norm();

    // TODO: This subtraction will be duplicated many times. Look into doing elsewhere
    const EcefRadiusVec radius1to2 = position2 - position1;

    // Get edge angle of Earth
    const Distance atmosphereHeight =
        atmosphereBlocks ? astrea::astro::get_crash_radius<astro::planets::Earth>() : Distance::zero();
    const Distance radiusEarthMag = astrea::astro::get_equatorial_radius<astro::planets::Earth>() + atmosphereHeight;
    const Angle earthLimbAngle = asin(radiusEarthMag / nadir1Mag); // Assume this is good for all angles (circular Earth) - TODO: Fix

    // Get angle from boresight and sat to nadir
    const Angle satelliteNadirAngle = nadir1.offset_angle(radius1to2);

    // If nadir->object angle greater than Earth limb, Earth cannot block
    if (satelliteNadirAngle <= earthLimbAngle) {
        // Satellite is within Earth limb, check which is closer
        const Distance radius1to2Mag  = radius1to2.norm();
        const Distance earthLimbRange = nadir1Mag * cos(earthLimbAngle);

        // If outside farthest Earth limb distance - Earth must be blocking
        // the 1km is to avoid floating point errors
        if (radius1to2Mag > earthLimbRange + 1.0 * km) { return true; }
    }
    return false;
}


} // namespace trace
} // namespace astrea
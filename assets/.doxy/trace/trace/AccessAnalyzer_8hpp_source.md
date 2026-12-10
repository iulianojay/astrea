

# File AccessAnalyzer.hpp

[**File List**](files.md) **>** [**analysis**](dir_46c4498db40ce3dbd9ced60b5dc27dd1.md) **>** [**AccessAnalyzer.hpp**](AccessAnalyzer_8hpp.md)

[Go to the documentation of this file](AccessAnalyzer_8hpp.md)


```C++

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

class AccessAnalyzer {

  public:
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

    ~AccessAnalyzer() = default;

    AccessArray find_internal_accesses(ViewerConstellation& constel, const bool clearPositionCache = true);

    AccessArray find_accesses(ViewerConstellation& constel, GroundArchitecture<astro::planets::Earth>& grounds, const bool includeInternalAccesses = false);

    AccessArray find_accesses(ViewerConstellation& constel, Grid<astro::planets::Earth>& grid, const bool includeInternalAccesses = false);

  private:
    Time _resolution;             
    Time _edgeTolerance;          
    astro::Date _startDate;       
    astro::Date _endDate;         
    DateVector _dates;            
    std::vector<Time> _times;     
    std::vector<EciToEcefDcm> _ecefFromEci; 
    PositionCache _positionCache; 
    bool _printProgress;          

    Distance _blockingRadius = astrea::astro::get_crash_radius<astro::planets::Earth>();

    // This isn't doing anything currently, but I'm not convinced it's a terrible idea to speed up the pre-checks by
    // binning the ground points using the spatial index and only checking the corners for very dense grids.
    // SpatialIndex _spatialIndex; //!< Spatial index for ground points

    void create_date_vector();

    void build_frame_rotations();

    ViewerRefVec cache_viewers(ViewerConstellation& constel);

    GroundStationRefVec cache_ground_points(GroundArchitecture<astro::planets::Earth>& grounds);

    GroundPointRefVec cache_ground_points(Grid<astro::planets::Earth>& grid);

    std::vector<AccessInfo> build_access_info(const std::size_t& id1, const std::size_t& id2) const;

    std::vector<AccessInfo>
        build_ground_access_info(const std::size_t& satIdx, const EcefRadiusVec& groundPos, const std::pair<std::size_t, std::size_t>& run) const;

    std::vector<std::vector<std::vector<std::pair<std::size_t, std::size_t>>>>
        compute_candidate_ground_points(const ViewerRefVec& viewers, const SpatialIndex& spatialIndex, const GroundPointRefVec& groundPoints) const;

    PointingTable compute_sensor_pointings(std::shared_ptr<astro::PayloadPlatform<Sensor>> platform) const;
};

} // namespace trace
} // namespace astrea
```



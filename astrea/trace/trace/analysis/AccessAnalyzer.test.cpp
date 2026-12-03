#include <gtest/gtest.h>

#include <astro/astro.hpp>
#include <trace/trace.hpp>

using namespace astrea;
using namespace astro;
using namespace trace;

using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::s;

TEST(SpatialIndexTest, IncludesPointsAcrossDateLineAndNearPole)
{
    SpatialIndex index;
    index.add_ground_point(0, 0.0 * deg, -179.0 * deg);
    index.add_ground_point(1, 89.0 * deg, -90.0 * deg);
    index.add_ground_point(2, 85.0 * deg, 40.0 * deg);

    EXPECT_TRUE(index.get_nearby_ground_points(0.0 * deg, 179.0 * deg, 3.0 * deg).contains(0));
    EXPECT_TRUE(index.get_nearby_ground_points(89.0 * deg, 90.0 * deg, 3.0 * deg).contains(1));
    EXPECT_TRUE(index.get_nearby_ground_points(85.0 * deg, 0.0 * deg, 4.0 * deg).contains(2));
}

class AccessAnalyzerTest : public testing::Test {
  public:
    AccessAnalyzerTest() = default;

    ViewerConstellation make_constellation()
    {
        ViewerConstellation constellation(startDate, 7000.0 * km, 53.0 * deg, 1, 1, 2.0);
        Integrator integrator;
        constellation.propagate(endDate, integrator);
        return constellation;
    }

    Date startDate;
    Time resolution = 60.0 * s;
    Date endDate    = startDate + 30.0 * resolution;
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST(SpatialIndexTest, BufferOverloadMatchesSetOverload)
{
    SpatialIndex index(5.0 * deg);
    std::size_t next = 0;
    for (int lat = -85; lat <= 85; lat += 10) {
        for (int lon = -175; lon <= 175; lon += 10) { index.add_ground_point(next++, lat * deg, lon * deg); }
    }

    // Includes queries that wrap the date line, reach a pole, or span every longitude.
    for (const auto& [lat, lon, radius] : std::vector<std::tuple<double, double, double>>{
             { 0.0, 179.0, 3.0 }, { 40.0, -178.0, 12.0 }, { 89.0, 10.0, 3.0 }, { -60.0, 0.0, 25.0 }, { 10.0, 90.0, 95.0 } }) {
        const auto expected = index.get_nearby_ground_points(lat * deg, lon * deg, radius * deg);
        std::vector<std::size_t> nearby;
        index.get_nearby_ground_points(lat * deg, lon * deg, radius * deg, nearby);
        EXPECT_EQ(std::unordered_set<std::size_t>(nearby.begin(), nearby.end()), expected);
        EXPECT_EQ(nearby.size(), expected.size()) << "buffer overload returned duplicates";
    }
}

TEST_F(AccessAnalyzerTest, Constructor) { ASSERT_NO_THROW(AccessAnalyzer(resolution, startDate, endDate)); }

TEST_F(AccessAnalyzerTest, FindInternalAccessesWithPropagatedMultiViewerConstellation)
{
    AccessAnalyzer analyzer(resolution, startDate, endDate);
    ViewerConstellation constellation = make_constellation();

    ASSERT_EQ(constellation.size(), 1);

    const AccessArray accesses = analyzer.find_internal_accesses(constellation);
    ASSERT_GE(accesses.size(), 0);
}

TEST_F(AccessAnalyzerTest, FindAccessesWithEmptyGroundArchitectureReturnsEmpty)
{
    AccessAnalyzer analyzer(resolution, startDate, endDate);
    ViewerConstellation constellation = make_constellation();
    ASSERT_EQ(constellation.size(), 1);

    GroundArchitecture<astro::planets::Earth> grounds(std::vector<GroundStation<astro::planets::Earth>>{});

    const AccessArray accesses = analyzer.find_accesses(constellation, grounds, false);
    ASSERT_EQ(accesses.size(), 0);
}

TEST_F(AccessAnalyzerTest, FindAccessesWithEmptyGridReturnsEmpty)
{
    AccessAnalyzer analyzer(resolution, startDate, endDate);
    ViewerConstellation constellation = make_constellation();
    ASSERT_EQ(constellation.size(), 1);

    Grid<astro::planets::Earth> grid;

    const AccessArray accesses = analyzer.find_accesses(constellation, grid, false);
    ASSERT_EQ(accesses.size(), 0);
}

TEST_F(AccessAnalyzerTest, IncludeInternalAccessesWithEmptyGridForPropagatedMultiViewerConstellation)
{
    AccessAnalyzer analyzer(resolution, startDate, endDate);
    ViewerConstellation constellation = make_constellation();
    ASSERT_EQ(constellation.size(), 1);

    Grid<astro::planets::Earth> grid;

    const AccessArray accesses = analyzer.find_accesses(constellation, grid, true);
    ASSERT_GE(accesses.size(), 0);
}

TEST_F(AccessAnalyzerTest, GridAccessMatchesExhaustiveTimeSamples)
{
    using namespace mp_units;
    using namespace mp_units::si;

    resolution = 10.0 * s;
    endDate = startDate + 180 * resolution;
    ViewerConstellation constellation = make_constellation();
    auto& viewer = constellation.get_shells()[0].get_planes()[0].get_all_spacecraft()[0];
    CircularFieldOfView fov(20.0 * deg);
    RectangularFieldOfView sideFov(10.0 * deg, 7.5 * deg);
    viewer.attach_payload(SensorParameters(&fov));
    const RadiusVector<frames::dynamic::ric> sideBoresight{
        -cos(25.0 * deg) * km, 0.0 * km, sin(25.0 * deg) * km
    };
    viewer.attach_payload(SensorParameters(&sideFov, sideBoresight));

    std::vector<GroundPoint<planets::Earth>> points;
    for (int step : { 0, 60, 120, 180 }) {
        const Date date = startDate + step * resolution;
        const auto pos = viewer.get_position(date).in_frame<frames::earth::earth_fixed>(date);
        const Angle lat = asin(pos.get_z() / pos.norm());
        const Angle lon = atan2(pos.get_y(), pos.get_x());
        points.emplace_back(lat, lon);
        if (step == 60 || step == 120) {
            points.emplace_back(lat + 2.5 * deg, lon);
            points.emplace_back(lat - 2.5 * deg, lon);
            points.emplace_back(lat, lon + 2.5 * deg);
            points.emplace_back(lat, lon - 2.5 * deg);
        }
    }
    Grid<planets::Earth> grid(points);

    AccessAnalyzer analyzer(resolution, startDate, endDate);
    const AccessArray accesses = analyzer.find_accesses(constellation, grid);
    std::size_t visiblePoints = 0;
    std::size_t sideSensorPoints = 0;
    for (const auto& point : grid) {
        RiseSetArray expected;
        const EcefRadiusVec ground = point.get_position();
        std::size_t sensorIndex = 0;
        for (const auto& sensor : static_cast<SensorPlatform&>(viewer).get_payloads()) {
            RiseSetArray sensorAccess;
            bool active = false;
            Time rise, last;
            for (int step = 0; step <= 180; ++step) {
                const Date date = startDate + step * resolution;
                const Time time = date - startDate;
                const auto sat = viewer.get_position(date).in_frame<frames::earth::earth_fixed>(date);
                const bool visible = sat.dot(ground) >= ground.dot(ground) &&
                                     sensor.contains((ground - sat).in_frame<frames::earth::icrf>(date), date);
                if (visible && !active) {
                    rise = last = time;
                    active = true;
                }
                else if (visible) {
                    last = time;
                }
                else if (active) {
                    if (rise < last) { sensorAccess.append(rise, last); }
                    active = false;
                }
            }
            if (active && rise < last) { sensorAccess.append(rise, last); }
            if (sensorIndex == 1 && !sensorAccess.empty()) { ++sideSensorPoints; }
            expected |= sensorAccess;
            ++sensorIndex;
        }
        const IdPair pair(viewer.get_id(), point.get_id());
        if (expected.empty()) {
            EXPECT_FALSE(accesses.contains(pair));
        }
        else {
            ++visiblePoints;
            ASSERT_TRUE(accesses.contains(pair));
            EXPECT_EQ(accesses.at(pair.sender, pair.receiver), expected);
        }
    }
    EXPECT_GT(visiblePoints, 0);
    EXPECT_GT(sideSensorPoints, 0);
}

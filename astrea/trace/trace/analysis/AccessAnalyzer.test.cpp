#include <gtest/gtest.h>

#include <astro/astro.hpp>
#include <trace/trace.hpp>

using namespace astrea;
using namespace astro;
using namespace trace;

using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::s;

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

TEST_F(AccessAnalyzerTest, CoarseGridAccessMatchesFineExhaustiveSampling)
{
    using namespace mp_units;
    using namespace mp_units::si;

    // The analyzer samples every minute and refines between samples; the reference samples every second
    const Time fineStep               = 1.0 * s;
    const int nFine                   = 1800;
    resolution                        = 60.0 * s;
    endDate                           = startDate + nFine * fineStep;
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
    for (int step : { 0, 600, 1200, 1800 }) {
        const Date date = startDate + step * fineStep;
        const auto pos = viewer.get_position(date).in_frame<frames::earth::earth_fixed>(date);
        const Angle lat = asin(pos.get_z() / pos.norm());
        const Angle lon = atan2(pos.get_y(), pos.get_x());
        points.emplace_back(lat, lon);
        if (step == 600 || step == 1200) {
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
            Time rise;
            for (int step = 0; step <= nFine; ++step) {
                const Date date    = startDate + step * fineStep;
                const Time time = date - startDate;
                const auto sat = viewer.get_position(date).in_frame<frames::earth::earth_fixed>(date);
                const bool visible = sat.dot(ground) >= ground.dot(ground) &&
                                     sensor.contains((ground - sat).in_frame<frames::earth::icrf>(date), date);
                if (visible && !active) {
                    rise   = time;
                    active = true;
                }
                else if (!visible && active) {
                    sensorAccess.append(rise, time - fineStep);
                    active = false;
                }
            }
            if (active) { sensorAccess.append(rise, nFine * fineStep); }
            if (sensorIndex == 1 && !sensorAccess.empty()) { ++sideSensorPoints; }
            expected |= sensorAccess;
            ++sensorIndex;
        }
        const IdPair pair(viewer.get_id(), point.get_id());
        if (expected.empty()) {
            EXPECT_FALSE(accesses.contains(pair));
            continue;
        }
        ++visiblePoints;
        ASSERT_TRUE(accesses.contains(pair)) << "Expected " << expected;
        const RiseSetArray& actual = accesses.at(pair.sender, pair.receiver);
        ASSERT_EQ(actual.size(), expected.size()) << "Expected " << expected << ", got " << actual;
        for (std::size_t ii = 0; ii < expected.size(); ++ii) {
            // Each reference edge is the visible sample nearest the true edge, so it is within one fine step of it. Both
            // sides also query the ephemeris, which snaps to stored states within 0.5 s, so allow for that as well.
            const Time allowed = fineStep + 0.5 * s;
            EXPECT_NEAR(actual[ii].numerical_value_in(s), expected[ii].numerical_value_in(s), allowed.numerical_value_in(s))
                << "Expected " << expected << ", got " << actual;
        }
    }
    EXPECT_GT(visiblePoints, 0);
    EXPECT_GT(sideSensorPoints, 0);
}

TEST_F(AccessAnalyzerTest, EarthBlocksGroundStationsOnTheFarSide)
{
    using namespace mp_units;
    using namespace mp_units::si;

    ViewerConstellation constellation = make_constellation();
    auto& viewer                      = constellation.get_shells()[0].get_planes()[0].get_all_spacecraft()[0];
    CircularFieldOfView fov(60.0 * deg); // The cone continues through the Earth to the antipode
    viewer.attach_payload(SensorParameters(&fov));

    const auto pos  = viewer.get_position(startDate).in_frame<frames::earth::earth_fixed>(startDate);
    const Angle lat = asin(pos.get_z() / pos.norm());
    const Angle lon = atan2(pos.get_y(), pos.get_x());
    GroundStation<planets::Earth> below(lat, lon);
    GroundStation<planets::Earth> antipode(-lat, lon + 180.0 * deg);
    GroundArchitecture<planets::Earth> grounds(std::vector<GroundStation<planets::Earth>>{ below, antipode });

    AccessAnalyzer analyzer(resolution, startDate, startDate + 5.0 * resolution);
    const AccessArray accesses = analyzer.find_accesses(constellation, grounds);

    EXPECT_TRUE(accesses.contains(IdPair(viewer.get_id(), below.get_id())));
    EXPECT_FALSE(accesses.contains(IdPair(viewer.get_id(), antipode.get_id())));
}

TEST_F(AccessAnalyzerTest, GroundStationsAndGridPointsShareTheHorizon)
{
    using namespace mp_units;
    using namespace mp_units::si;

    endDate                           = startDate + 90.0 * resolution;
    ViewerConstellation constellation = make_constellation();
    auto& viewer                      = constellation.get_shells()[0].get_planes()[0].get_all_spacecraft()[0];
    CircularFieldOfView fov(80.0 * deg); // Wider than the Earth's limb, so access is bounded by the horizon
    viewer.attach_payload(SensorParameters(&fov));

    const auto pos = viewer.get_position(startDate + 45.0 * resolution).in_frame<frames::earth::earth_fixed>(startDate);
    const Angle lat = asin(pos.get_z() / pos.norm()) + 10.0 * deg;
    const Angle lon = atan2(pos.get_y(), pos.get_x());
    GroundStation<planets::Earth> station(lat, lon);
    GroundArchitecture<planets::Earth> grounds(std::vector<GroundStation<planets::Earth>>{ station });
    Grid<planets::Earth> grid(std::vector<GroundPoint<planets::Earth>>{ GroundPoint<planets::Earth>(lat, lon) });

    AccessAnalyzer analyzer(resolution, startDate, endDate);
    const AccessArray stationAccesses = analyzer.find_accesses(constellation, grounds);
    const AccessArray gridAccesses    = analyzer.find_accesses(constellation, grid);

    const RiseSetArray& stationAccess = stationAccesses.at(viewer.get_id(), station.get_id());
    const RiseSetArray& gridAccess    = gridAccesses.at(viewer.get_id(), grid.begin()->get_id());
    ASSERT_GT(stationAccess.size(), 0);
    ASSERT_EQ(stationAccess.size(), gridAccess.size());
    for (std::size_t ii = 0; ii < stationAccess.size(); ++ii) {
        EXPECT_NEAR(stationAccess[ii].numerical_value_in(s), gridAccess[ii].numerical_value_in(s), 1.0e-3);
    }
}

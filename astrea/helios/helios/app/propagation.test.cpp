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

#include <string>
#include <vector>

#include <gtest/gtest.h>

#include <astro/astro.hpp>

#include <helios/app/propagation.hpp>
#include <helios/types.hpp>

using namespace astrea;
using namespace astro;
using namespace helios;

namespace {

/**
 * @brief Build a small spread of GP records, from low and circular to high and eccentric
 *
 * @return std::vector<GeneralPerturbations> The GP records, all at the same epoch
 */
std::vector<GeneralPerturbations> build_gp_objects()
{
    struct ElementRow {
        double semimajorAxis; // km
        double eccentricity;
        double inclination;          // deg
        double rightAscension;       // deg
        double argumentOfPericenter; // deg
        double meanAnomaly;          // deg
    };
    const std::vector<ElementRow> rows = {
        { 6778.0, 0.0005, 51.6, 0.0, 0.0, 0.0 },     { 7000.0, 0.001, 98.2, 45.0, 90.0, 30.0 },
        { 7200.0, 0.01, 28.5, 120.0, 10.0, 200.0 },  { 7500.0, 0.002, 65.0, 300.0, 270.0, 90.0 },
        { 8000.0, 0.05, 45.0, 200.0, 45.0, 135.0 },  { 12000.0, 0.2, 63.4, 60.0, 270.0, 0.0 },
        { 26560.0, 0.01, 55.0, 150.0, 30.0, 300.0 }, { 42164.0, 0.0002, 0.05, 0.0, 0.0, 180.0 },
        { 24500.0, 0.72, 63.4, 270.0, 270.0, 10.0 }, { 6900.0, 0.0, 90.0, 10.0, 0.0, 45.0 },
    };

    std::vector<GeneralPerturbations> objects;
    objects.reserve(rows.size());
    for (std::size_t index = 0; index < rows.size(); ++index) {
        GeneralPerturbations gp{};
        gp.NORAD_CAT_ID      = static_cast<unsigned>(index + 1);
        gp.OBJECT_NAME       = "TEST OBJECT " + std::to_string(index + 1);
        gp.EPOCH             = "2026-01-01T00:00:00";
        gp.SEMIMAJOR_AXIS    = rows[index].semimajorAxis;
        gp.ECCENTRICITY      = rows[index].eccentricity;
        gp.INCLINATION       = rows[index].inclination;
        gp.RA_OF_ASC_NODE    = rows[index].rightAscension;
        gp.ARG_OF_PERICENTER = rows[index].argumentOfPericenter;
        gp.MEAN_ANOMALY      = rows[index].meanAnomaly;
        objects.push_back(gp);
    }
    return objects;
}

} // namespace

class MultiObjectPropagationTest : public testing::Test {
  public:
    MultiObjectPropagationTest() :
        gpObjects(build_gp_objects())
    {
    }

    void SetUp() override {}

    void propagate(const std::string& request)
    {
        const auto settings = astrea::helios::PropagationSettings(nlohmann::json::parse(request));
        const auto result   = propagate_many_objects(gpObjects, settings);

        ASSERT_EQ(result.frames.size(), result.nFrames);
        ASSERT_EQ(result.nFrames, settings.propTime / settings.step + 1);
        for (const auto& frame : result.frames) {
            ASSERT_EQ(frame.size(), gpObjects.size());
        }
    }

    std::vector<GeneralPerturbations> gpObjects;
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST_F(MultiObjectPropagationTest, NoPerts)
{
    const auto request =
        R"({
            "drag": false,
            "eighty": false,
            "fourty": false,
            "nbody": false,
            "propMin": 90,
            "srp": false,
            "stepMin": 5,
            "ten": false
        })";
    propagate(request);
}

TEST_F(MultiObjectPropagationTest, NoPertsOneDay)
{
    const auto request =
        R"({
            "drag": false,
            "eighty": false,
            "fourty": false,
            "nbody": false,
            "propMin": 1440,
            "srp": false,
            "stepMin": 5,
            "ten": false
        })";
    propagate(request);
}

TEST_F(MultiObjectPropagationTest, NoPertsSmallStep)
{
    const auto request =
        R"({
            "drag": false,
            "eighty": false,
            "fourty": false,
            "nbody": false,
            "propMin": 90,
            "srp": false,
            "stepMin": 1,
            "ten": false
        })";
    propagate(request);
}

TEST_F(MultiObjectPropagationTest, NoPertsOneDaySmallStep)
{
    const auto request =
        R"({
            "drag": false,
            "eighty": false,
            "fourty": false,
            "nbody": false,
            "propMin": 1440,
            "srp": false,
            "stepMin": 1,
            "ten": false
        })";
    propagate(request);
}

TEST_F(MultiObjectPropagationTest, Drag)
{
    const auto request =
        R"({
            "drag": true,
            "eighty": false,
            "fourty": false,
            "nbody": false,
            "propMin": 90,
            "srp": false,
            "stepMin": 5,
            "ten": false
        })";
    propagate(request);
}

TEST_F(MultiObjectPropagationTest, SRP)
{
    const auto request =
        R"({
            "drag": false,
            "eighty": false,
            "fourty": false,
            "nbody": false,
            "propMin": 90,
            "srp": true,
            "stepMin": 5,
            "ten": false
        })";
    propagate(request);
}

TEST_F(MultiObjectPropagationTest, NBody)
{
    const auto request =
        R"({
            "drag": false,
            "eighty": false,
            "fourty": false,
            "nbody": true,
            "propMin": 90,
            "srp": false,
            "stepMin": 5,
            "ten": false
        })";
    propagate(request);
}

TEST_F(MultiObjectPropagationTest, TenByTen)
{
    const auto request =
        R"({
            "drag": false,
            "eighty": false,
            "fourty": false,
            "nbody": false,
            "propMin": 90,
            "srp": false,
            "stepMin": 5,
            "ten": true
        })";
    propagate(request);
}

TEST_F(MultiObjectPropagationTest, FourtyByFourty)
{
    const auto request =
        R"({
            "drag": false,
            "eighty": false,
            "fourty": true,
            "nbody": false,
            "propMin": 90,
            "srp": false,
            "stepMin": 5,
            "ten": false
        })";
    propagate(request);
}

TEST_F(MultiObjectPropagationTest, EightyByEighty)
{
    const auto request =
        R"({
            "drag": false,
            "eighty": true,
            "fourty": false,
            "nbody": false,
            "propMin": 90,
            "srp": false,
            "stepMin": 5,
            "ten": false
        })";
    propagate(request);
}

TEST_F(MultiObjectPropagationTest, AllPerts)
{
    const auto request =
        R"({
            "drag": true,
            "eighty": true,
            "fourty": false,
            "nbody": true,
            "propMin": 90,
            "srp": true,
            "stepMin": 5,
            "ten": false
        })";
    propagate(request);
}
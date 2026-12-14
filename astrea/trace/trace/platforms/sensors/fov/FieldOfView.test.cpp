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

#include <gtest/gtest.h>
#include <gtl/phmap.hpp>

#include <astro/astro.hpp>

#include <trace/trace.hpp>

using namespace astrea;
using namespace astro;
using namespace trace;

using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::rad;

class FieldOfViewTest : public testing::Test {
  public:
    FieldOfViewTest() = default;

    void SetUp() override
    {
        boresight     = RadiusVector<frames::earth::icrf>(1.0 * m, 0.0 * m, 0.0 * m);
        targetInside  = RadiusVector<frames::earth::icrf>(0.9 * m, 0.1 * m, 0.0 * m);
        targetOutside = RadiusVector<frames::earth::icrf>(0.0 * m, 1.0 * m, 0.0 * m);

        halfCone = std::numbers::pi / 4.0 * rad;

        circFov = CircularFieldOfView(halfCone);

        for (int ii = 0; ii < 16; ++ii) {
            Angle angle   = ii / 16.0 * 2.0 * std::numbers::pi * rad;
            points[angle] = halfCone;
        }
        polyFov = PolygonalFieldOfView(points);
    }

    RadiusVector<frames::earth::icrf> boresight;
    RadiusVector<frames::earth::icrf> targetInside;
    RadiusVector<frames::earth::icrf> targetOutside;

    Angle halfCone;
    CircularFieldOfView circFov;
    gtl::flat_hash_map<Angle, Angle> points;
    PolygonalFieldOfView polyFov;
};

int main(int argc, char** argv)
{
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}

TEST_F(FieldOfViewTest, CircularFieldOfViewConstructor)
{
    CircularFieldOfView fov(halfCone);
    ASSERT_NO_THROW(CircularFieldOfView());
}

TEST_F(FieldOfViewTest, PolygonalFieldOfViewConstructors)
{
    ASSERT_NO_THROW(PolygonalFieldOfView(halfCone, 8));
    ASSERT_ANY_THROW(PolygonalFieldOfView(halfCone, halfCone, 8)); // Not implemented
    ASSERT_NO_THROW(PolygonalFieldOfView(points));
}

TEST_F(FieldOfViewTest, CircularFieldOfViewContains)
{
    ASSERT_TRUE(circFov.contains(boresight, targetInside));
    ASSERT_FALSE(circFov.contains(boresight, targetOutside));
}

TEST_F(FieldOfViewTest, PolygonalFieldOfViewContains)
{
    ASSERT_TRUE(polyFov.contains(boresight, targetInside));
    ASSERT_FALSE(polyFov.contains(boresight, targetOutside));
}

TEST_F(FieldOfViewTest, RectangularFieldOfViewContains)
{
    using mp_units::si::unit_symbols::deg;

    // Boresight along +x, along-track along +y, so cross-track is +z
    const RadiusVector<frames::earth::icrf> alongTrack(0.0 * m, 1.0 * m, 0.0 * m);
    const RectangularFieldOfView rectFov(10.0 * deg, 7.5 * deg);

    const auto target = [](const double alongDeg, const double crossDeg) {
        return RadiusVector<frames::earth::icrf>(
            1.0 * m,
            std::tan(alongDeg * std::numbers::pi / 180.0) * m,
            std::tan(crossDeg * std::numbers::pi / 180.0) * m
        );
    };

    ASSERT_TRUE(rectFov.contains(boresight, target(0.0, 0.0), alongTrack));
    ASSERT_TRUE(rectFov.contains(boresight, target(7.0, -9.5), alongTrack));
    ASSERT_FALSE(rectFov.contains(boresight, target(8.0, 0.0), alongTrack));  // Outside along-track limit
    ASSERT_FALSE(rectFov.contains(boresight, target(0.0, 10.5), alongTrack)); // Outside cross-track limit
    ASSERT_FALSE(rectFov.contains(boresight, RadiusVector<frames::earth::icrf>(-1.0 * m, 0.0 * m, 0.0 * m), alongTrack));
    ASSERT_ANY_THROW(rectFov.contains(boresight, targetInside)); // Orientation is required
    ASSERT_ANY_THROW(RectangularFieldOfView(0.0 * deg, 5.0 * deg));
}

TEST_F(FieldOfViewTest, SymmetricFieldsOfViewIgnoreTheAlongTrackAxis)
{
    // The default three-argument overload must defer to the shape's own containment check
    const RadiusVector<frames::earth::icrf> alongTrack(0.0 * m, 0.0 * m, 1.0 * m);
    const FieldOfView& circular  = circFov;
    const FieldOfView& polygonal = polyFov;
    EXPECT_TRUE(circular.contains(boresight, targetInside, alongTrack));
    EXPECT_FALSE(circular.contains(boresight, targetOutside, alongTrack));
    EXPECT_TRUE(polygonal.contains(boresight, targetInside, alongTrack));
    EXPECT_FALSE(polygonal.contains(boresight, targetOutside, alongTrack));
}

TEST_F(FieldOfViewTest, AlongTrackAxisParallelToTheBoresightDefinesNoOrientation)
{
    // e.g. a forward-looking sensor, whose boresight is the parent's along-track direction
    const RadiusVector<frames::earth::icrf> justOutside(1.0 * m, 1.01 * m, 0.0 * m);
    EXPECT_EQ(circFov.margin(boresight, justOutside, boresight), circFov.margin(boresight, justOutside));
    EXPECT_FALSE(circFov.contains(boresight, justOutside, boresight));
    EXPECT_TRUE(circFov.contains(boresight, targetInside, -2.0 * boresight));

    const RectangularFieldOfView rectFov(10.0 * mp_units::si::unit_symbols::deg, 5.0 * mp_units::si::unit_symbols::deg);
    EXPECT_THROW(rectFov.contains(boresight, targetInside, boresight), std::logic_error);
}

class RectangularFieldOfViewTest : public FieldOfViewTest {
  public:
    // Target direction from a boresight along +x, displaced by the given angles toward +y and +z
    static RadiusVector<frames::earth::icrf> target(const double yDeg, const double zDeg)
    {
        return { 1.0 * m, std::tan(yDeg * std::numbers::pi / 180.0) * m, std::tan(zDeg * std::numbers::pi / 180.0) * m };
    }

    RectangularFieldOfView rectFov{ 10.0 * mp_units::si::unit_symbols::deg, 5.0 * mp_units::si::unit_symbols::deg };
};

TEST_F(RectangularFieldOfViewTest, AlongTrackAxisOrientsTheRectangle)
{
    const RadiusVector<frames::earth::icrf> alongY(0.0 * m, 1.0 * m, 0.0 * m);
    const RadiusVector<frames::earth::icrf> alongZ(0.0 * m, 0.0 * m, 1.0 * m);

    // 8 deg off boresight is inside the 10 deg cross-track half-angle, but outside the 5 deg along-track one
    EXPECT_FALSE(rectFov.contains(boresight, target(8.0, 0.0), alongY));
    EXPECT_TRUE(rectFov.contains(boresight, target(0.0, 8.0), alongY));
    EXPECT_TRUE(rectFov.contains(boresight, target(8.0, 0.0), alongZ));
    EXPECT_FALSE(rectFov.contains(boresight, target(0.0, 8.0), alongZ));
}

TEST_F(RectangularFieldOfViewTest, OnlyThePerpendicularPartOfTheAlongTrackAxisMatters)
{
    const RadiusVector<frames::earth::icrf> alongY(0.0 * m, 1.0 * m, 0.0 * m);
    const RadiusVector<frames::earth::icrf> tiltedScaledAlongY(5.0 * m, 3.0 * m, 0.0 * m);
    for (const double y : { -9.0, -4.9, -2.0, 0.0, 3.0, 4.9, 5.1, 9.0 }) {
        for (const double z : { -11.0, -9.9, -5.0, 0.0, 6.0, 9.9, 10.1 }) {
            EXPECT_EQ(rectFov.contains(boresight, target(y, z), alongY), rectFov.contains(boresight, target(y, z), tiltedScaledAlongY))
                << "y=" << y << " z=" << z;
        }
    }
}

TEST_F(RectangularFieldOfViewTest, MaxHalfAngleReachesTheCorners)
{
    using mp_units::si::unit_symbols::deg;

    const double tanCross = std::tan(10.0 * std::numbers::pi / 180.0);
    const double tanAlong = std::tan(5.0 * std::numbers::pi / 180.0);
    const double expected = std::atan(std::sqrt(tanCross * tanCross + tanAlong * tanAlong));
    EXPECT_NEAR(rectFov.max_half_angle().numerical_value_in(rad), expected, 1.0e-12);

    // A corner direction is inside just short of the max half-angle, and every in-FOV target is within it
    const RadiusVector<frames::earth::icrf> alongY(0.0 * m, 1.0 * m, 0.0 * m);
    const RadiusVector<frames::earth::icrf> corner(1.0 * m, 0.999 * tanAlong * m, 0.999 * tanCross * m);
    EXPECT_TRUE(rectFov.contains(boresight, corner, alongY));
    EXPECT_FALSE(rectFov.contains(boresight, RadiusVector<frames::earth::icrf>(1.0 * m, 1.001 * tanAlong * m, 1.001 * tanCross * m), alongY));
    EXPECT_GT(rectFov.max_half_angle(), 10.0 * deg);
}

TEST_F(RectangularFieldOfViewTest, ConstructorRejectsHalfAnglesOutsideZeroToNinetyDegrees)
{
    using mp_units::si::unit_symbols::deg;

    EXPECT_NO_THROW(RectangularFieldOfView(89.0 * deg, 0.1 * deg));
    EXPECT_THROW(RectangularFieldOfView(5.0 * deg, 0.0 * deg), std::invalid_argument);
    EXPECT_THROW(RectangularFieldOfView(-5.0 * deg, 5.0 * deg), std::invalid_argument);
    EXPECT_THROW(RectangularFieldOfView(90.0 * deg, 5.0 * deg), std::invalid_argument);
    EXPECT_THROW(RectangularFieldOfView(5.0 * deg, 95.0 * deg), std::invalid_argument);
}

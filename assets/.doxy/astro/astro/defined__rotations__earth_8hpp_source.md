

# File defined\_rotations\_earth.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**frames**](dir_45ba6462728f0c3fdeb841915d341ea3.md) **>** [**definitions**](dir_0fbce91be2e6463cb25c5b2d70c0c29c.md) **>** [**defined\_rotations\_earth.hpp**](defined__rotations__earth_8hpp.md)

[Go to the documentation of this file](defined__rotations__earth_8hpp.md)


```C++

#pragma once

#include <array>
#include <cmath>
#include <limits>

#include <mp-units/systems/si/math.h>

#include <math/trig.hpp>
#include <units/units.hpp>

#include <astro/frames/definitions/body_centered_inertial_frames.hpp>
#include <astro/frames/definitions/body_fixed_frames.hpp>
#include <astro/frames/definitions/defined_rotations.hpp>
#include <astro/systems/celestial_bodies_impl.hpp>
#include <astro/systems/eop_interpolation.hpp>
#include <astro/systems/system_utilities.hpp>
#include <astro/time/Date.hpp>

namespace astrea {
namespace astro {

namespace {

struct NutationCoefficients {
    std::array<int8_t, 5> k;
    Time period;
    mp_units::quantity<mp_units::si::arcsecond> a0;
    mp_units::quantity<mp_units::si::arcsecond> a1;
    mp_units::quantity<mp_units::si::arcsecond> b0;
    mp_units::quantity<mp_units::si::arcsecond> b1;
};

static constexpr std::size_t NUTATION_COEFFICIENTS_SIZE = 106;

inline constexpr NutationCoefficients get_nutation_coefficient(std::size_t idx)
{

    using namespace mp_units;
    using mp_units::non_si::day;
    using mp_units::si::unit_symbols::arcsec;

    static constexpr std::array<NutationCoefficients, NUTATION_COEFFICIENTS_SIZE> NUTATION_COEFFICIENTS = {
        NutationCoefficients({ { 0, 0, 0, 0, 1 } }, -6798.4 * day, -171996.0e-4 * arcsec, -174.2e-4 * arcsec, 92025.0e-4 * arcsec, 8.9e-4 * arcsec),
        NutationCoefficients({ { 0, 0, 0, 0, 2 } }, -3399.2 * day, 2062.0e-4 * arcsec, 0.2e-4 * arcsec, -895.0e-4 * arcsec, 0.5e-4 * arcsec),
        NutationCoefficients({ { -2, 0, 2, 0, 1 } }, 1305.5 * day, 46.0e-4 * arcsec, 0.0e-4 * arcsec, -24.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 2, 0, -2, 0, 0 } }, -1095.2 * day, 11.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { -2, 0, 2, 0, 2 } }, 1615.7 * day, -3.0e-4 * arcsec, 0.0e-4 * arcsec, 1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, -1, 0, -1, 0 } }, -3232.9 * day, -3.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, -2, 2, -2, 1 } }, 6786.3 * day, -2.0e-4 * arcsec, 0.0e-4 * arcsec, 1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 2, 0, -2, 0, 1 } }, -943.2 * day, 1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 0, 2, -2, 2 } }, 182.6 * day, -13187.0e-4 * arcsec, -1.6e-4 * arcsec, 5736.0e-4 * arcsec, -3.1e-4 * arcsec),
        NutationCoefficients({ { 0, 1, 0, 0, 0 } }, 365.3 * day, 1426.0e-4 * arcsec, -3.4e-4 * arcsec, 54.0e-4 * arcsec, -0.1e-4 * arcsec),
        NutationCoefficients({ { 0, 1, 2, -2, 2 } }, 121.7 * day, -517.0e-4 * arcsec, 1.2e-4 * arcsec, 224.0e-4 * arcsec, -0.6e-4 * arcsec),
        NutationCoefficients({ { 0, -1, 2, -2, 2 } }, 365.2 * day, 217.0e-4 * arcsec, -0.5e-4 * arcsec, -95.0e-4 * arcsec, 0.3e-4 * arcsec),
        NutationCoefficients({ { 0, 0, 2, -2, 1 } }, 177.8 * day, 129.0e-4 * arcsec, 0.1e-4 * arcsec, -70.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 2, 0, 0, -2, 0 } }, 205.9 * day, 48.0e-4 * arcsec, 0.0e-4 * arcsec, 1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 0, 2, -2, 0 } }, 173.3 * day, -22.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 2, 0, 0, 0 } }, 182.6 * day, 17.0e-4 * arcsec, -0.1e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 1, 0, 0, 1 } }, 386.0 * day, -15.0e-4 * arcsec, 0.0e-4 * arcsec, 9.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 2, 2, -2, 2 } }, 91.3 * day, -16.0e-4 * arcsec, 0.1e-4 * arcsec, 7.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, -1, 0, 0, 1 } }, -346.6 * day, -12.0e-4 * arcsec, 0.0e-4 * arcsec, 6.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { -2, 0, 0, 2, 1 } }, -199.8 * day, -6.0e-4 * arcsec, 0.0e-4 * arcsec, 3.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, -1, 2, -2, 1 } }, 346.6 * day, -5.0e-4 * arcsec, 0.0e-4 * arcsec, 3.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 2, 0, 0, -2, 1 } }, 212.3 * day, 4.0e-4 * arcsec, 0.0e-4 * arcsec, -2.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 1, 2, -2, 1 } }, 119.6 * day, 4.0e-4 * arcsec, 0.0e-4 * arcsec, -2.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 0, 0, -1, 0 } }, 411.8 * day, -4.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 2, 1, 0, -2, 0 } }, 131.7 * day, 1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 0, -2, 2, 1 } }, -169.0 * day, 1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 1, -2, 2, 0 } }, -329.8 * day, -1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 1, 0, 0, 2 } }, 409.2 * day, 1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { -1, 0, 0, 1, 1 } }, -388.3 * day, 1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 1, 2, -2, 0 } }, 117.5 * day, -1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 0, 2, 0, 2 } }, 13.7 * day, -2274.0e-4 * arcsec, -0.2e-4 * arcsec, 977.0e-4 * arcsec, -0.5e-4 * arcsec),
        NutationCoefficients({ { 1, 0, 0, 0, 0 } }, 27.6 * day, 712.0e-4 * arcsec, 0.1e-4 * arcsec, -7.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 0, 2, 0, 1 } }, 13.6 * day, -386.0e-4 * arcsec, -0.4e-4 * arcsec, 200.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 0, 2, 0, 2 } }, 9.1 * day, -301.0e-4 * arcsec, 0.0e-4 * arcsec, 129.0e-4 * arcsec, -0.1e-4 * arcsec),
        NutationCoefficients({ { 1, 0, 0, -2, 0 } }, -31.8 * day, -158.0e-4 * arcsec, 0.0e-4 * arcsec, -1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { -1, 0, 2, 0, 2 } }, 27.1 * day, 123.0e-4 * arcsec, 0.0e-4 * arcsec, -53.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 0, 0, 2, 0 } }, 14.8 * day, 63.0e-4 * arcsec, 0.0e-4 * arcsec, -2.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 0, 0, 0, 1 } }, 27.7 * day, 63.0e-4 * arcsec, 0.1e-4 * arcsec, -33.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { -1, 0, 0, 0, 1 } }, -27.4 * day, -58.0e-4 * arcsec, -0.1e-4 * arcsec, 32.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { -1, 0, 2, 2, 2 } }, 9.6 * day, -59.0e-4 * arcsec, 0.0e-4 * arcsec, 26.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 0, 2, 0, 1 } }, 9.1 * day, -51.0e-4 * arcsec, 0.0e-4 * arcsec, 27.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 0, 2, 2, 2 } }, 7.1 * day, -38.0e-4 * arcsec, 0.0e-4 * arcsec, 16.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 2, 0, 0, 0, 0 } }, 13.8 * day, 29.0e-4 * arcsec, 0.0e-4 * arcsec, -1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 0, 2, -2, 2 } }, 23.9 * day, 29.0e-4 * arcsec, 0.0e-4 * arcsec, -12.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 2, 0, 2, 0, 2 } }, 6.9 * day, -31.0e-4 * arcsec, 0.0e-4 * arcsec, 13.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 0, 2, 0, 0 } }, 13.6 * day, 26.0e-4 * arcsec, 0.0e-4 * arcsec, -1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { -1, 0, 2, 0, 1 } }, 27.0 * day, 21.0e-4 * arcsec, 0.0e-4 * arcsec, -10.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { -1, 0, 0, 2, 1 } }, 32.0 * day, 16.0e-4 * arcsec, 0.0e-4 * arcsec, -8.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 0, 0, -2, 1 } }, -31.7 * day, -13.0e-4 * arcsec, 0.0e-4 * arcsec, 7.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { -1, 0, 2, 2, 1 } }, 9.5 * day, -10.0e-4 * arcsec, 0.0e-4 * arcsec, 5.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 1, 0, -2, 0 } }, -34.8 * day, -7.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 1, 2, 0, 2 } }, 13.2 * day, 7.0e-4 * arcsec, 0.0e-4 * arcsec, -3.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, -1, 2, 0, 2 } }, 14.2 * day, -7.0e-4 * arcsec, 0.0e-4 * arcsec, 3.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 0, 2, 2, 2 } }, 5.6 * day, -8.0e-4 * arcsec, 0.0e-4 * arcsec, 3.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 0, 0, 2, 0 } }, 9.6 * day, 6.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 2, 0, 2, -2, 2 } }, 12.8 * day, 6.0e-4 * arcsec, 0.0e-4 * arcsec, -3.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 0, 0, 2, 1 } }, 14.8 * day, -6.0e-4 * arcsec, 0.0e-4 * arcsec, 3.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 0, 2, 2, 1 } }, 7.1 * day, -7.0e-4 * arcsec, 0.0e-4 * arcsec, 3.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 0, 2, -2, 1 } }, 23.9 * day, 6.0e-4 * arcsec, 0.0e-4 * arcsec, -3.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 0, 0, -2, 1 } }, -14.7 * day, -5.0e-4 * arcsec, 0.0e-4 * arcsec, 3.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, -1, 0, 0, 0 } }, 29.8 * day, 5.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 2, 0, 2, 0, 1 } }, 6.9 * day, -5.0e-4 * arcsec, 0.0e-4 * arcsec, 3.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 1, 0, -2, 0 } }, -15.4 * day, -4.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 0, -2, 0, 0 } }, -26.9 * day, 4.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 0, 0, 1, 0 } }, 29.5 * day, -4.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 1, 0, 0, 0 } }, 25.6 * day, -3.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 0, 2, 0, 0 } }, 9.1 * day, 3.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, -1, 2, 0, 2 } }, 9.4 * day, -3.0e-4 * arcsec, 0.0e-4 * arcsec, 1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { -1, -1, 2, 2, 2 } }, 9.8 * day, -3.0e-4 * arcsec, 0.0e-4 * arcsec, 1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { -2, 0, 0, 0, 1 } }, -13.7 * day, -2.0e-4 * arcsec, 0.0e-4 * arcsec, 1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 3, 0, 2, 0, 2 } }, 5.5 * day, -3.0e-4 * arcsec, 0.0e-4 * arcsec, 1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, -1, 2, 2, 2 } }, 7.2 * day, -3.0e-4 * arcsec, 0.0e-4 * arcsec, 1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 1, 2, 0, 2 } }, 8.9 * day, 2.0e-4 * arcsec, 0.0e-4 * arcsec, -1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { -1, 0, 2, -2, 1 } }, -32.6 * day, -2.0e-4 * arcsec, 0.0e-4 * arcsec, 1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 2, 0, 0, 0, 1 } }, 13.8 * day, 2.0e-4 * arcsec, 0.0e-4 * arcsec, -1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 0, 0, 0, 2 } }, 27.8 * day, -2.0e-4 * arcsec, 0.0e-4 * arcsec, 1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 3, 0, 0, 0, 0 } }, 9.2 * day, 2.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 0, 2, 1, 2 } }, 9.3 * day, 2.0e-4 * arcsec, 0.0e-4 * arcsec, -1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { -1, 0, 0, 0, 2 } }, -27.3 * day, 1.0e-4 * arcsec, 0.0e-4 * arcsec, -1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 0, 0, -4, 0 } }, -10.1 * day, -1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { -2, 0, 2, 2, 2 } }, 14.6 * day, 1.0e-4 * arcsec, 0.0e-4 * arcsec, -1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { -1, 0, 2, 4, 2 } }, 5.8 * day, -2.0e-4 * arcsec, 0.0e-4 * arcsec, 1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 2, 0, 0, -4, 0 } }, -15.9 * day, -1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 1, 2, -2, 2 } }, 22.5 * day, 1.0e-4 * arcsec, 0.0e-4 * arcsec, -1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 0, 2, 2, 1 } }, 5.6 * day, -1.0e-4 * arcsec, 0.0e-4 * arcsec, 1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { -2, 0, 2, 4, 2 } }, 7.3 * day, -1.0e-4 * arcsec, 0.0e-4 * arcsec, 1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { -1, 0, 4, 0, 2 } }, 9.1 * day, 1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, -1, 0, -2, 0 } }, -29.3 * day, 1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 2, 0, 2, -2, 1 } }, 12.8 * day, 1.0e-4 * arcsec, 0.0e-4 * arcsec, -1.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 2, 0, 2, 2, 2 } }, 4.7 * day, -1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 0, 0, 2, 1 } }, 9.6 * day, -1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 0, 4, -2, 2 } }, 12.7 * day, 1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 3, 0, 2, -2, 2 } }, 8.7 * day, 1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 0, 2, -2, 0 } }, 23.8 * day, -1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 1, 2, 0, 1 } }, 13.1 * day, 1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { -1, -1, 0, 2, 1 } }, 35.0 * day, 1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 0, -2, 0, 1 } }, -13.6 * day, -1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 0, 2, -1, 2 } }, 25.4 * day, -1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 1, 0, 2, 0 } }, 14.2 * day, -1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 0, -2, -2, 0 } }, -9.5 * day, -1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, -1, 2, 0, 1 } }, 14.2 * day, -1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 1, 0, -2, 1 } }, -34.7 * day, -1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 1, 0, -2, 2, 0 } }, 32.8 * day, -1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 2, 0, 0, 2, 0 } }, 7.1 * day, 1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 0, 2, 4, 2 } }, 4.8 * day, -1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec),
        NutationCoefficients({ { 0, 1, 0, 1, 0 } }, 27.3 * day, 1.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec, 0.0e-4 * arcsec)
    };

    return NUTATION_COEFFICIENTS[idx];
}

inline constexpr std::array<mp_units::quantity<mp_units::si::unit_symbols::arcsec>, 3> get_precession_angles(const Unitless& T) noexcept
{
    using namespace mp_units;
    using astrea::units::unit_symbols::rev;
    using mp_units::si::unit_symbols::arcmin;
    using mp_units::si::unit_symbols::arcsec;
    using mp_units::si::unit_symbols::deg;

    const auto T2 = pow<2>(T);
    const auto T3 = pow<3>(T);

    const quantity<arcsec> z     = 2306.2181 * arcsec * T + 1.09468 * arcsec * T2 + 0.018203 * arcsec * T3;
    const quantity<arcsec> theta = 2004.3109 * arcsec * T - 0.42665 * arcsec * T2 - 0.041833 * arcsec * T3;
    const quantity<arcsec> zeta  = 2306.2181 * arcsec * T + 0.30188 * arcsec * T2 + 0.017998 * arcsec * T3;

    return { z, theta, zeta };
}

inline constexpr std::array<mp_units::quantity<mp_units::si::unit_symbols::arcsec>, 5> get_anomaly_terms(const Unitless& T) noexcept
{
    using namespace mp_units;
    using astrea::units::unit_symbols::rev;
    using mp_units::si::unit_symbols::arcmin;
    using mp_units::si::unit_symbols::arcsec;
    using mp_units::si::unit_symbols::deg;

    const auto T2 = pow<2>(T);
    const auto T3 = pow<3>(T);

    // Lunar mean anomaly
    const quantity<arcsec> l =
        485866.733 * arcsec + (1325 * rev + 715922.633 * arcsec) * T + 31.310 * arcsec * T2 + 0.064 * arcsec * T3;

    // Solar mean anomaly
    const quantity<arcsec> lp =
        1287099.804 * arcsec + (99 * rev + 1292581.224 * arcsec) * T - 0.577 * arcsec * T2 - 0.012 * arcsec * T3;

    // Lunar mean argument of latitude
    const quantity<arcsec> F =
        335778.877 * arcsec + (1342 * rev + 295263.137 * arcsec) * T - 13.257 * arcsec * T2 + 0.011 * arcsec * T3;

    // Mean elongation of the Moon from the Sun
    const quantity<arcsec> D =
        1072261.307 * arcsec + (1236 * rev + 1105601.328 * arcsec) * T - 6.891 * arcsec * T2 + 0.019 * arcsec * T3;

    // Mean longitude of the ascending node of the Moon
    const quantity<arcsec> Om =
        450160.280 * arcsec - (5 * rev + 482890.539 * arcsec) * T + 7.455 * arcsec * T2 + 0.008 * arcsec * T3;

    return { l, lp, F, D, Om };
}

inline constexpr std::array<mp_units::quantity<mp_units::si::unit_symbols::arcsec>, 3> get_nutation_angles(const Unitless& T)
{
    using namespace mp_units;
    using math::cos;
    using math::sin;
    using mp_units::si::unit_symbols::arcmin;
    using mp_units::si::unit_symbols::arcsec;
    using mp_units::si::unit_symbols::deg;

    const auto T2 = pow<2>(T);
    const auto T3 = pow<3>(T);

    const quantity<arcsec> eps =
        (23 * deg + 26 * arcmin + 21.448 * arcsec) - 46.8150 * arcsec * T - 0.00059 * arcsec * T2 + 0.001813 * arcsec * T3;

    quantity<arcsec> dpsi = 0.0 * arcsec;
    quantity<arcsec> deps = 0.0 * arcsec;

    const auto anom = get_anomaly_terms(T);
    for (std::size_t ii = 0; ii < NUTATION_COEFFICIENTS_SIZE; ++ii) {
        const auto& coeff = get_nutation_coefficient(ii);
        const auto& k     = coeff.k;

        const auto arg = k[0] * anom[0] + k[1] * anom[1] + k[2] * anom[2] + k[3] * anom[3] + k[4] * anom[4];

        dpsi += (coeff.a0 + coeff.a1 * T) * sin(arg);
        deps += (coeff.b0 + coeff.b1 * T) * cos(arg);
    }

    return { eps, dpsi, deps };
}

inline std::array<mp_units::quantity<mp_units::si::unit_symbols::arcsec>, 2> get_polar_motion(const Date& date) noexcept
{
    using EopRow              = eop::EarthOrientationParameters::EopRow;
    const auto eopInterpolant = eop::get_eop_interpolant(date);
    return { eopInterpolant.interpolate(&EopRow::PMx), eopInterpolant.interpolate(&EopRow::PMy) };
}

inline std::array<mp_units::quantity<mp_units::si::unit_symbols::arcsec>, 3> get_nutation_angles_interpolated(const Unitless& T)
{
    using namespace mp_units;
    using Angles = std::array<quantity<si::unit_symbols::arcsec>, 3>;

    static constexpr double NODE_SPACING = 1.0 / (36525.0 * 24.0); // one hour, in Julian centuries

    struct Bracket {
        double index = std::numeric_limits<double>::quiet_NaN(); // NaN never matches, so the first call fills the cache
        Angles lower{};
        Angles upper{};
    };
    thread_local Bracket cache;

    const double t     = T.numerical_value_in(one);
    const double index = std::floor(t / NODE_SPACING);
    if (index != cache.index) {
        // Nodes are always evaluated at index * NODE_SPACING, so a node reused after stepping is bit-identical to a fresh one
        const auto node_angles = [](const double nodeIndex) {
            return get_nutation_angles(nodeIndex * NODE_SPACING * one);
        };
        if (index == cache.index + 1.0) { cache.lower = cache.upper; }
        else if (index == cache.index - 1.0) {
            cache.upper = cache.lower;
            cache.lower = node_angles(index);
        }
        else {
            cache.lower = node_angles(index);
        }
        if (index != cache.index - 1.0) { cache.upper = node_angles(index + 1.0); }
        cache.index = index;
    }

    const double fraction = t / NODE_SPACING - index;
    Angles angles;
    for (std::size_t ii = 0; ii < angles.size(); ++ii) {
        angles[ii] = cache.lower[ii] + fraction * (cache.upper[ii] - cache.lower[ii]);
    }
    return angles;
}

inline constexpr std::array<mp_units::quantity<mp_units::si::unit_symbols::arcsec>, 3> get_rotation_nutation_angles(const Unitless& T)
{
#ifdef ASTREA_INTERPOLATE_NUTATION
    if consteval { return get_nutation_angles(T); }
    else {
        return get_nutation_angles_interpolated(T);
    }
#else
    return get_nutation_angles(T);
#endif
}

} // namespace

namespace detail {

// The nutation series dominates the cost of every Earth DCM, and several of the rotations below need it, so callers
// evaluate it once and hand the angles to these helpers.

template <IsFrame auto in_frame, IsFrame auto out_frame>
inline constexpr DirectionCosineMatrix<in_frame, out_frame> icrf_to_cep(const Unitless& T, const auto& nutation)
{
    // Precession matrix (icrf -> mean of date, applied first)
    const auto [z, theta, zeta] = get_precession_angles(T);
    const auto P                = DCM<in_frame, out_frame>::ZYZ(z, -theta, zeta);

    // Nutation matrix (mean of date -> true of date, applied second)
    const auto [eps, dpsi, deps] = nutation;
    const auto N                 = DCM<out_frame, out_frame>::XZX(eps + deps, dpsi, -eps);

    return DCM<in_frame, out_frame>{ N * P };
}

inline constexpr DirectionCosineMatrix<frames::earth::cep, frames::earth::itrf> cep_to_itrf(const Date& date, const auto& nutation)
{
    using math::cos;

    // Diurnal rotation, using apparent sidereal time (GMST plus the equation of the equinoxes) since cep is true of
    // date. Date::gmst() evaluates sidereal time at UT1.
    const auto [eps, dpsi, deps] = nutation;
    const Angle gst              = date.gmst() + dpsi * cos(eps);
    const auto Rs                = DCM<frames::earth::cep, frames::earth::itrf>::Z(-gst);

    // Polar motion
    const auto [xp, yp] = get_polar_motion(date);
    const auto RX       = DCM<frames::earth::itrf, frames::earth::itrf>::Y(xp);
    const auto RY       = DCM<frames::earth::itrf, frames::earth::itrf>::X(yp);
    const auto Rm       = RX * RY;

    return Rm * Rs;
}

} // namespace detail

template <IsFrame auto in_frame, IsFrame auto out_frame>
    requires(equivalent(in_frame, frames::earth::icrf) && equivalent(out_frame, frames::earth::cep))
inline constexpr DirectionCosineMatrix<in_frame, out_frame> get_dcm(const Date& date)
{
    using astrea::units::unit_symbols::jc;

    // These equations really should give the constants in terms of angular rates, accels, etc., but
    // it's easier to write them as unit-unaware polynomials and since everyone does that, we're just mimicking it here
    const Unitless T = (date - J2000) / jc;
    return detail::icrf_to_cep<in_frame, out_frame>(T, get_rotation_nutation_angles(T));
}

template <IsFrame auto in_frame, IsFrame auto out_frame>
    requires(equivalent(in_frame, frames::earth::icrf) && equivalent(out_frame, frames::earth::teme))
inline constexpr DirectionCosineMatrix<in_frame, out_frame> get_dcm(const Date& date)
{
    using astrea::units::unit_symbols::jc;
    using math::cos;

    const Unitless T                = (date - J2000) / jc;
    const auto nutation             = get_rotation_nutation_angles(T);
    const auto [eps, dpsi, deps]    = nutation;
    const Angle equationOfEquinoxes = dpsi * cos(eps);

    const auto dcmIcrfToCep = detail::icrf_to_cep<in_frame, frames::earth::cep>(T, nutation);
    const auto dcmCepToTeme = DCM<frames::earth::cep, out_frame>::Z(-equationOfEquinoxes);
    return DCM<in_frame, out_frame>{ dcmCepToTeme * dcmIcrfToCep };
}

template <>
inline constexpr DirectionCosineMatrix<frames::earth::cep, frames::earth::itrf>
    get_dcm<frames::earth::cep, frames::earth::itrf>(const Date& date)
{
    using astrea::units::unit_symbols::jc;

    const Unitless T = (date - J2000) / jc;
    return detail::cep_to_itrf(date, get_rotation_nutation_angles(T));
}

template <IsFrame auto in_frame, IsFrame auto out_frame>
    requires(
        equivalent(in_frame.origin, out_frame.origin) && equivalent(in_frame.origin, planets::Earth) &&
        equivalent(in_frame.axis, axes::icrf) && IsBodyFixedFrame<decltype(out_frame)>
    )
inline constexpr DirectionCosineMatrix<in_frame, out_frame> get_dcm(const Date& date)
{
    using astrea::units::unit_symbols::jc;

    // Evaluate the nutation series once for both halves of the transform
    const Unitless T    = (date - J2000) / jc;
    const auto nutation = get_rotation_nutation_angles(T);
    const auto dcmIcrfToCep = detail::icrf_to_cep<frames::earth::icrf, frames::earth::cep>(T, nutation); // precession and nutation
    const auto dcmCepToItrf = detail::cep_to_itrf(date, nutation); // Earth rotation and polar motion
    return DCM<in_frame, out_frame>{ dcmCepToItrf * dcmIcrfToCep };
}

} // namespace astro
} // namespace astrea
```



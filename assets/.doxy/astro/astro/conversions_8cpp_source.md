

# File conversions.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**utilities**](dir_68b93ce2887c47fc193a24ece16ebbe5.md) **>** [**conversions.cpp**](conversions_8cpp.md)

[Go to the documentation of this file](conversions_8cpp.md)


```C++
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

#include <astro/utilities/conversions.hpp>

#include <algorithm>
#include <stdexcept>

#include <mp-units/systems/si.h>
#include <mp-units/systems/si/math.h>

#include <math/trig.hpp>
#include <units/units.hpp>

using namespace mp_units;
using namespace mp_units::si;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::rad;

namespace astrea {
namespace astro {

namespace {

constexpr unsigned MAX_ITERATIONS = 100;
constexpr Unitless TOLERANCE      = 1.0e-14 * one; // Of the final Newton/Halley step, relative to max(1 rad, |anomaly|)

enum class ConicType { ELLIPTIC, HYPERBOLIC };

ConicType classify(const Unitless& ecc)
{
    if (!(ecc >= 0.0 * one)) { throw std::domain_error("Anomaly conversions require a non-negative eccentricity."); }
    if (ecc == 1.0 * one) { throw std::domain_error("Anomaly conversions are not defined for parabolic orbits (e = 1)."); }
    return (ecc < 1.0 * one) ? ConicType::ELLIPTIC : ConicType::HYPERBOLIC;
}

void require_elliptic(const Unitless& ecc)
{
    if (classify(ecc) != ConicType::ELLIPTIC) {
        throw std::domain_error("The eccentric anomaly is only defined for elliptic orbits (e < 1).");
    }
}

// Solves Kepler's equation, E - e sin(E) = M, for a mean anomaly in [-pi, pi).
Angle solve_kepler_elliptic(const Angle& meanAnomaly, const Unitless& ecc)
{
    // Danby's starting guess, then Halley's method, which converges cubically even for eccentricities close to one
    const Unitless direction = (sin(meanAnomaly) >= 0.0 * one) ? 1.0 * one : -1.0 * one;
    Angle eccentricAnomaly   = meanAnomaly + 0.85 * ecc * direction * rad;

    for (unsigned iter = 0; iter < MAX_ITERATIONS; ++iter) {
        const Unitless sinE    = sin(eccentricAnomaly);
        const Unitless cosE    = cos(eccentricAnomaly);
        const Angle f          = eccentricAnomaly - ecc * sinE * rad - meanAnomaly;
        const Unitless fPrime  = 1.0 * one - ecc * cosE;
        const Unitless fDouble = ecc * sinE;
        const Angle step       = f / (fPrime - (f / rad) * fDouble / (2.0 * fPrime));

        eccentricAnomaly -= step;
        if (abs(step) < TOLERANCE * std::max(1.0 * rad, abs(eccentricAnomaly))) { return eccentricAnomaly; }
    }
    throw std::runtime_error("Kepler's equation did not converge.");
}

/*
    The hyperbolic anomaly is a hyperbolic angle rather than a geometric one, but it is held as an Angle, in radians,
    so that it can be passed straight to sinh and cosh. The mean hyperbolic anomaly plays the role of the mean anomaly.
*/

// Mean hyperbolic anomaly, N = e sinh(H) - H, to the true anomaly.
Angle hyperbolic_mean_to_true(const Angle& meanAnomaly, const Unitless& ecc)
{
    // Newton's method from the large-anomaly asymptote, e sinh(H) ~ N, which puts the first step on the convex side of
    // the root so the iteration converges monotonically from there
    Angle hyperbolicAnomaly = math::asinh(meanAnomaly / (ecc * rad));
    for (unsigned iter = 0; iter < MAX_ITERATIONS; ++iter) {
        const Angle step = (ecc * math::sinh(hyperbolicAnomaly) * rad - hyperbolicAnomaly - meanAnomaly) /
                           (ecc * math::cosh(hyperbolicAnomaly) - 1.0 * one);
        hyperbolicAnomaly -= step;

        if (abs(step) < TOLERANCE * std::max(1.0 * rad, abs(hyperbolicAnomaly))) {
            // tan(nu / 2) = sqrt((e + 1) / (e - 1)) tanh(H / 2), with tanh(H / 2) = sinh(H) / (1 + cosh(H))
            return 2.0 * atan2(sqrt((ecc + 1.0 * one) / (ecc - 1.0 * one)) * math::sinh(hyperbolicAnomaly),
                               1.0 * one + math::cosh(hyperbolicAnomaly));
        }
    }
    throw std::runtime_error("The hyperbolic Kepler equation did not converge.");
}

// True anomaly to the mean hyperbolic anomaly, N = e sinh(H) - H.
Angle hyperbolic_true_to_mean(const Angle& trueAnomaly, const Unitless& ecc)
{
    // Only the part of the orbit inside the asymptotes is traversed
    if (!(abs(trueAnomaly) < acos(-1.0 * one / ecc))) {
        throw std::domain_error("The true anomaly is beyond the asymptote of the hyperbolic orbit.");
    }
    const Angle hyperbolicAnomaly = 2.0 * math::atanh(sqrt((ecc - 1.0 * one) / (ecc + 1.0 * one)) * tan(trueAnomaly / 2.0));
    return ecc * math::sinh(hyperbolicAnomaly) * rad - hyperbolicAnomaly;
}

} // namespace

/*
    The elliptic conversions are exact, and keep the revolution count of the input: the periodic part of the conversion
    is evaluated on the principal branch, and the whole revolutions of the input are carried over unchanged.
*/

Angle convert_mean_anomaly_to_true_anomaly(const Angle& ma, const Unitless ecc)
{
    if (classify(ecc) == ConicType::HYPERBOLIC) { return hyperbolic_mean_to_true(ma, ecc); }

    const Angle principalMeanAnomaly = wrap_to_pm_pi(ma);
    const Angle eccentricAnomaly     = solve_kepler_elliptic(principalMeanAnomaly, ecc);
    const Angle principalTrueAnomaly = atan2(sqrt(1.0 * one - ecc * ecc) * sin(eccentricAnomaly), cos(eccentricAnomaly) - ecc);
    return principalTrueAnomaly + (ma - principalMeanAnomaly);
}

Angle convert_true_anomaly_to_mean_anomaly(const Angle& ta, const Unitless ecc)
{
    if (classify(ecc) == ConicType::HYPERBOLIC) { return hyperbolic_true_to_mean(ta, ecc); }

    const Angle principalTrueAnomaly = wrap_to_pm_pi(ta);
    const Angle eccentricAnomaly = atan2(sqrt(1.0 * one - ecc * ecc) * sin(principalTrueAnomaly), ecc + cos(principalTrueAnomaly));
    return eccentricAnomaly - ecc * sin(eccentricAnomaly) * rad + (ta - principalTrueAnomaly);
}

Angle convert_eccentric_anomaly_to_mean_anomaly(const Angle& ea, const Unitless ecc)
{
    require_elliptic(ecc);
    return ea - ecc * sin(ea) * rad;
}

Angle convert_mean_anomaly_to_eccentric_anomaly(const Angle& ma, const Unitless ecc)
{
    require_elliptic(ecc);
    const Angle principalMeanAnomaly = wrap_to_pm_pi(ma);
    return solve_kepler_elliptic(principalMeanAnomaly, ecc) + (ma - principalMeanAnomaly);
}

} // namespace astro
} // namespace astrea
```



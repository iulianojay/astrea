/**
 * @file mean_element_conversions.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Conversions between osculating and mean Keplerian elements.
 * @date 2026-12-01
 *
 * @copyright Copyright (c) 2026 Jay Iuliano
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

#include <limits>
#include <numbers>
#include <stdexcept>

#include <mp-units/math.h>
#include <mp-units/systems/si.h>
#include <mp-units/systems/si/math.h>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/state/orbital_elements/Keplerian.hpp>
#include <astro/systems/celestial_body_utilities.hpp>
#include <astro/utilities/conversions.hpp>

namespace astrea {
namespace astro {
namespace detail {

/**
 * @brief The direction of a mean <-> osculating element map.
 */
enum class MeanOsculatingDirection { MEAN_TO_OSCULATING, OSCULATING_TO_MEAN };

/**
 * @brief First-order J2 short-period map of Brouwer's theory between mean and osculating Keplerian elements.
 *
 * Formulated as in Schaub & Junkins, "Analytical Mechanics of Space Systems", Appendix F. The same expressions map
 * mean -> osculating and, with J2 negated, give the first-order inverse osculating -> mean, so the round trip closes to
 * O(J2^2). Both sets are expressed with a true anomaly.
 *
 * @tparam frame The frame of the elements. Must be centered on a body whose equator is the reference plane.
 * @param in The elements to map.
 * @param direction Whether to map mean -> osculating or osculating -> mean.
 * @param j2 The J2 coefficient of the central body.
 * @param radius The equatorial radius of the central body.
 * @return The mapped elements.
 * @throws std::invalid_argument If the elements are not elliptic.
 * @throws std::domain_error If the inclination is critical (cos^2(i) = 1/5), or the result is not elliptic.
 */
template <IsFrame auto frame>
Keplerian<frame> brouwer_map(const Keplerian<frame>& in, const MeanOsculatingDirection direction, const Unitless& j2, const Distance& radius)
{
    using namespace mp_units;
    using namespace mp_units::si;
    using mp_units::si::unit_symbols::m;
    using mp_units::si::unit_symbols::rad;

    static constexpr Angle PI = std::numbers::pi * rad;

    const Unitless sign = (direction == MeanOsculatingDirection::MEAN_TO_OSCULATING) ? 1.0 * one : -1.0 * one;

    if (!(in.get_semimajor() > 0.0 * m) || !(in.get_eccentricity() >= 0.0 * one) || !(in.get_eccentricity() < 1.0 * one)) {
        throw std::invalid_argument("Mean element theories require elliptic elements (a > 0, 0 <= e < 1).");
    }

    if (j2 == 0.0 * one) { return in; }

    // Reflecting across the x-z plane preserves J2 dynamics. Work with prograde orbits to resolve sin(i/2) near i = π.
    const bool retrograde = in.get_inclination() > 0.5 * PI;
    const Angle inc       = retrograde ? PI - in.get_inclination() : in.get_inclination();
    const Angle raan      = retrograde ? -in.get_right_ascension() : in.get_right_ascension();
    const Angle argPer    = in.get_argument_of_perigee();

    const Distance a   = in.get_semimajor();
    const Unitless ecc = in.get_eccentricity();

    const Unitless cosI  = cos(inc);
    const Unitless sinI  = sin(inc);
    const Unitless cosI2 = cosI * cosI;
    const Unitless sinI2 = sinI * sinI;

    // The theory is singular at the critical inclination
    static constexpr Unitless CRITICAL_INCLINATION_TOLERANCE = 1.0e-8 * one;
    const Unitless oneMinusFiveC2                            = 1.0 * one - 5.0 * cosI2;
    if (abs(oneMinusFiveC2) <= CRITICAL_INCLINATION_TOLERANCE) {
        throw std::domain_error("Brouwer mean element theory is singular at the critical inclination.");
    }

    // Place f and M on the same branch before forming the periodic (f - M) term
    const Angle f = wrap_to_pm_pi(in.get_true_anomaly());
    const Angle M = convert_true_anomaly_to_mean_anomaly(f, ecc);

    const Unitless gamma2  = sign * j2 / 2.0 * pow<2>(radius / a);
    const Unitless eta     = sqrt(1.0 * one - ecc * ecc);
    const Unitless eta2    = eta * eta;
    const Unitless eta3    = eta2 * eta;
    const Unitless eta6    = eta3 * eta3;
    const Unitless gamma2p = gamma2 / (eta2 * eta2);
    const Unitless aOverR  = (1.0 * one + ecc * cos(f)) / eta2;

    // sin^2(i) * (1 - 15 cos^2(i)) / (1 - 5 cos^2(i)) cancels the removable 1 / tan(i) singularity at the equator
    const Unitless inclinationRatio  = (1.0 * one - 15.0 * cosI2) / oneMinusFiveC2;
    const Unitless inclinationFactor = sinI2 * inclinationRatio;

    const Unitless cos2w   = cos(2.0 * argPer);
    const Unitless sin2w   = sin(2.0 * argPer);
    const Unitless cos2wf  = cos(2.0 * argPer + f);
    const Unitless cos2w2f = cos(2.0 * argPer + 2.0 * f);
    const Unitless cos2w3f = cos(2.0 * argPer + 3.0 * f);
    const Unitless sin2wf  = sin(2.0 * argPer + f);
    const Unitless sin2w2f = sin(2.0 * argPer + 2.0 * f);
    const Unitless sin2w3f = sin(2.0 * argPer + 3.0 * f);
    const Unitless cosF    = cos(f);

    // f - M + e sin(f), the equation of center
    const Angle centerEquation = f - M + ecc * sin(f) * rad;

    // Semimajor axis
    const Distance aOut =
        a + a * gamma2 * ((3.0 * cosI2 - 1.0 * one) * (pow<3>(aOverR) - 1.0 * one / eta3) + 3.0 * sinI2 * pow<3>(aOverR) * cos2w2f);

    // Eccentricity
    const Unitless cosFCubic = 3.0 * cosF + 3.0 * ecc * cosF * cosF + ecc * ecc * cosF * cosF * cosF;
    const Unitless de1       = gamma2p / 8.0 * ecc * eta2 * inclinationFactor * cos2w;
    const Unitless de =
        de1 + eta2 / 2.0 *
                  (gamma2 * ((3.0 * cosI2 - 1.0 * one) / eta6 * (ecc * eta + ecc / (1.0 * one + eta) + cosFCubic) +
                             3.0 * (1.0 * one - cosI2) / eta6 * (ecc + cosFCubic) * cos2w2f) -
                   gamma2p * (1.0 * one - cosI2) * (3.0 * cos2wf + cos2w3f));

    // Inclination
    const Unitless di = gamma2p / 8.0 * sinI * cosI *
                        (-ecc * ecc * inclinationRatio * cos2w + 4.0 * (3.0 * cos2w2f + 3.0 * ecc * cos2wf + ecc * cos2w3f));

    // Right ascension of the ascending node
    const Unitless nodeLongPeriod = 11.0 * one + 80.0 * cosI2 / oneMinusFiveC2 + 200.0 * cosI2 * cosI2 / (oneMinusFiveC2 * oneMinusFiveC2);
    const Angle dRaan             = -gamma2p / 8.0 * ecc * ecc * cosI * nodeLongPeriod * sin2w * rad -
                        gamma2p / 2.0 * cosI * (6.0 * centerEquation - (3.0 * sin2w2f + 3.0 * ecc * sin2wf + ecc * sin2w3f) * rad);

    // Mean anomaly + argument of perigee + right ascension, which is well-behaved as e -> 0
    const Unitless eSinLongPeriod = 2.0 * one + ecc * ecc - 11.0 * (2.0 * one + 3.0 * ecc * ecc) * cosI2 -
                                    40.0 * (2.0 * one + 5.0 * ecc * ecc) * cosI2 * cosI2 / oneMinusFiveC2 -
                                    400.0 * ecc * ecc * cosI2 * cosI2 * cosI2 / (oneMinusFiveC2 * oneMinusFiveC2);

    const Unitless edMLongPeriod = gamma2p / 8.0 * ecc * eta3 * inclinationFactor * sin2w;
    const Unitless edMShortPeriod =
        -gamma2p / 4.0 * eta3 *
        (2.0 * (3.0 * cosI2 - 1.0 * one) * (pow<2>(aOverR * eta) + aOverR + 1.0 * one) * sin(f) +
         3.0 * (1.0 * one - cosI2) *
             ((-pow<2>(aOverR * eta) - aOverR + 1.0 * one) * sin2wf + (pow<2>(aOverR * eta) + aOverR + 1.0 * one / 3.0) * sin2w3f));
    const Unitless edM = edMLongPeriod + edMShortPeriod;

    Angle sumAngles = M + argPer + raan + gamma2p / 8.0 * eta3 * inclinationFactor * sin2w * rad -
                      gamma2p / 16.0 * eSinLongPeriod * sin2w * rad +
                      gamma2p / 4.0 *
                          (-6.0 * oneMinusFiveC2 * centerEquation +
                           (3.0 * one - 5.0 * cosI2) * (3.0 * sin2w2f + 3.0 * ecc * sin2wf + ecc * sin2w3f) * rad) +
                      dRaan;

    // Only the short-period part of e * dM enters the sum
    sumAngles -= ecc / (eta * (1.0 * one + eta)) * edMShortPeriod * rad;

    // Recombine in non-singular (e cos M, e sin M) and (sin(i/2) cos(Ω), sin(i/2) sin(Ω)) forms
    const Unitless d1 = (ecc + de) * sin(M) + edM * cos(M);
    const Unitless d2 = (ecc + de) * cos(M) - edM * sin(M);

    const Angle half  = 0.5 * inc;
    const Unitless dR = dRaan / (1.0 * rad);
    const Unitless d3 = (sin(half) + cos(half) * di / 2.0) * sin(raan) + sin(half) * dR * cos(raan);
    const Unitless d4 = (sin(half) + cos(half) * di / 2.0) * cos(raan) - sin(half) * dR * sin(raan);

    const Angle MOut       = atan2(d1, d2);
    const Unitless eccOut  = sqrt(d1 * d1 + d2 * d2);
    const Unitless sinHalf = sqrt(d3 * d3 + d4 * d4);

    if (!(aOut > 0.0 * m) || !(eccOut < 1.0 * one) || !(sinHalf <= 1.0 * one)) {
        throw std::domain_error("Mean element map produced non-elliptic elements; the input is outside the theory's validity.");
    }

    const Angle raanOut = atan2(d3, d4);
    const Angle incOut  = 2.0 * asin(sinHalf);
    const Angle wOut    = sumAngles - MOut - raanOut;

    return Keplerian<frame>{ aOut,
                             eccOut,
                             retrograde ? PI - incOut : incOut,
                             wrap_angle(retrograde ? -raanOut : raanOut),
                             wrap_angle(wOut),
                             wrap_angle(convert_mean_anomaly_to_true_anomaly(MOut, eccOut)) };
}

/**
 * @brief Brouwer's first-order J2 map, taking J2 and the equatorial radius from the origin of the frame.
 *
 * @tparam frame The frame of the elements. Must be centered on a celestial body whose equator is the reference plane.
 * @param in The elements to map.
 * @param direction Whether to map mean -> osculating or osculating -> mean.
 * @return The mapped elements.
 */
template <IsFrame auto frame>
Keplerian<frame> brouwer_map(const Keplerian<frame>& in, const MeanOsculatingDirection direction)
{
    return brouwer_map(in, direction, get_j2<frame.origin>(), get_equatorial_radius<frame.origin>());
}

/**
 * @brief Mean motion, i.e. the secular rate of the mean anomaly, for a given mean semimajor axis.
 *
 * First order in J2: n = sqrt(mu / a^3) * (1 + 3/4 J2 (Re / a)^2 (3 cos^2(i) - 1) / (1 - e^2)^(3/2)). This is the
 * relation shared by the Brouwer and Kozai theories, and used by SGP4 for its "Kozai" mean motion. J2 and the
 * equatorial radius are taken from the origin of the frame.
 *
 * @tparam frame The frame of the elements.
 * @param a The mean semimajor axis.
 * @param ecc The mean eccentricity.
 * @param inc The mean inclination.
 * @param mu The gravitational parameter of the central body.
 * @return The mean motion.
 */
template <IsFrame auto frame>
AngularVelocity mean_motion_from_semimajor(const Distance& a, const Unitless& ecc, const Angle& inc, const GravParam& mu)
{
    using namespace mp_units;
    using namespace mp_units::si;
    using mp_units::si::unit_symbols::rad;

    const Unitless j2     = get_j2<frame.origin>();
    const Distance radius = get_equatorial_radius<frame.origin>();

    const Unitless eta   = sqrt(1.0 * one - ecc * ecc);
    const Unitless cosI  = cos(inc);
    const Unitless delta = 0.75 * j2 * pow<2>(radius / a) * (3.0 * cosI * cosI - 1.0 * one) / pow<3>(eta);

    return sqrt(mu / pow<3>(a)) * (1.0 * one + delta) * (1.0 * rad);
}

/**
 * @brief Mean semimajor axis for a given mean motion. Inverts mean_motion_from_semimajor.
 *
 * @tparam frame The frame of the elements.
 * @param n The mean motion.
 * @param ecc The mean eccentricity.
 * @param inc The mean inclination.
 * @param mu The gravitational parameter of the central body.
 * @return The mean semimajor axis.
 * @throws std::invalid_argument If the mean motion is not positive or the eccentricity is not elliptic.
 * @throws std::domain_error If the inversion does not converge.
 */
template <IsFrame auto frame>
Distance semimajor_from_mean_motion(const AngularVelocity& n, const Unitless& ecc, const Angle& inc, const GravParam& mu)
{
    using namespace mp_units;
    using namespace mp_units::si;
    using mp_units::si::unit_symbols::rad;
    using mp_units::si::unit_symbols::s;

    static constexpr unsigned MAX_ITERATIONS = 50;

    if (!(n > 0.0 * rad / s) || !(ecc >= 0.0 * one) || !(ecc < 1.0 * one)) {
        throw std::invalid_argument("Mean motion conversion requires a positive mean motion and 0 <= e < 1.");
    }

    // Start from the two-body relation, then correct for the J2 contribution to the mean motion
    const Frequency twoBodyRate = n / (1.0 * rad);
    Distance a                  = pow<1, 3>(mu / (twoBodyRate * twoBodyRate));
    for (unsigned iter = 0; iter < MAX_ITERATIONS; ++iter) {
        const Unitless ratio     = mean_motion_from_semimajor<frame>(a, ecc, inc, mu) / n;
        const Distance nextA     = a * pow<2, 3>(ratio);
        const bool converged     = abs(nextA - a) < 1.0e-13 * a;
        a                        = nextA;
        if (converged) { return a; }
    }
    throw std::domain_error("Mean motion to semimajor axis conversion did not converge.");
}

} // namespace detail
} // namespace astro
} // namespace astrea

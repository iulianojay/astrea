/**
 * @file planning.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Rule-based planning of Hohmann and bielliptic impulsive transfers between arbitrary closed orbits
 * @date 2026-12-29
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

#include <optional>

#include <astro/astro.hpp>
#include <units/units.hpp>

#include <hermes/analytic-heuristic/impulsive/ImpulsiveTransfer.hpp>

namespace astrea {
namespace hermes {
namespace impulsive {

/**
 * @brief Which family of transfer to use
 */
enum class TransferType {
    HOHMANN,    //!< Two tangent-at-the-transfer-apsides burns, half a transfer orbit apart
    BIELLIPTIC, //!< Three burns via an intermediate apoapsis (requires TransferOptions::biellipticRadius)
    AUTO        //!< The cheaper of the two (bielliptic is only considered when biellipticRadius is set)
};

/**
 * @brief Where the orbit-plane change (inclination and/or RAAN) is performed
 *
 * Plane changes always happen on the line of intersection of the initial and target planes (the "nodes"; for a pure
 * inclination change these are the equatorial nodes).
 */
enum class PlaneChangeStrategy {
    AUTO,             //!< Evaluate every option below and pick the cheapest
    AT_INITIAL_ORBIT, //!< A separate burn on the initial orbit, at whichever node is cheaper
    AT_TARGET_ORBIT,  //!< A separate burn on the target orbit, at whichever node is cheaper
    COMBINED          //!< Folded into the transfer burns (which are then placed on the nodes), with an optimized split
};

/**
 * @brief Options for matching the target's position (true anomaly) as well as its orbit
 */
struct PhasingOptions {
    astro::Date targetEpoch; //!< The epoch at which the target is at the true anomaly given in its elements
    std::size_t maxPhasingRevolutions = 3; //!< Maximum revolutions on a phasing orbit at the arrival point
    std::size_t maxWaitRevolutions    = 0; //!< Maximum extra revolutions on the initial orbit before departing
};

/**
 * @brief Options for planning an impulsive transfer
 */
struct TransferOptions {
    TransferType type = TransferType::AUTO;   //!< Which family of transfer to use
    std::optional<Distance> biellipticRadius; //!< Intermediate apoapsis radius for bielliptic transfers
    PlaneChangeStrategy planeChange = PlaneChangeStrategy::AUTO; //!< Where the plane change is performed
    std::optional<PhasingOptions> phasing; //!< If set, also rendezvous with the target's true anomaly
    Time finalCoast = Time::zero();        //!< How long to coast on the target orbit after the last burn

    /**
     * @brief Lowest periapsis allowed for any intermediate or phasing orbit
     */
    Distance minPeriapsisRadius = 6578.0 * mp_units::si::unit_symbols::km;
};

/**
 * @brief Plan an impulsive transfer from an initial state to a target orbit
 *
 * Candidate burn sequences are built from impulsive rules and the cheapest (lowest total delta-v) is used:
 *   - Size, shape and apse-line changes use Hohmann or bielliptic sequences. The transfer orbit's apsides sit at the
 * burn points, which are the apsides of the initial orbit or the points opposite the target's apsides (so the arrival
 * is at a target apsis). This covers changes in semimajor axis, eccentricity and argument of perigee.
 *   - Plane changes (inclination and/or RAAN) happen on the line of intersection of the two planes, as chosen by
 *     TransferOptions::planeChange.
 *   - No burn exceeds maxDeltaVPerBurn. After every burn the transfer is re-planned from the orbit it leaves the
 *     spacecraft on: the rules are applied to that orbit's own elements, and only the first burn of the cheapest feasible
 *     candidate is taken, clipped to the limit along its direction. A burn that would fall on the same point as the
 *     previous one waits a revolution. Intermediate orbits must keep their periapsis above
 *     TransferOptions::minPeriapsisRadius. With a limit larger than any burn this is the single-shot cheapest transfer.
 *   - The transfer departs at the first opportunity after the initial state's epoch. Burns with negligible delta-v are
 *     dropped. Without phasing, the arrival true anomaly is wherever the transfer arrives.
 *   - With TransferOptions::phasing, the planner may wait whole revolutions on the initial orbit and/or insert a phasing
 *     orbit at the arrival point so the spacecraft arrives with the target. Phasing orbits whose entry or exit burn
 *     exceeds maxDeltaVPerBurn, or whose periapsis is below TransferOptions::minPeriapsisRadius, are rejected.
 *
 * @param initial The initial state (its epoch is the departure reference)
 * @param target The target orbit. Its true anomaly is only used when phasing is requested.
 * @param maxDeltaVPerBurn The largest allowed magnitude of any single burn
 * @param options Planning options
 * @param mu The gravitational parameter of the central body
 * @return ImpulsiveTransfer The cheapest transfer found
 * @throws std::invalid_argument If a bielliptic transfer is requested without TransferOptions::biellipticRadius, the
 * limit is not positive, the initial or target orbit is not closed, the planes differ by 180 degrees (reversed direction
 * of motion), no candidate transfer or phasing orbit is feasible, or no burn sequence keeps within the limit without an
 * intermediate orbit dropping below TransferOptions::minPeriapsisRadius
 * @throws std::runtime_error If re-planning under the limit stops reducing the remaining delta-v or does not reach the
 * target orbit
 * @throws std::logic_error If an internal plan places a burn between orbits that do not intersect
 */
ImpulsiveTransfer plan_transfer(
    const astro::State& initial,
    const astro::Keplerian<astro::frames::primary>& target,
    const Velocity& maxDeltaVPerBurn,
    const TransferOptions& options = {},
    const GravParam& mu            = astro::get_mu<astro::frames::primary.origin>()
);

/**
 * @brief Plan a Hohmann-type transfer (plan_transfer with TransferType::HOHMANN)
 *
 * @param initial The initial state (its epoch is the departure reference)
 * @param target The target orbit. Its true anomaly is only used when phasing is requested.
 * @param maxDeltaVPerBurn The largest allowed magnitude of any single burn
 * @param options Planning options (the transfer type is overridden)
 * @param mu The gravitational parameter of the central body
 * @return ImpulsiveTransfer The cheapest Hohmann-type transfer found
 * @throws std::invalid_argument Under the same conditions as plan_transfer
 * @throws std::runtime_error Under the same conditions as plan_transfer
 * @throws std::logic_error Under the same conditions as plan_transfer
 */
ImpulsiveTransfer plan_hohmann_transfer(
    const astro::State& initial,
    const astro::Keplerian<astro::frames::primary>& target,
    const Velocity& maxDeltaVPerBurn,
    TransferOptions options = {},
    const GravParam& mu     = astro::get_mu<astro::frames::primary.origin>()
);

/**
 * @brief Plan a bielliptic transfer through the given intermediate apoapsis radius (plan_transfer with
 * TransferType::BIELLIPTIC)
 *
 * @param initial The initial state (its epoch is the departure reference)
 * @param target The target orbit. Its true anomaly is only used when phasing is requested.
 * @param intermediateRadius The intermediate apoapsis radius (must be at least the radii of both burn points)
 * @param maxDeltaVPerBurn The largest allowed magnitude of any single burn
 * @param options Planning options (the transfer type and bielliptic radius are overridden)
 * @param mu The gravitational parameter of the central body
 * @return ImpulsiveTransfer The cheapest bielliptic transfer found
 * @throws std::invalid_argument Under the same conditions as plan_transfer, including when intermediateRadius is
 * below every candidate's burn-point radii
 * @throws std::runtime_error Under the same conditions as plan_transfer
 * @throws std::logic_error Under the same conditions as plan_transfer
 */
ImpulsiveTransfer plan_bielliptic_transfer(
    const astro::State& initial,
    const astro::Keplerian<astro::frames::primary>& target,
    const Distance& intermediateRadius,
    const Velocity& maxDeltaVPerBurn,
    TransferOptions options = {},
    const GravParam& mu     = astro::get_mu<astro::frames::primary.origin>()
);

} // namespace impulsive
} // namespace hermes
} // namespace astrea

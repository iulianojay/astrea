/**
 * @file NumericallyAveragedEquationsOfMotion.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief First-order averaged equations of motion of any force model, by quadrature over the mean longitude
 * @date 2026-12-30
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

#include <cstddef>
#include <memory>

#include <units/units.hpp>

#include <astro/propagation/equations_of_motion/AveragedEquationsOfMotion.hpp>
#include <astro/propagation/force_models/ForceModel.hpp>
#include <astro/systems/celestial_body_utilities.hpp>

namespace astrea {
namespace astro {

/**
 * @brief Averages the Gauss variational equations of any force model (and the vehicle's thrust) over one orbit
 *
 * The approach of the Draper Semianalytical Satellite Theory, to first order: the mean elements are treated as
 * osculating, the orbit is sampled at equally spaced mean longitudes (equal time steps), and at each sample the
 * perturbing acceleration (force model plus the vehicle's control authority) moves the elements by the Gauss
 * variational equations. Their average is the secular and long-period rate; the two-body mean motion is added to the
 * mean longitude rate. Every sample is taken at the set's epoch, so time-dependent forces (third bodies, atmosphere)
 * are frozen over the orbit being averaged.
 *
 * The Gauss variations are evaluated as a central difference of the nonsingular DSST coordinate conversion along the
 * velocity change the acceleration produces, which is exact for the linear velocity dependence of the variations.
 *
 * Smooth forces are averaged with equally spaced samples, which converges spectrally. The vehicle's thrust may switch
 * on and off around the orbit (ArcThrustVehicle), so it is sampled in the local RIC frame on a grid four times finer,
 * each switch is located by bisection, and each piece between switches is integrated with 8-point Gauss-Legendre over
 * spans of at most 45 deg; thrust without switches is averaged like the smooth forces. Thrust arcs narrower than the
 * search grid's spacing (360 deg / (4 x quadraturePoints)) may be missed.
 */
class NumericallyAveragedEquationsOfMotion : public AveragedEquationsOfMotion {
  public:
    /**
     * @brief Construct a new NumericallyAveragedEquationsOfMotion
     *
     * @param forces The perturbing forces to average (empty for two-body motion plus the vehicle's thrust)
     * @param quadraturePoints The number of equally spaced mean-longitude samples per orbit
     * @param mu The gravitational parameter of the central body
     * @throws std::invalid_argument If fewer than four quadrature points are requested
     */
    explicit NumericallyAveragedEquationsOfMotion(
        const ForceModel& forces     = {},
        std::size_t quadraturePoints = 64,
        const GravParam& mu          = get_mu<frames::primary.origin>()
    );

    /**
     * @brief Compute the averaged rates of a mean element set
     *
     * @param set The mean elements and their epoch
     * @param vehicle The vehicle (its mass, drag and radiation properties, and any thrust it commands)
     * @return MeanElementSetPartial The averaged rates
     */
    MeanElementSetPartial compute_rates(const MeanElementSet& set, const Vehicle& vehicle) const override;

    /**
     * @brief Create a deep copy
     *
     * @return std::unique_ptr<AveragedEquationsOfMotion> The copy
     */
    std::unique_ptr<AveragedEquationsOfMotion> clone() const override
    {
        return std::make_unique<NumericallyAveragedEquationsOfMotion>(*this);
    }

  private:
    /**
     * @brief Average the force model's Gauss variations over one orbit
     *
     * @param set The mean elements and their epoch
     * @param vehicle The vehicle
     * @return MeanElementSetPartial The averaged rates (zero without forces)
     */
    MeanElementSetPartial average_forces(const MeanElementSet& set, const Vehicle& vehicle) const;

    /**
     * @brief Average the vehicle's thrust over one orbit, integrating piecewise between its switches
     *
     * @param set The mean elements and their epoch
     * @param vehicle The vehicle
     * @return MeanElementSetPartial The averaged rates (zero without thrust)
     */
    MeanElementSetPartial average_thrust(const MeanElementSet& set, const Vehicle& vehicle) const;

    ForceModel _forces;            //!< The perturbing forces to average
    std::size_t _quadraturePoints; //!< Mean-longitude samples per orbit
    GravParam _mu;                 //!< The gravitational parameter of the central body
};

} // namespace astro
} // namespace astrea

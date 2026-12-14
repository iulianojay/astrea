/**
 * @file EquationsOfMotion.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for the base class of equations of motion.
 * @date 2025-08-02
 *
 * @copyright Copyright (c) 2025-2026 Jay Iuliano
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

#include <astro/astro.fwd.hpp>
#include <astro/frames/definitions.hpp>
#include <astro/frames/definitions/primary_frame.hpp>
#include <astro/propagation/force_models/ForceModel.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

/**
 * @brief Base class for equations of motion in astrodynamics.
 */
class EquationsOfMotion {

    using UdsPartialFunc =
        std::function<UserDefinedStatePartial(const State&, const Vehicle&, const Perturbation&, const Perturbation&)>;

  public:
    /**
     * @brief Default constructor for the Equations of Motion class.
     */
    EquationsOfMotion() = default;

    /**
     * @brief Constructor for the Equations of Motion class that takes a ForceModel.
     *
     * @param forces The force model to be used in the equations of motion.
     */
    EquationsOfMotion(const ForceModel& forces);

    /**
     * @brief Destructor for the Equations of Motion class.
     */
    virtual ~EquationsOfMotion() = default;

    /**
     * @brief Computes the partial derivatives of the state.
     *
     * @param state The current state of the vehicle.
     * @param vehicle The vehicle for which the equations of motion are being computed.
     * @return StatePartial The computed partial derivatives of the state.
     */
    StatePartial operator()(const State& state, const Vehicle& vehicle) const;

    /**
     * @brief Computes the partial derivatives of the orbital elements.
     *
     * @param date The current date for which the equations of motion are being computed.
     * @param state The current state of the vehicle.
     * @param vehicle The vehicle for which the equations of motion are being computed.
     * @param perts The perturbations acting on the vehicle.
     * @param control The control forces produced by the vehicle.
     * @return StatePartial The computed partial derivatives of the orbital elements.
     */
    virtual OrbitalElementPartials compute_dynamics(
        const State& state,
        const Vehicle& vehicle,
        const ForceVector<frames::primary>& perts,
        const ForceVector<frames::primary>& control
    ) const = 0;

    /**
     * @brief Computes the kinematic partial derivatives of the attitude.
     *
     * @param state The current state of the vehicle.
     * @param vehicle The vehicle for which the kinematic partials are being computed.
     * @param perts The perturbations acting on the vehicle.
     * @param control The control torques produced by the vehicle.
     * @return AttitudePartials The computed kinematic partial derivatives of the attitude.
     */
    virtual AttitudePartials compute_kinematics(
        const State& state,
        const Vehicle& vehicle,
        const TorqueVector<frames::primary>& perts,
        const TorqueVector<frames::primary>& control
    ) const;

    /**
     * @brief Computes the user-defined state partials.
     *
     * @param state The current state of the vehicle.
     * @param vehicle The vehicle for which the user-defined state partials are being computed.
     * @param perts The perturbations acting on the vehicle.
     * @param control The control authority produced by the vehicle.
     * @return UserDefinedStatePartial The computed user-defined state partials.
     */
    virtual UserDefinedStatePartial
        compute_user_defined_state_partials(const State& state, const Vehicle& vehicle, const Perturbation& perts, const Perturbation& control) const;

    /**
     * @brief Sets the function to compute user-defined state partials.
     *
     * @param func The function to compute user-defined state partials.
     */
    void set_user_defined_state_partial_function(const UdsPartialFunc& func) { udsPartialFunc = func; }

    /**
     * @brief Computes the continuous-time Jacobian of the state dynamics.
     *
     * @param state The current state of the vehicle.
     * @param vehicle The vehicle for which the Jacobian is being computed.
     * @return Jacobian The computed state Jacobian matrix.
     */
    virtual Jacobian compute_jacobian(const State& state, const Vehicle& vehicle) const;

    /**
     * @brief Computes the covariance rate given a Jacobian and a covariance matrix.
     *
     * @param jacobian The Jacobian matrix of the state dynamics.
     * @param covariance The covariance matrix of the state.
     * @return CovarianceRate The computed covariance rate matrix.
     */
    CovarianceRate compute_covariance_rate(const Jacobian& jacobian, const Covariance& covariance) const;

    /**
     * @brief Computes the process noise matrix for the state dynamics.
     *
     * @param state The current state of the vehicle.
     * @param vehicle The vehicle for which the process noise is being computed.
     * @return Covariance The computed process noise matrix.
     */
    virtual CovarianceRate compute_process_noise(const State& state, const Vehicle& vehicle) const;

    /**
     * @brief Returns the expected set of orbital elements for this method.
     *
     * @return std::size_t The expected set id of orbital elements.
     */
    virtual constexpr std::size_t get_expected_set_id() const = 0;

    /**
     * @brief Creates a clone of the current EquationsOfMotion object.
     *
     * @return std::unique_ptr<EquationsOfMotion> A unique pointer to the cloned EquationsOfMotion object.
     */
    virtual std::unique_ptr<EquationsOfMotion> clone() const = 0;

  protected:
    ForceModel forces;             //!< The force model used in the equations of motion
    UdsPartialFunc udsPartialFunc; //!< Function to compute user-defined state partials
};

} // namespace astro
} // namespace astrea

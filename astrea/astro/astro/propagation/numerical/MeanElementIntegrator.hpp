/**
 * @file MeanElementIntegrator.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Integrator for mean (orbit-averaged) element sets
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

#include <memory>
#include <vector>

#include <units/units.hpp>

#include <astro/platforms/Vehicle.hpp>
#include <astro/propagation/equations_of_motion/AveragedEquationsOfMotion.hpp>
#include <astro/propagation/numerical/RungeKuttaIntegrator.hpp>
#include <astro/state/MeanElementHistory.hpp>
#include <astro/state/MeanElementSet.hpp>

namespace astrea {
namespace astro {

/**
 * @brief Integrates mean (orbit-averaged) element sets with averaged equations of motion
 *
 * The mean-element counterpart of Integrator: the same Runge-Kutta methods, step control and settings, applied to a
 * MeanElementSet whose rates come from AveragedEquationsOfMotion. Averaged rates vary slowly, so steps of hours to days
 * are typical. The step error is scaled per element: the semimajor axis relative to itself, h, k, p and q against one,
 * and the (unwrapped, ever-growing) mean longitude against a full turn.
 */
class MeanElementIntegrator : public RungeKuttaIntegrator<MeanElementIntegrator, MeanElementSet, MeanElementSetPartial> {

    friend class RungeKuttaIntegrator<MeanElementIntegrator, MeanElementSet, MeanElementSetPartial>;

  public:
    /**
     * @brief Construct a new MeanElementIntegrator with tolerances and steps suited to averaged dynamics
     *
     * Defaults to DOP45, absolute and relative tolerances of 1e-10 and an initial step of one hour.
     */
    MeanElementIntegrator();

    /**
     * @brief Construct a new MeanElementIntegrator from settings (propagateStm is ignored)
     *
     * @param settings The tolerances, iteration limit, step method and step sizes
     */
    explicit MeanElementIntegrator(const IntegratorSettings& settings);

    /**
     * @brief Copy constructor; deep-copies the equations of motion
     *
     * @param other The integrator to copy
     */
    MeanElementIntegrator(const MeanElementIntegrator& other);

    /**
     * @brief Move constructor
     *
     * @param other The integrator to move from
     */
    MeanElementIntegrator(MeanElementIntegrator&& other) noexcept = default;

    /**
     * @brief Copy-assignment operator; deep-copies the equations of motion
     *
     * @param other The integrator to copy
     * @return MeanElementIntegrator& This integrator
     */
    MeanElementIntegrator& operator=(const MeanElementIntegrator& other);

    /**
     * @brief Move-assignment operator
     *
     * @param other The integrator to move from
     * @return MeanElementIntegrator& This integrator
     */
    MeanElementIntegrator& operator=(MeanElementIntegrator&& other) noexcept = default;

    /**
     * @brief Destroy the MeanElementIntegrator
     */
    ~MeanElementIntegrator() = default;

    /**
     * @brief Set the averaged equations of motion
     *
     * @tparam T The averaged equations of motion type
     * @param eom The averaged equations of motion
     */
    template <typename T>
        requires(std::derived_from<T, AveragedEquationsOfMotion>)
    void set_equations_of_motion(const T& eom)
    {
        _eom = std::make_unique<T>(eom);
    }

    /**
     * @brief Integrate a mean element set over a span
     *
     * @param set0 The initial set
     * @param propTime The span (negative to integrate backward)
     * @param vehicle The vehicle passed to the averaged equations of motion
     * @return MeanElementHistory Every accepted step, in increasing epoch order
     * @throws std::logic_error If no equations of motion are set
     */
    MeanElementHistory propagate(const MeanElementSet& set0, const Time& propTime, Vehicle vehicle);

    /**
     * @brief Integrate a mean element set to an epoch
     *
     * @param set0 The initial set
     * @param endEpoch The final epoch
     * @param vehicle The vehicle passed to the averaged equations of motion
     * @return MeanElementHistory Every accepted step, in increasing epoch order
     * @throws std::logic_error If no equations of motion are set
     */
    MeanElementHistory propagate(const MeanElementSet& set0, const Date& endEpoch, Vehicle vehicle);

    /**
     * @brief Integrate a mean element set over a span, keeping only the final set
     *
     * @param set0 The initial set
     * @param propTime The span (negative to integrate backward)
     * @param vehicle The vehicle passed to the averaged equations of motion
     * @return MeanElementSet The final set
     * @throws std::logic_error If no equations of motion are set
     */
    MeanElementSet propagate_no_storage(const MeanElementSet& set0, const Time& propTime, Vehicle vehicle);

  private:
    std::unique_ptr<AveragedEquationsOfMotion> _eom; //!< The averaged equations of motion
    bool _store = true;                              //!< Whether to record every accepted step
    MeanElementHistory _history;                     //!< The history being recorded by the current integration

    /**
     * @brief Integrate, recording steps if storage is on
     *
     * @param set0 The initial set
     * @param propTime The span
     * @param vehicle The vehicle
     * @return MeanElementHistory The recorded history (at least the final set)
     */
    MeanElementHistory propagate_impl(const MeanElementSet& set0, const Time& propTime, Vehicle& vehicle);

    /**
     * @brief Evaluate the averaged rates (RungeKuttaIntegrator hook)
     *
     * @param time The time since the start
     * @param set The set
     * @param vehicle The vehicle
     * @return MeanElementSetPartial The averaged rates
     */
    MeanElementSetPartial evaluate_rate(const Time& time, const MeanElementSet& set, Vehicle& vehicle);

    /**
     * @brief Compute the largest tolerance-scaled error of a step (RungeKuttaIntegrator hook)
     *
     * @param setNew The set after the step
     * @param setError The embedded error estimate
     * @return Unitless The largest scaled error (2 if any error is not finite)
     */
    Unitless compute_max_error(const MeanElementSet& setNew, const MeanElementSet& setError) const;

    /**
     * @brief Check that the time and elements are finite (RungeKuttaIntegrator hook)
     *
     * @param time The time since the start
     * @param set The set
     * @return true If everything is finite
     */
    bool is_valid(const Time& time, const MeanElementSet& set) const;

    /**
     * @brief No events are detected for mean elements yet (RungeKuttaIntegrator hook)
     *
     * @return StepEventOutcome Never terminal, never triggered
     */
    StepEventOutcome check_events(Time&, MeanElementSet&, Vehicle&)
    {
        return { .isTerminal = false, .eventTriggered = false };
    }

    /**
     * @brief Record an accepted step (RungeKuttaIntegrator hook)
     *
     * @param time The time since the start
     * @param set The set after the step
     * @param vehicle The vehicle
     * @param isForward Whether integration runs forward in time
     */
    void on_step(const Time& time, const MeanElementSet& set, const Vehicle& vehicle, bool isForward);

    /**
     * @brief Record a set in epoch order
     *
     * @param set The set
     * @param isForward Whether integration runs forward in time (append) or backward (prepend)
     */
    void record(const MeanElementSet& set, bool isForward);
};

} // namespace astro
} // namespace astrea

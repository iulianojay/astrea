

# File MeanElementIntegrator.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**propagation**](dir_55ae0edd352c6621ebfa1115f28a0fff.md) **>** [**numerical**](dir_89452d20321c19f5539a283cd906a79c.md) **>** [**MeanElementIntegrator.cpp**](MeanElementIntegrator_8cpp.md)

[Go to the documentation of this file](MeanElementIntegrator_8cpp.md)


```C++
/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <astro/propagation/numerical/MeanElementIntegrator.hpp>

#include <algorithm>
#include <cmath>
#include <numbers>
#include <stdexcept>

#include <mp-units/math.h>

namespace astrea {
namespace astro {

using mp_units::one;
using mp_units::si::unit_symbols::h;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

MeanElementIntegrator::MeanElementIntegrator()
{
    _ABS_TOL         = 1.0e-10 * one;
    _REL_TOL         = 1.0e-10 * one;
    _timeStepInitial = 1.0 * h;
    _stepMethod      = StepMethod::DOP45;
}

MeanElementIntegrator::MeanElementIntegrator(const IntegratorSettings& settings) :
    RungeKuttaIntegrator(settings)
{
}

MeanElementIntegrator::MeanElementIntegrator(const MeanElementIntegrator& other) :
    RungeKuttaIntegrator(other),
    _eom(other._eom ? other._eom->clone() : nullptr),
    _store(other._store)
{
}

MeanElementIntegrator& MeanElementIntegrator::operator=(const MeanElementIntegrator& other)
{
    if (this != &other) {
        RungeKuttaIntegrator::operator=(other);
        _eom   = other._eom ? other._eom->clone() : nullptr;
        _store = other._store;
    }
    return *this;
}

MeanElementHistory MeanElementIntegrator::propagate(const MeanElementSet& set0, const Time& propTime, Vehicle vehicle)
{
    _store = true;
    return propagate_impl(set0, propTime, vehicle);
}

MeanElementHistory MeanElementIntegrator::propagate(const MeanElementSet& set0, const Date& endEpoch, Vehicle vehicle)
{
    return propagate(set0, endEpoch - set0.get_epoch(), vehicle);
}

MeanElementSet MeanElementIntegrator::propagate_no_storage(const MeanElementSet& set0, const Time& propTime, Vehicle vehicle)
{
    _store                          = false;
    const MeanElementHistory result = propagate_impl(set0, propTime, vehicle);
    _store                          = true;
    return result.get_last();
}

MeanElementHistory MeanElementIntegrator::propagate_impl(const MeanElementSet& set0, const Time& propTime, Vehicle& vehicle)
{
    if (!_eom) { throw std::logic_error("The mean element integrator needs averaged equations of motion."); }
    reset_stepper();

    const bool forwardTime = (propTime > 0.0 * s);
    _history               = MeanElementHistory();
    if (_store) { record(set0, forwardTime); }

    MeanElementSet set = set0;
    integrate(set, propTime, vehicle);

    // Always keep the last set, even if integration stopped early
    if (!_store || _history.get_sets().empty() ||
        (forwardTime ? _history.get_last().get_epoch() : _history.get_first().get_epoch()) != set.get_epoch()) {
        record(set, forwardTime);
    }
    return std::move(_history);
}

MeanElementSetPartial MeanElementIntegrator::evaluate_rate(const Time& time, const MeanElementSet& set, Vehicle& vehicle)
{
    count_evaluation();
    MeanElementSet atTime = set;
    atTime.set_epoch(_epoch0 + time);
    return _eom->compute_rates(atTime, vehicle);
}

Unitless MeanElementIntegrator::compute_max_error(const MeanElementSet& setNew, const MeanElementSet& setError) const
{
    const AveragedElements& value = setNew.get_elements();
    const AveragedElements& error = setError.get_elements();

    // Each element's error against its own scale: a against itself, h/k/p/q against one, lambda against a turn
    const double errors[]  = { (error.get_semimajor() / value.get_semimajor()).numerical_value_in(one),
                               error.get_h().numerical_value_in(one),
                               error.get_k().numerical_value_in(one),
                               error.get_p().numerical_value_in(one),
                               error.get_q().numerical_value_in(one),
                               (error.get_mean_longitude() / (2.0 * std::numbers::pi * rad)).numerical_value_in(one) };
    const double tolerance = (_ABS_TOL + _REL_TOL).numerical_value_in(one);

    double maxError = 0.0;
    for (const double elementError : errors) {
        if (!std::isfinite(elementError)) { return 2.0 * one; }
        maxError = std::max(maxError, std::abs(elementError) / tolerance);
    }
    return maxError * one;
}

bool MeanElementIntegrator::is_valid(const Time& time, const MeanElementSet& set) const
{
    const AveragedElements& elements = set.get_elements();
    return mp_units::isfinite(time) && mp_units::isfinite(elements.get_semimajor()) && mp_units::isfinite(elements.get_h()) &&
           mp_units::isfinite(elements.get_k()) && mp_units::isfinite(elements.get_p()) &&
           mp_units::isfinite(elements.get_q()) && mp_units::isfinite(elements.get_mean_longitude());
}

void MeanElementIntegrator::on_step(const Time& /*time*/, const MeanElementSet& set, const Vehicle& /*vehicle*/, bool isForward)
{
    if (_store) { record(set, isForward); }
}

void MeanElementIntegrator::record(const MeanElementSet& set, bool isForward)
{
    if (isForward) { _history.append(set); }
    else {
        _history.prepend(set);
    }
}

} // namespace astro
} // namespace astrea
```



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

#include <hermes/parameterized-direct/sims-flanagan/SimsFlanaganProblem.hpp>

#include <limits>
#include <stdexcept>
#include <string>

#include <mp-units/core.h>
#include <mp-units/systems/si.h>

#include <units/units.hpp>

#include <hermes/parameterized-direct/sims-flanagan/calculations.hpp>

namespace astrea {
namespace hermes {
namespace sims_flanagan {

using namespace mp_units;
using mp_units::non_si::day;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::s;

namespace {

/**
 * @brief Map a normalized value from [0, 1] onto [min, max]
 *
 * @tparam T The quantity type
 * @param value The normalized value (values outside [0, 1] extrapolate linearly)
 * @param min The value that 0 maps to
 * @param max The value that 1 maps to
 * @return T The denormalized value
 */
template <typename T>
T convert_from_unit_interval(double value, const T& min, const T& max)
{
    return min + value * (max - min);
}

/**
 * @brief Map a value from [min, max] onto [0, 1]
 *
 * @tparam T The quantity type
 * @param value The value to normalize (values outside [min, max] map outside [0, 1])
 * @param min The value that maps to 0
 * @param max The value that maps to 1
 * @return double The normalized value
 */
template <typename T>
double convert_to_unit_interval(const T& value, const T& min, const T& max)
{
    return ((value - min) / (max - min)).numerical_value_in(one);
}

} // namespace

SimsFlanaganProblem::SimsFlanaganProblem(const SimsFlanaganSettings& settings) :
    _epoch(settings.epoch),
    _nSegments(settings.nSegments),
    _nSubsegmentsPerSegment(settings.nSubsegmentsPerSegment),
    _maxFlightTime(settings.maxFlightTime),
    _minPosition(settings.minPosition),
    _maxPosition(settings.maxPosition),
    _minVelocity(settings.minVelocity),
    _maxVelocity(settings.maxVelocity),
    _maxDeltaV(settings.maxDeltaV),
    _initialCartesian(settings.initialCartesian),
    _targetCartesian(settings.targetCartesian),
    _integrator(settings.integrator),
    _vehicle(settings.vehicle),
    _segmentDirections(settings.segmentDirections),
    _initialBurn(settings.initialBurn),
    _finalBurn(settings.finalBurn)
{
    if (_nSegments == 0) { throw std::invalid_argument("SimsFlanaganProblem requires at least one segment."); }
    if (_nSubsegmentsPerSegment == 0) {
        throw std::invalid_argument("SimsFlanaganProblem requires at least one subsegment per segment.");
    }

    if (_segmentDirections.empty()) {
        // Default: all segments forward, last segment backward
        _segmentDirections.assign(_nSegments, true);
        _segmentDirections.back() = false;
    }
    else if (_segmentDirections.size() != _nSegments) {
        throw std::invalid_argument(
            "SimsFlanaganProblem has " + std::to_string(_nSegments) + " segments but " +
            std::to_string(_segmentDirections.size()) + " segment directions."
        );
    }

    // Per segment: duration (1), seed position and velocity (6), and 3 per internal burn
    _nBurnsPerSegment     = _nSubsegmentsPerSegment - 1;
    _nDecisionsPerSegment = 7 + 3 * _nBurnsPerSegment;
    _nDecisions = get_junction_burn_offset() + 3 * (_nSegments - 1) + (_initialBurn ? 0 : 3) + (_finalBurn ? 0 : 3);
}

std::string SimsFlanaganProblem::get_name() const { return "Sims-Flanagan Problem"; }

std::size_t SimsFlanaganProblem::get_nx() const { return _nDecisions; }

std::size_t SimsFlanaganProblem::get_nic() const { return 0; }

std::size_t SimsFlanaganProblem::get_nobj() const { return 4; }

std::pair<DoubleVector, DoubleVector> SimsFlanaganProblem::get_bounds() const
{
    const DoubleVector lb(_nDecisions, 0.0);
    const DoubleVector ub(_nDecisions, 1.0);
    return { lb, ub };
}

std::size_t SimsFlanaganProblem::get_junction_burn_offset() const { return _nDecisionsPerSegment * _nSegments; }

DeltaV SimsFlanaganProblem::decode_burn_from_decision_vector(const DoubleVector& x, std::size_t idx) const
{
    return DeltaV{ convert_from_unit_interval(x[idx + 0], -_maxDeltaV, _maxDeltaV),
                   convert_from_unit_interval(x[idx + 1], -_maxDeltaV, _maxDeltaV),
                   convert_from_unit_interval(x[idx + 2], -_maxDeltaV, _maxDeltaV) };
}

void SimsFlanaganProblem::encode_burn_into_decision_vector(const DeltaV& burn, DoubleVector& x, std::size_t idx) const
{
    x[idx + 0] = convert_to_unit_interval(burn.get_dx(), -_maxDeltaV, _maxDeltaV);
    x[idx + 1] = convert_to_unit_interval(burn.get_dy(), -_maxDeltaV, _maxDeltaV);
    x[idx + 2] = convert_to_unit_interval(burn.get_dz(), -_maxDeltaV, _maxDeltaV);
}

Trajectory SimsFlanaganProblem::decode_decision_vector(const DoubleVector& x) const
{
    if (x.size() != _nDecisions) {
        throw std::invalid_argument(
            "Decision vector has " + std::to_string(x.size()) + " elements; expected " + std::to_string(_nDecisions) + "."
        );
    }

    TrajectorySettings settings;
    settings.segmentSettings.reserve(_nSegments);
    astro::Date segmentStartEpoch = _epoch;
    for (std::size_t ii = 0; ii < _nSegments; ++ii) {
        const std::size_t idx = _nDecisionsPerSegment * ii;

        SegmentSettings segSettings;
        segSettings.nSubsegments = _nSubsegmentsPerSegment;
        segSettings.isForward    = _segmentDirections[ii];
        segSettings.duration     = convert_from_unit_interval(x[idx + 0], Time::zero(), _maxFlightTime);

        // Forward segments are seeded at their start, backward segments at their end
        const astro::Date seedEpoch = segSettings.isForward ? segmentStartEpoch : segmentStartEpoch + segSettings.duration;
        segSettings.seedState = State(
            astro::State{ astro::Cartesian<astro::frames::primary>{
                              convert_from_unit_interval(x[idx + 1], _minPosition, _maxPosition),
                              convert_from_unit_interval(x[idx + 2], _minPosition, _maxPosition),
                              convert_from_unit_interval(x[idx + 3], _minPosition, _maxPosition),
                              convert_from_unit_interval(x[idx + 4], _minVelocity, _maxVelocity),
                              convert_from_unit_interval(x[idx + 5], _minVelocity, _maxVelocity),
                              convert_from_unit_interval(x[idx + 6], _minVelocity, _maxVelocity) },
                          seedEpoch }
        );

        segSettings.subsegBurns.reserve(_nBurnsPerSegment);
        for (std::size_t jj = 0; jj < _nBurnsPerSegment; ++jj) {
            segSettings.subsegBurns.push_back(decode_burn_from_decision_vector(x, idx + 7 + 3 * jj));
        }

        segmentStartEpoch = segmentStartEpoch + segSettings.duration;
        settings.segmentSettings.emplace_back(std::move(segSettings));
    }

    // After the per-segment blocks: junction burns, then the departure and arrival burns if they are free
    std::size_t idx = get_junction_burn_offset();
    settings.segBurns.reserve(_nSegments - 1);
    for (std::size_t ii = 0; ii + 1 < _nSegments; ++ii, idx += 3) {
        settings.segBurns.push_back(decode_burn_from_decision_vector(x, idx));
    }

    if (_initialBurn) { settings.initialBurn = *_initialBurn; }
    else {
        settings.initialBurn = decode_burn_from_decision_vector(x, idx);
        idx += 3;
    }
    if (_finalBurn) { settings.finalBurn = *_finalBurn; }
    else {
        settings.finalBurn = decode_burn_from_decision_vector(x, idx);
    }

    return Trajectory(settings);
}

DoubleVector SimsFlanaganProblem::encode_trajectory(const Trajectory& trajectory) const
{
    const auto& segments = trajectory.get_segments();
    if (segments.size() != _nSegments) {
        throw std::invalid_argument(
            "Trajectory has " + std::to_string(segments.size()) + " segments; expected " + std::to_string(_nSegments) + "."
        );
    }

    DoubleVector x(_nDecisions, 0.0);
    for (std::size_t ii = 0; ii < _nSegments; ++ii) {
        const auto& segment = segments[ii];
        if (segment.get_subsegments().size() != _nSubsegmentsPerSegment) {
            throw std::invalid_argument(
                "Segment " + std::to_string(ii) + " has " + std::to_string(segment.get_subsegments().size()) +
                " subsegments; expected " + std::to_string(_nSubsegmentsPerSegment) + "."
            );
        }
        const std::size_t idx = _nDecisionsPerSegment * ii;

        x[idx + 0] = convert_to_unit_interval(segment.get_duration(), Time::zero(), _maxFlightTime);

        // Seed from the node this problem propagates from, which need not match the trajectory's own segment direction
        const auto seed =
            (_segmentDirections[ii] ? segment.get_initial_node().get_state_in() : segment.get_final_node().get_state_out())
                .get_cartesian();
        x[idx + 1] = convert_to_unit_interval(seed.get_x(), _minPosition, _maxPosition);
        x[idx + 2] = convert_to_unit_interval(seed.get_y(), _minPosition, _maxPosition);
        x[idx + 3] = convert_to_unit_interval(seed.get_z(), _minPosition, _maxPosition);
        x[idx + 4] = convert_to_unit_interval(seed.get_vx(), _minVelocity, _maxVelocity);
        x[idx + 5] = convert_to_unit_interval(seed.get_vy(), _minVelocity, _maxVelocity);
        x[idx + 6] = convert_to_unit_interval(seed.get_vz(), _minVelocity, _maxVelocity);

        // Burns are padded to one per internal node, so this matches the shape checked above
        const auto& burns = segment.get_burns();
        for (std::size_t jj = 0; jj < _nBurnsPerSegment; ++jj) {
            encode_burn_into_decision_vector(burns[jj], x, idx + 7 + 3 * jj);
        }
    }

    // Same tail layout as decode_decision_vector; fixed end burns have no slot
    std::size_t idx           = get_junction_burn_offset();
    const auto& junctionBurns = trajectory.get_burns();
    for (std::size_t ii = 0; ii + 1 < _nSegments; ++ii, idx += 3) {
        encode_burn_into_decision_vector(junctionBurns[ii], x, idx);
    }

    if (!_initialBurn) {
        encode_burn_into_decision_vector(trajectory.get_initial_burn(), x, idx);
        idx += 3;
    }
    if (!_finalBurn) { encode_burn_into_decision_vector(trajectory.get_final_burn(), x, idx); }

    return x;
}

SimsFlanaganEvaluation SimsFlanaganProblem::evaluate_decision_vector(const DoubleVector& x) const
{
    Trajectory trajectory = decode_decision_vector(x);

    // Infeasible decisions (e.g. zero-duration segments) are reported rather than aborting the optimizer
    try {
        trajectory.propagate(_integrator, _vehicle);
    }
    catch (...) {
        return SimsFlanaganEvaluation{ .isPropagated = false, .junctions = {}, .boundaries = {}, .totalDeltaV = {}, .timeOfFlight = {} };
    }

    return SimsFlanaganEvaluation{ .isPropagated = true,
                                   .junctions    = compute_continuity_violations(trajectory),
                                   .boundaries = compute_boundary_violations(trajectory, _initialCartesian, _targetCartesian),
                                   .totalDeltaV  = compute_total_delta_v(trajectory).totalDeltaV,
                                   .timeOfFlight = compute_total_time_of_flight(trajectory) };
}

DoubleVector SimsFlanaganProblem::fitness(const DoubleVector& x) const
{
    // Infeasible decisions score as infinitely bad
    const SimsFlanaganEvaluation evaluation = evaluate_decision_vector(x);
    if (!evaluation.isPropagated) {
        constexpr double inf = std::numeric_limits<double>::infinity();
        return { inf, inf, inf, inf };
    }

    const Distance positionViolation = evaluation.junctions.positionViolation + evaluation.boundaries.positionViolation;
    const Velocity velocityViolation = evaluation.junctions.velocityViolation + evaluation.boundaries.velocityViolation;
    return { positionViolation.numerical_value_in(km),
             velocityViolation.numerical_value_in(km / s),
             evaluation.totalDeltaV.numerical_value_in(km / s),
             evaluation.timeOfFlight.numerical_value_in(day) };
}

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea

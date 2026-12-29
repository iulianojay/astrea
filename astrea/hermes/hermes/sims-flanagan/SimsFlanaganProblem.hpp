/**
 * @file SimsFlanaganProblem.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Header file for the Sims-Flanagan problem module
 * @date 2026-04-24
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
#include <string>
#include <vector>

#include <pagmo/problem.hpp>

#include <units/units.hpp>

#include <hermes/sims-flanagan/model.hpp>
#include <hermes/sims-flanagan/settings.hpp>
#include <hermes/types/typedefs.hpp>

namespace astrea {
namespace hermes {
namespace sims_flanagan {

/**
 * @brief A class representing the Sims-Flanagan trajectory optimization problem, which can be used with pagmo for optimization
 *
 * The trajectory has n segments of m subsegments each, giving n * m + 1 nodes with one impulsive burn per node. Every value
 * in the decision vector is normalized to [0, 1]. The decision vector is laid out as:
 *
 *   - For each segment (7 + 3 * (m - 1) values): duration, seed position (x, y, z), seed velocity (vx, vy, vz), and the
 *     burns at the m - 1 internal nodes of the segment (dvx, dvy, dvz each).
 *   - The burns at the n - 1 junctions between segments (3 values each).
 *   - The departure burn (3 values), unless fixed in the settings.
 *   - The arrival burn (3 values), unless fixed in the settings.
 */
class SimsFlanaganProblem {
  public:
    /**
     * @brief Default constructor for the SimsFlanaganProblem class
     */
    SimsFlanaganProblem() = default;

    /**
     * @brief Construct a new SimsFlanaganProblem object from the given settings
     *
     * @param settings The settings for the Sims-Flanagan problem
     * @throws std::invalid_argument If there are no segments or subsegments, or segmentDirections has the wrong size
     */
    SimsFlanaganProblem(const SimsFlanaganSettings& settings);

    /**
     * @brief Default destructor for the SimsFlanaganProblem class
     */
    ~SimsFlanaganProblem() = default;

    SimsFlanaganProblem(const SimsFlanaganProblem&)            = default;
    SimsFlanaganProblem(SimsFlanaganProblem&&)                 = default;
    SimsFlanaganProblem& operator=(const SimsFlanaganProblem&) = default;
    SimsFlanaganProblem& operator=(SimsFlanaganProblem&&)      = default;

    /**
     * @brief Get the number of decision variables for this problem
     *
     * @return std::size_t The number of decision variables for this problem
     */
    std::size_t get_nx() const;

    /**
     * @brief Get the number of inequality constraints for this problem
     *
     * @return std::size_t The number of inequality constraints for this problem
     */
    std::size_t get_nic() const;

    /**
     * @brief Get the number of objectives for this problem
     *
     * @return std::size_t The number of objectives for this problem
     */
    std::size_t get_nobj() const;

    /**
     * @brief Get the bounds for the decision variables of this problem
     *
     * @return std::pair<DoubleVector, DoubleVector> A pair of vectors representing the lower and upper bounds for the decision variables of this problem
     */
    std::pair<DoubleVector, DoubleVector> get_bounds() const;

    /**
     * @brief Evaluate the fitness of a given decision vector
     *
     * The objectives are, in order: summed junction and boundary position mismatch (km), summed junction and boundary
     * velocity mismatch (km/s), total delta-v (km/s), and total time of flight (days).
     *
     * @param x The decision vector to evaluate
     * @return DoubleVector The fitness values for the given decision vector
     */
    DoubleVector fitness(const DoubleVector& x) const;

    /**
     * @brief Get the name of this problem
     *
     * @return std::string The name of this problem
     */
    std::string get_name() const;

    /**
     * @brief Decode a decision vector into an unpropagated Trajectory object
     *
     * Segment seed epochs are chained from the problem epoch using the decoded segment durations.
     *
     * @param x The decision vector to decode
     * @return Trajectory The Trajectory object decoded from the given decision vector
     * @throws std::invalid_argument If x does not have get_nx() elements
     */
    Trajectory decode_decision_vector(const DoubleVector& x) const;

    /**
     * @brief Encode a propagated Trajectory object into a decision vector
     *
     * The trajectory must have the same number of segments and subsegments per segment as this problem. Each segment
     * seed is taken from the node this problem's segment direction propagates from, so any propagated trajectory (e.g.
     * an all-forward ballistic guess) can be encoded regardless of its own segment directions. Values outside the
     * problem bounds encode outside [0, 1].
     *
     * @param trajectory The Trajectory object to encode
     * @return DoubleVector The decision vector encoded from the given Trajectory object
     * @throws std::invalid_argument If the trajectory shape does not match this problem
     */
    DoubleVector encode_trajectory(const Trajectory& trajectory) const;

  private:
    astro::Date _epoch;                  //!< The departure epoch for the trajectory
    std::size_t _nSegments;              //!< The number of segments in the trajectory
    std::size_t _nSubsegmentsPerSegment; //!< The number of subsegments per segment in the trajectory
    Time _maxFlightTime;                 //!< The maximum duration of any single segment
    Distance _minPosition;               //!< The minimum value of any position component of a segment seed state
    Distance _maxPosition;               //!< The maximum value of any position component of a segment seed state
    Velocity _minVelocity;               //!< The minimum value of any velocity component of a segment seed state
    Velocity _maxVelocity;               //!< The maximum value of any velocity component of a segment seed state
    Velocity _maxDeltaV;                 //!< The maximum magnitude of any component of any burn

    astro::Cartesian<astro::frames::primary> _initialCartesian; //!< The pre-departure-burn state at the first node
    astro::Cartesian<astro::frames::primary> _targetCartesian;  //!< The post-arrival-burn state at the last node

    mutable astro::Integrator _integrator; //!< The integrator to use for propagating the trajectory
    mutable astro::Vehicle _vehicle;       //!< The vehicle to use for propagating the trajectory

    std::vector<bool> _segmentDirections; //!< Forward (true) / backward (false) for each segment
    std::optional<DeltaV> _initialBurn;   //!< Fixed departure burn, or empty if it is a decision variable
    std::optional<DeltaV> _finalBurn;     //!< Fixed arrival burn, or empty if it is a decision variable

    std::size_t _nBurnsPerSegment;     //!< The number of internal-node burns per segment (nSubsegmentsPerSegment - 1)
    std::size_t _nDecisionsPerSegment; //!< The number of decision variables per segment (7 + 3 * nBurnsPerSegment)
    std::size_t _nDecisions;           //!< The total number of decision variables for the trajectory

    /**
     * @brief Get the index of the first junction burn in the decision vector
     *
     * @return std::size_t The index of the first junction burn in the decision vector
     */
    std::size_t get_junction_burn_offset() const;

    /**
     * @brief Decode a burn from three normalized decision values
     *
     * @param x The decision vector
     * @param idx The index of the burn's first component
     * @return DeltaV The decoded burn
     */
    DeltaV decode_burn_from_decision_vector(const DoubleVector& x, std::size_t idx) const;

    /**
     * @brief Encode a burn into three normalized decision values
     *
     * @param burn The burn to encode
     * @param x The decision vector to write into
     * @param idx The index of the burn's first component
     */
    void encode_burn_into_decision_vector(const DeltaV& burn, DoubleVector& x, std::size_t idx) const;
};

} // namespace sims_flanagan
} // namespace hermes
} // namespace astrea

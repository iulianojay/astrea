/**
 * @file FieldOfView.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Field of View (FoV) classes for representing different types of sensor fields of view.
 * @date 2025-08-03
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

#include <numbers>
#include <unordered_map>

#include <mp-units/math.h>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/frames/definitions/dynamic_frames/tags.hpp>
#include <astro/frames/framework/CartesianVector.hpp>
#include <astro/frames/framework/frame_concepts.hpp>

namespace astrea {
namespace trace {

/**
 * @brief Direction of a target in a sensor's own axes.
 *
 * The components are the projections of the unit target direction onto the sensor's along-track axis, its cross-track
 * axis (boresight x along-track) and its boresight. Being projections, they do not depend on the frame the sensor and
 * target vectors were expressed in.
 */
struct SensorFrameDirection {
    Unitless alongTrack; //!< Component along the along-track axis
    Unitless crossTrack; //!< Component along the cross-track axis
    Unitless boresight;  //!< Component along the boresight
};

/**
 * @brief Base class for Field of View (FoV) representations.
 *
 * This class defines the interface for different types of fields of view. Each shape reports a signed angular margin
 * to its boundary, which is non-negative inside the field of view. The margin is continuous in the target direction,
 * so access analysis can locate exactly when a target crosses the boundary.
 *
 * Queries accept vectors in any frame, as long as every vector in one query is in the same frame.
 */
class FieldOfView {
  public:
    /**
     * @brief Default constructor for FieldOfView.
     */
    FieldOfView() = default;

    /**
     * @brief Virtual destructor for FieldOfView.
     *
     * Ensures proper cleanup of derived classes.
     */
    virtual ~FieldOfView() = default;

    /**
     * @brief Signed angular margin of a target inside the field of view, given the sensor's orientation about its boresight.
     *
     * @param boresight The boresight vector of the sensor.
     * @param target The target vector to check.
     * @param alongTrack Vector defining the sensor's along-track axis. Its component along the boresight is ignored. An
     * axis parallel to the boresight (e.g. a forward-looking sensor) defines no orientation, so it is treated as absent.
     * @return Angle Angle by which the target is inside the field of view; negative when it is outside.
     * @throws std::logic_error If the shape needs the sensor's orientation and the along-track axis is parallel to the
     * boresight.
     */
    template <astro::IsFrame auto frame>
    Angle margin(
        const astro::CartesianVector<Distance, frame>& boresight,
        const astro::CartesianVector<Distance, frame>& target,
        const astro::CartesianVector<Distance, frame>& alongTrack
    ) const
    {
        static const Unitless MIN_ORIENTATION_SINE = 1.0e-6 * mp_units::one;
        const bool isOriented = boresight.direction().cross(alongTrack.direction()).norm() > MIN_ORIENTATION_SINE;
        return sensor_frame_margin(to_sensor_frame(boresight, target, isOriented ? alongTrack : reference_axis(boresight)), isOriented);
    }

    /**
     * @brief Signed angular margin of a target inside the field of view, for shapes that do not need the sensor's
     * orientation about its boresight.
     *
     * @param boresight The boresight vector of the sensor.
     * @param target The target vector to check.
     * @return Angle Angle by which the target is inside the field of view; negative when it is outside.
     * @throws std::logic_error If the shape needs the sensor's orientation.
     */
    template <astro::IsFrame auto frame>
    Angle margin(const astro::CartesianVector<Distance, frame>& boresight, const astro::CartesianVector<Distance, frame>& target) const
    {
        return sensor_frame_margin(to_sensor_frame(boresight, target, reference_axis(boresight)), false);
    }

    /**
     * @brief Checks if a target is within the field of view, given the sensor's orientation about its boresight.
     *
     * @param boresight The boresight vector of the sensor.
     * @param target The target vector to check.
     * @param alongTrack Vector defining the sensor's along-track axis. Its component along the boresight is ignored.
     * @return true If the target is within the field of view.
     * @return false If the target is outside the field of view.
     */
    template <astro::IsFrame auto frame>
    bool contains(
        const astro::CartesianVector<Distance, frame>& boresight,
        const astro::CartesianVector<Distance, frame>& target,
        const astro::CartesianVector<Distance, frame>& alongTrack
    ) const
    {
        return margin(boresight, target, alongTrack) >= Angle::zero();
    }

    /**
     * @brief Checks if a target is within the field of view, for shapes that do not need the sensor's orientation.
     *
     * @param boresight The boresight vector of the sensor.
     * @param target The target vector to check.
     * @return true If the target is within the field of view.
     * @return false If the target is outside the field of view.
     * @throws std::logic_error If the shape needs the sensor's orientation.
     */
    template <astro::IsFrame auto frame>
    bool contains(const astro::CartesianVector<Distance, frame>& boresight, const astro::CartesianVector<Distance, frame>& target) const
    {
        return margin(boresight, target) >= Angle::zero();
    }

    /**
     * @brief Returns the maximum off-boresight half-angle for this field of view.
     *
     * Used for spatial index culling to determine the maximum sensor footprint radius.
     * The default returns π/2 rad, a conservative bound covering the full hemisphere.
     *
     * @return Angle Maximum off-boresight half-angle.
     */
    virtual Angle max_half_angle() const { return std::numbers::pi / 2.0 * mp_units::si::unit_symbols::rad; }

  protected:
    /**
     * @brief Signed angular margin of a target direction given in the sensor's own axes.
     *
     * @param direction Target direction in the sensor's axes.
     * @param isOriented False when the caller gave no along-track axis, in which case the along-track and cross-track
     * axes are an arbitrary perpendicular pair and only rotationally symmetric quantities are meaningful.
     * @return Angle Angle by which the target is inside the field of view; negative when it is outside.
     */
    virtual Angle sensor_frame_margin(const SensorFrameDirection& direction, const bool isOriented) const = 0;

  private:
    template <astro::IsFrame auto frame>
    static SensorFrameDirection to_sensor_frame(
        const astro::CartesianVector<Distance, frame>& boresight,
        const astro::CartesianVector<Distance, frame>& target,
        const astro::CartesianVector<Distance, frame>& alongTrack
    )
    {
        // Orthonormal sensor axes: the along-track axis is the along-track input made perpendicular to the boresight
        const auto boresightDir = boresight.direction();
        const auto crossDir     = boresightDir.cross(alongTrack).direction();
        const auto alongDir     = crossDir.cross(boresightDir).direction();
        const auto targetDir    = target.direction();
        return { targetDir.dot(alongDir), targetDir.dot(crossDir), targetDir.dot(boresightDir) };
    }

    /// The frame axis least aligned with the boresight, used as the along-track axis when none is given.
    template <astro::IsFrame auto frame>
    static astro::CartesianVector<Distance, frame> reference_axis(const astro::CartesianVector<Distance, frame>& boresight)
    {
        const Distance x      = abs(boresight.get_x());
        const Distance y      = abs(boresight.get_y());
        const Distance z      = abs(boresight.get_z());
        const Distance length = boresight.norm();
        if (x <= y && x <= z) { return { length, Distance::zero(), Distance::zero() }; }
        if (y <= z) { return { Distance::zero(), length, Distance::zero() }; }
        return { Distance::zero(), Distance::zero(), length };
    }
};

} // namespace trace
} // namespace astrea
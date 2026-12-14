/**
 * @file RectangularFieldOfView.hpp
 * @author Jay Iuliano (iuliano.jay@gmail.com)
 * @brief Rectangular field of view for sensors in the astrea trace library.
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

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/frames/definitions/dynamic_frames/tags.hpp>

#include <trace/platforms/sensors/fov/FieldOfView.hpp>

namespace astrea {
namespace trace {

/**
 * @brief Rectangular field of view defined by half-angles about the boresight.
 *
 * The rectangle is aligned to an along-track axis (supplied at query time), so a target is inside the field of view
 * when the angle between its projection onto the along-track/boresight plane and the boresight is within
 * the along-track half-angle, and likewise for the cross-track direction. Queries must supply the along-track axis.
 */
class RectangularFieldOfView : public FieldOfView {
  public:
    /**
     * @brief Constructor for RectangularFieldOfView.
     *
     * @param halfCrossTrack Half-angle of the field of view in the direction perpendicular to the along-track axis.
     * @param halfAlongTrack Half-angle of the field of view in the direction of the along-track axis.
     */
    RectangularFieldOfView(const Angle& halfCrossTrack, const Angle& halfAlongTrack);

    ~RectangularFieldOfView() = default;

    /**
     * @brief Largest off-boresight angle in the field of view, which is the angle to the corners.
     */
    Angle max_half_angle() const override { return _maxHalfAngle; }

  protected:
    /**
     * @brief Angle by which the target is inside the rectangle.
     *
     * The target's along-track and cross-track angles are measured from the boresight in the planes spanned by the
     * boresight and each axis. The margin is the smaller of the two half-angles' clearances.
     *
     * @throws std::logic_error If the sensor's orientation is not known, including when the along-track axis is
     * parallel to the boresight.
     */
    Angle sensor_frame_margin(const SensorFrameDirection& direction, const bool isOriented) const override;

  private:
    Angle _halfCrossTrack; //!< Cross-track half-angle
    Angle _halfAlongTrack; //!< Along-track half-angle
    Angle _maxHalfAngle;   //!< Off-boresight angle of the rectangle's corners
};

} // namespace trace
} // namespace astrea

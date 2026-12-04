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
 * the along-track half-angle, and likewise for the cross-track direction.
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

    using FieldOfView::contains;

    /**
     * @brief Not supported: a rectangular field of view needs the sensor orientation about the boresight.
     *
     * @throws std::logic_error Always.
     */
    bool contains(
        const astro::CartesianVector<Distance, astro::frames::earth::icrf>& boresight,
        const astro::CartesianVector<Distance, astro::frames::earth::icrf>& target
    ) const override;

    /**
     * @brief Checks if a target is within the rectangular field of view.
     *
     * @param boresight The boresight vector of the sensor.
     * @param target The target vector to check.
     * @param alongTrack Vector defining the along-track axis. Its component along the boresight is ignored.
     * @return true If the target is within the field of view.
     * @return false If the target is outside the field of view.
     */
    bool contains(
        const astro::CartesianVector<Distance, astro::frames::earth::icrf>& boresight,
        const astro::CartesianVector<Distance, astro::frames::earth::icrf>& target,
        const astro::CartesianVector<Distance, astro::frames::earth::icrf>& alongTrack
    ) const override;

    /**
     * @brief Largest off-boresight angle in the field of view, which is the angle to the corners.
     */
    Angle max_half_angle() const override { return _maxHalfAngle; }

  private:
    Unitless _tanHalfCrossTrack; //!< tan of the cross-track half-angle
    Unitless _tanHalfAlongTrack; //!< tan of the along-track half-angle
    Angle _maxHalfAngle;         //!< Off-boresight angle of the rectangle's corners
};

} // namespace trace
} // namespace astrea

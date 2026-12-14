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
#include <vector>

#include <gtl/phmap.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/frames/definitions/dynamic_frames/tags.hpp>
#include <units/units.hpp>

#include <trace/platforms/sensors/fov/FieldOfView.hpp>

namespace astrea {
namespace trace {

/**
 * @brief Polygonal field of view implementation.
 *
 * This class represents a polygonal field of view defined by a set of points.
 */
class PolygonalFieldOfView : public FieldOfView {
  public:
    /**
     * @brief Constructor for PolygonalFieldOfView.
     *
     * @param halfConeAngle The half-cone angle defining the field of view.
     * @param nPoints The number of points defining the polygon.
     */
    PolygonalFieldOfView(const Angle& halfConeAngle = std::numbers::pi / 4.0 * mp_units::si::unit_symbols::rad, const int& nPoints = 72);

    /**
     * @brief Constructor for PolygonalFieldOfView with specified half-cone width and height.
     *
     * @param halfConeWidth The half-cone width angle.
     * @param halfConeHeight The half-cone height angle.
     * @param nPoints The number of points defining the polygon.
     */
    PolygonalFieldOfView(const Angle& halfConeWidth, const Angle& halfConeHeight, const int& nPoints = 72);

    /**
     * @brief Constructor for PolygonalFieldOfView with a set of points.
     *
     * @param points A map of angles defining the polygonal field of view.
     */
    PolygonalFieldOfView(const gtl::flat_hash_map<Angle, Angle>& points) :
        _points(points)
    {
        find_min_and_max_angles();
        sort_vertices();
    }

    /**
     * @brief Default destructor for PolygonalFieldOfView.
     */
    ~PolygonalFieldOfView() = default;

    Angle max_half_angle() const override { return _maxHalfAngle; }

  protected:
    /**
     * @brief Boundary off-boresight angle at the target's azimuth minus the target's off-boresight angle.
     *
     * The boundary's off-boresight angle is interpolated linearly in azimuth between the neighbouring vertices. Without
     * the sensor's orientation the azimuth is measured from an arbitrary axis, so only rotationally symmetric polygons
     * give meaningful results.
     */
    Angle sensor_frame_margin(const SensorFrameDirection& direction, const bool isOriented) const override;

  private:
    // The key angle is the azimuth around the boresight, measured from the sensor's along-track axis towards its
    // cross-track axis, and the value angle is the off-boresight angle of the boundary at that azimuth
    gtl::flat_hash_map<Angle, Angle> _points;                    //!< Map of angles defining the polygonal field of view
    std::vector<std::pair<Angle, Angle>> _vertices; //!< (azimuth in [0, 2pi), off-boresight angle), by azimuth
    Angle _minHalfAngle = 0.0 * mp_units::si::unit_symbols::rad; //!< Minimum off-boresight half angle
    Angle _maxHalfAngle = std::numeric_limits<Angle>::infinity(); //!< Maximum off-boresight half angle

    /**
     * @brief Finds the minimum and maximum off-boresight angles from _points
     */
    void find_min_and_max_angles();

    /**
     * @brief Builds _vertices from _points, ordered by azimuth.
     */
    void sort_vertices();

    /**
     * @brief Off-boresight angle of the boundary at an azimuth.
     *
     * @param azimuth Azimuth around the boresight.
     * @return Angle Boundary off-boresight angle, interpolated between the neighbouring vertices.
     */
    Angle boundary_angle(const Angle& azimuth) const;
};

} // namespace trace
} // namespace astrea
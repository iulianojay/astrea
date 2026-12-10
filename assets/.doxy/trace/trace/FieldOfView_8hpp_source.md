

# File FieldOfView.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**trace**](dir_e30098dbada9bbfb44888190c04e2af0.md) **>** [**trace**](dir_f04035ba8afac2675c737f654641e7b5.md) **>** [**platforms**](dir_4dbda61db413396ce1d3b920f98dbf93.md) **>** [**sensors**](dir_4c34a36d272c54a3547c6d2c18e9dea2.md) **>** [**fov**](dir_303a66b90134ad3dff734d202c421315.md) **>** [**FieldOfView.hpp**](FieldOfView_8hpp.md)

[Go to the documentation of this file](FieldOfView_8hpp.md)


```C++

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

struct SensorFrameDirection {
    Unitless alongTrack; 
    Unitless crossTrack; 
    Unitless boresight;  
};

class FieldOfView {
  public:
    FieldOfView() = default;

    virtual ~FieldOfView() = default;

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

    template <astro::IsFrame auto frame>
    Angle margin(const astro::CartesianVector<Distance, frame>& boresight, const astro::CartesianVector<Distance, frame>& target) const
    {
        return sensor_frame_margin(to_sensor_frame(boresight, target, reference_axis(boresight)), false);
    }

    template <astro::IsFrame auto frame>
    bool contains(
        const astro::CartesianVector<Distance, frame>& boresight,
        const astro::CartesianVector<Distance, frame>& target,
        const astro::CartesianVector<Distance, frame>& alongTrack
    ) const
    {
        return margin(boresight, target, alongTrack) >= Angle::zero();
    }

    template <astro::IsFrame auto frame>
    bool contains(const astro::CartesianVector<Distance, frame>& boresight, const astro::CartesianVector<Distance, frame>& target) const
    {
        return margin(boresight, target) >= Angle::zero();
    }

    virtual Angle max_half_angle() const { return std::numbers::pi / 2.0 * mp_units::si::unit_symbols::rad; }

  protected:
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
```



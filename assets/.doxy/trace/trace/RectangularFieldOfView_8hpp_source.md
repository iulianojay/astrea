

# File RectangularFieldOfView.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**trace**](dir_e30098dbada9bbfb44888190c04e2af0.md) **>** [**trace**](dir_f04035ba8afac2675c737f654641e7b5.md) **>** [**platforms**](dir_4dbda61db413396ce1d3b920f98dbf93.md) **>** [**sensors**](dir_4c34a36d272c54a3547c6d2c18e9dea2.md) **>** [**fov**](dir_303a66b90134ad3dff734d202c421315.md) **>** [**RectangularFieldOfView.hpp**](RectangularFieldOfView_8hpp.md)

[Go to the documentation of this file](RectangularFieldOfView_8hpp.md)


```C++

#pragma once

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/frames/definitions/dynamic_frames/tags.hpp>

#include <trace/platforms/sensors/fov/FieldOfView.hpp>

namespace astrea {
namespace trace {

class RectangularFieldOfView : public FieldOfView {
  public:
    RectangularFieldOfView(const Angle& halfCrossTrack, const Angle& halfAlongTrack);

    ~RectangularFieldOfView() = default;

    using FieldOfView::contains;

    bool contains(
        const astro::CartesianVector<Distance, astro::frames::earth::icrf>& boresight,
        const astro::CartesianVector<Distance, astro::frames::earth::icrf>& target
    ) const override;

    bool contains(
        const astro::CartesianVector<Distance, astro::frames::earth::icrf>& boresight,
        const astro::CartesianVector<Distance, astro::frames::earth::icrf>& target,
        const astro::CartesianVector<Distance, astro::frames::earth::icrf>& alongTrack
    ) const override;

    Angle max_half_angle() const override { return _maxHalfAngle; }

  private:
    Unitless _tanHalfCrossTrack; 
    Unitless _tanHalfAlongTrack; 
    Angle _maxHalfAngle;         
};

} // namespace trace
} // namespace astrea
```



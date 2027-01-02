

# File ProfiledThrustVehicle.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**platforms**](dir_2552b27872b33d254ad75ac21654b66a.md) **>** [**vehicles**](dir_6209fec1d31cfd277683fcd634983a45.md) **>** [**ProfiledThrustVehicle.hpp**](ProfiledThrustVehicle_8hpp.md)

[Go to the documentation of this file](ProfiledThrustVehicle_8hpp.md)


```C++

#pragma once

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/frames/definitions/dynamic_frames/tags.hpp>
#include <astro/frames/definitions/primary_frame.hpp>
#include <astro/platforms/vehicles/Spacecraft.hpp>
#include <astro/platforms/vehicles/ThrustProfile.hpp>

namespace astrea {
namespace astro {

class ProfiledThrustVehicle : public Spacecraft {
  public:
    ProfiledThrustVehicle() = default;

    ProfiledThrustVehicle(const Spacecraft& spacecraft, const ThrustProfile& thrustProfile);

    Perturbation get_control_authority(const State& state) const;

    const ThrustProfile& get_thrust_profile() const { return _thrustProfile; }

  private:
    ThrustProfile _thrustProfile; 
};

} // namespace astro
} // namespace astrea
```



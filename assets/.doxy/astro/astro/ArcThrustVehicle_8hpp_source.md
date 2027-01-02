

# File ArcThrustVehicle.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**platforms**](dir_2552b27872b33d254ad75ac21654b66a.md) **>** [**vehicles**](dir_6209fec1d31cfd277683fcd634983a45.md) **>** [**ArcThrustVehicle.hpp**](ArcThrustVehicle_8hpp.md)

[Go to the documentation of this file](ArcThrustVehicle_8hpp.md)


```C++

#pragma once

#include <vector>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/frames/definitions/dynamic_frames/tags.hpp>
#include <astro/platforms/vehicles/Spacecraft.hpp>
#include <astro/types/enums.hpp>

namespace astrea {
namespace astro {

enum class ArcCentre : EnumType {
    ASCENDING_NODE,  
    NORTH_ANTINODE,  
    DESCENDING_NODE, 
    SOUTH_ANTINODE,  
    PERIGEE,         
    APOGEE           
};

struct ThrustArc {
    ArcCentre centre;                          
    Angle halfWidth;                           
    Acceleration acceleration;                 
    Direction<frames::dynamic::ric> direction; 
};

class ArcThrustVehicle : public Spacecraft {
  public:
    ArcThrustVehicle() = default;

    ArcThrustVehicle(const Spacecraft& spacecraft, std::vector<ThrustArc> arcs);

    Perturbation get_control_authority(const State& state) const;

    const std::vector<ThrustArc>& get_arcs() const { return _arcs; }

  private:
    std::vector<ThrustArc> _arcs; 
};

} // namespace astro
} // namespace astrea
```



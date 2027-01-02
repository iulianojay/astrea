

# File ThrustProfile.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**platforms**](dir_2552b27872b33d254ad75ac21654b66a.md) **>** [**vehicles**](dir_6209fec1d31cfd277683fcd634983a45.md) **>** [**ThrustProfile.hpp**](ThrustProfile_8hpp.md)

[Go to the documentation of this file](ThrustProfile_8hpp.md)


```C++

#pragma once

#include <optional>
#include <vector>

#include <units/units.hpp>

#include <astro/frames/definitions/dynamic_frames/tags.hpp>
#include <astro/frames/definitions/primary_frame.hpp>
#include <astro/time/Date.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

struct ThrustInterval {
    Date start;                                
    Date end;                                  
    Acceleration acceleration;                 
    Direction<frames::dynamic::ric> direction; 
};

class ThrustProfile {
  public:
    ThrustProfile() = default;

    explicit ThrustProfile(std::vector<ThrustInterval> intervals);

    const std::vector<ThrustInterval>& get_intervals() const { return _intervals; }

    bool is_empty() const { return _intervals.empty(); }

    std::optional<ThrustInterval> find_interval_at_epoch(const Date& epoch) const;

    AccelerationVector<frames::dynamic::ric> get_acceleration_at_epoch(const Date& epoch) const;

    Velocity get_total_delta_v() const;

  private:
    std::vector<ThrustInterval> _intervals; 
};

} // namespace astro
} // namespace astrea
```



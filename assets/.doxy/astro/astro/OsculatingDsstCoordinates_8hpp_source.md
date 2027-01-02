

# File OsculatingDsstCoordinates.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**orbital\_elements**](dir_6eb62f1e639545772a8b9a71f7b1d0b7.md) **>** [**OsculatingDsstCoordinates.hpp**](OsculatingDsstCoordinates_8hpp.md)

[Go to the documentation of this file](OsculatingDsstCoordinates_8hpp.md)


```C++

#pragma once

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/state/orbital_elements/Cartesian.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_>
class OsculatingDsstCoordinates {
  public:
    static constexpr auto frame = _frame_; 

    OsculatingDsstCoordinates(const Distance& semimajor, const Unitless& h, const Unitless& k, const Unitless& p, const Unitless& q, const Angle& meanLongitude) :
        _semimajor(semimajor),
        _h(h),
        _k(k),
        _p(p),
        _q(q),
        _meanLongitude(meanLongitude)
    {
    }

    OsculatingDsstCoordinates(const Cartesian<_frame_>& cartesian, const GravParam& mu);

    const Distance& get_semimajor() const { return _semimajor; }

    const Unitless& get_h() const { return _h; }

    const Unitless& get_k() const { return _k; }

    const Unitless& get_p() const { return _p; }

    const Unitless& get_q() const { return _q; }

    const Angle& get_mean_longitude() const { return _meanLongitude; }

  private:
    Distance _semimajor;  
    Unitless _h;          
    Unitless _k;          
    Unitless _p;          
    Unitless _q;          
    Angle _meanLongitude; 
};

} // namespace astro
} // namespace astrea

#include <astro/state/orbital_elements/OsculatingDsstCoordinates.ipp>
```



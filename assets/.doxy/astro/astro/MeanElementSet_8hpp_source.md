

# File MeanElementSet.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**MeanElementSet.hpp**](MeanElementSet_8hpp.md)

[Go to the documentation of this file](MeanElementSet_8hpp.md)


```C++

#pragma once

#include <iosfwd>

#include <units/units.hpp>

#include <astro/frames.hpp>
#include <astro/state/mean_elements/MeanDsstEquinoctial.hpp>
#include <astro/time/Date.hpp>
#include <astro/types/enums.hpp>

namespace astrea {
namespace astro {

template <class Derived, class Value, class Rate>
class RungeKuttaIntegrator;

class MeanElementSetPartial;

using AveragedElements = MeanDsstEquinoctial<frames::primary, MeanElementTheory::DSST>;

class MeanElementSet {

    friend class MeanElementSetPartial;
    template <class Derived, class Value, class Rate>
    friend class RungeKuttaIntegrator;
    friend std::ostream& operator<<(std::ostream& os, const MeanElementSet& set);

  public:
    MeanElementSet() = default;

    MeanElementSet(const AveragedElements& elements, const Date& epoch);

    const AveragedElements& get_elements() const { return _elements; }

    const Date& get_epoch() const { return _epoch; }

    void set_epoch(const Date& epoch) { _epoch = epoch; }

  private:
    AveragedElements _elements; 
    Date _epoch;                

    MeanElementSet operator+(const MeanElementSet& other) const;

    MeanElementSet& operator+=(const MeanElementSet& other);

    MeanElementSet operator*(const Unitless& scalar) const;

    MeanElementSetPartial operator/(const Time& time) const;
};

class MeanElementSetPartial {

    friend class MeanElementSet;
    template <class Derived, class Value, class Rate>
    friend class RungeKuttaIntegrator;

  public:
    MeanElementSetPartial() = default;

    MeanElementSetPartial(
        const Velocity& semimajorRate,
        const UnitlessPerTime& hRate,
        const UnitlessPerTime& kRate,
        const UnitlessPerTime& pRate,
        const UnitlessPerTime& qRate,
        const AngularVelocity& meanLongitudeRate
    );

    const Velocity& get_semimajor_rate() const { return _semimajorRate; }

    const UnitlessPerTime& get_h_rate() const { return _hRate; }

    const UnitlessPerTime& get_k_rate() const { return _kRate; }

    const UnitlessPerTime& get_p_rate() const { return _pRate; }

    const UnitlessPerTime& get_q_rate() const { return _qRate; }

    const AngularVelocity& get_mean_longitude_rate() const { return _meanLongitudeRate; }

    MeanElementSetPartial operator+(const MeanElementSetPartial& other) const;

    MeanElementSetPartial operator*(const Unitless& scalar) const;

  private:
    Velocity _semimajorRate            = Velocity::zero();        
    UnitlessPerTime _hRate             = UnitlessPerTime::zero(); 
    UnitlessPerTime _kRate             = UnitlessPerTime::zero(); 
    UnitlessPerTime _pRate             = UnitlessPerTime::zero(); 
    UnitlessPerTime _qRate             = UnitlessPerTime::zero(); 
    AngularVelocity _meanLongitudeRate = AngularVelocity::zero(); 

    MeanElementSet operator*(const Time& time) const;
};

std::ostream& operator<<(std::ostream& os, const MeanElementSet& set);

} // namespace astro
} // namespace astrea
```



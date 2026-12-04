

# File Keplerian.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**state**](dir_cf1a4d8122645f8636e977da512a043c.md) **>** [**orbital\_elements**](dir_6eb62f1e639545772a8b9a71f7b1d0b7.md) **>** [**Keplerian.hpp**](Keplerian_8hpp.md)

[Go to the documentation of this file](Keplerian_8hpp.md)


```C++

#pragma once

#include <iosfwd>

#include <mp-units/math.h>
#include <mp-units/systems/si.h>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/state/framework/OrbitalElementsInterface.hpp>
#include <astro/state/mean_elements/mean_element_utilities.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

template <IsFrame auto _frame_>
class Keplerian : public OrbitalElementsInterface<Keplerian<_frame_>, Distance, Unitless, Angle, Angle, Angle, Angle> {

    using BaseType = OrbitalElementsInterface<Keplerian<_frame_>, Distance, Unitless, Angle, Angle, Angle, Angle>;

    template <IsFrame auto frame>
    friend std::ostream& operator<<(std::ostream&, Keplerian<frame> const&);

  public:
    static constexpr auto frame = _frame_; 

    template <IsFrame auto F>
    using Self = Keplerian<F>; // For introspection
    using BaseType::BaseType;  // Inherit constructors from the base class
    using BaseType::operator=; // Inherit assignment operator from the base class

    Keplerian() = default;

    Keplerian(const Keplerian<_frame_>& other, const GravParam& mu) :
        BaseType(other._elements)
    {
    }

    Keplerian(const Cartesian<_frame_>& elements, const GravParam& mu);

    Keplerian(const Equinoctial<_frame_>& elements, const GravParam& mu);

    template <MeanElementTheory theory>
        requires(has_osculating_conversion(theory))
    Keplerian(const MeanKeplerian<_frame_, theory>& mean, const GravParam& mu);

    ~Keplerian() = default;

    void set_semimajor(const Distance& semimajor) { get_semimajor() = semimajor; }

    void set_eccentricity(const Unitless& eccentricity) { get_eccentricity() = eccentricity; }

    void set_inclination(const Angle& inclination) { get_inclination() = inclination; }

    void set_right_ascension(const Angle& rightAscension) { get_right_ascension() = rightAscension; }

    void set_argument_of_perigee(const Angle& argPerigee) { get_argument_of_perigee() = argPerigee; }

    void set_true_anomaly(const Angle& trueAnomaly) { get_true_anomaly() = trueAnomaly; }

    Distance& get_semimajor() { return this->template get<0>(); }

    Unitless& get_eccentricity() { return this->template get<1>(); }

    Angle& get_inclination() { return this->template get<2>(); }

    Angle& get_right_ascension() { return this->template get<3>(); }

    Angle& get_argument_of_perigee() { return this->template get<4>(); }

    Angle& get_true_anomaly() { return this->template get<5>(); }

    const Distance& get_semimajor() const { return this->template get<0>(); }

    const Unitless& get_eccentricity() const { return this->template get<1>(); }

    const Angle& get_inclination() const { return this->template get<2>(); }

    const Angle& get_right_ascension() const { return this->template get<3>(); }

    const Angle& get_argument_of_perigee() const { return this->template get<4>(); }

    const Angle& get_true_anomaly() const { return this->template get<5>(); }

    Angle get_mean_anomaly() const;

    MeanMotion get_mean_motion(const GravParam& mu) const;

    Time get_orbital_period(const GravParam& mu) const;

    SpecificAngularMomentum get_specific_angular_momentum(const GravParam& mu) const;

    template <IsFrame auto target_frame>
    Keplerian<target_frame> in_frame(const Date& epoch, const GravParam& mu) const
    {
        if constexpr (equivalent(frame, target_frame)) { return *this; }

        const Cartesian<frame> cartInThisFrame(*this, mu);
        const Cartesian<target_frame> cartInTargetFrame = cartInThisFrame.template in_frame<target_frame>(epoch);
        return Keplerian<target_frame>(cartInTargetFrame, mu);
    }

    Keplerian interpolate(const Time& thisTime, const Time& otherTime, const Keplerian& other, const Time& targetTime) const;

  private:
    void wrap_angles();

    Angle interpolate_angle(const std::array<Time, 2>& times, const std::array<Angle, 2>& angles, const Time& targetTime) const;
};

template <IsFrame auto _frame_>
class KeplerianPartial
    : public OrbitalElementsInterface<KeplerianPartial<_frame_>, Velocity, UnitlessPerTime, AngularVelocity, AngularVelocity, AngularVelocity, AngularVelocity> {

    using BaseType =
        OrbitalElementsInterface<KeplerianPartial<_frame_>, Velocity, UnitlessPerTime, AngularVelocity, AngularVelocity, AngularVelocity, AngularVelocity>;

    template <IsFrame auto frame>
    friend std::ostream& operator<<(std::ostream&, KeplerianPartial<frame> const&);

  public:
    static constexpr auto frame = _frame_; 
    using BaseType::BaseType;

    KeplerianPartial() = default;
};

} // namespace astro
} // namespace astrea

#include <astro/state/orbital_elements/Keplerian.ipp>
```



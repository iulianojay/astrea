

# File NumericallyAveragedEquationsOfMotion.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**propagation**](dir_55ae0edd352c6621ebfa1115f28a0fff.md) **>** [**equations\_of\_motion**](dir_0a1395a4617b025941a2198784f446c5.md) **>** [**NumericallyAveragedEquationsOfMotion.hpp**](NumericallyAveragedEquationsOfMotion_8hpp.md)

[Go to the documentation of this file](NumericallyAveragedEquationsOfMotion_8hpp.md)


```C++

#pragma once

#include <cstddef>
#include <memory>

#include <units/units.hpp>

#include <astro/propagation/equations_of_motion/AveragedEquationsOfMotion.hpp>
#include <astro/propagation/force_models/ForceModel.hpp>
#include <astro/systems/celestial_body_utilities.hpp>

namespace astrea {
namespace astro {

class NumericallyAveragedEquationsOfMotion : public AveragedEquationsOfMotion {
  public:
    explicit NumericallyAveragedEquationsOfMotion(
        const ForceModel& forces     = {},
        std::size_t quadraturePoints = 64,
        const GravParam& mu          = get_mu<frames::primary.origin>()
    );

    MeanElementSetPartial compute_rates(const MeanElementSet& set, const Vehicle& vehicle) const override;

    std::unique_ptr<AveragedEquationsOfMotion> clone() const override
    {
        return std::make_unique<NumericallyAveragedEquationsOfMotion>(*this);
    }

  private:
    MeanElementSetPartial average_forces(const MeanElementSet& set, const Vehicle& vehicle) const;

    MeanElementSetPartial average_thrust(const MeanElementSet& set, const Vehicle& vehicle) const;

    ForceModel _forces;            
    std::size_t _quadraturePoints; 
    GravParam _mu;                 
};

} // namespace astro
} // namespace astrea
```



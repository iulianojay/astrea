

# File MeanElementIntegrator.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**propagation**](dir_55ae0edd352c6621ebfa1115f28a0fff.md) **>** [**numerical**](dir_89452d20321c19f5539a283cd906a79c.md) **>** [**MeanElementIntegrator.hpp**](MeanElementIntegrator_8hpp.md)

[Go to the documentation of this file](MeanElementIntegrator_8hpp.md)


```C++

#pragma once

#include <memory>
#include <vector>

#include <units/units.hpp>

#include <astro/platforms/Vehicle.hpp>
#include <astro/propagation/equations_of_motion/AveragedEquationsOfMotion.hpp>
#include <astro/propagation/numerical/RungeKuttaIntegrator.hpp>
#include <astro/state/MeanElementHistory.hpp>
#include <astro/state/MeanElementSet.hpp>

namespace astrea {
namespace astro {

class MeanElementIntegrator : public RungeKuttaIntegrator<MeanElementIntegrator, MeanElementSet, MeanElementSetPartial> {

    friend class RungeKuttaIntegrator<MeanElementIntegrator, MeanElementSet, MeanElementSetPartial>;

  public:
    MeanElementIntegrator();

    explicit MeanElementIntegrator(const IntegratorSettings& settings);

    MeanElementIntegrator(const MeanElementIntegrator& other);

    MeanElementIntegrator(MeanElementIntegrator&& other) noexcept = default;

    MeanElementIntegrator& operator=(const MeanElementIntegrator& other);

    MeanElementIntegrator& operator=(MeanElementIntegrator&& other) noexcept = default;

    ~MeanElementIntegrator() = default;

    template <typename T>
        requires(std::derived_from<T, AveragedEquationsOfMotion>)
    void set_equations_of_motion(const T& eom)
    {
        _eom = std::make_unique<T>(eom);
    }

    MeanElementHistory propagate(const MeanElementSet& set0, const Time& propTime, Vehicle vehicle);

    MeanElementHistory propagate(const MeanElementSet& set0, const Date& endEpoch, Vehicle vehicle);

    MeanElementSet propagate_no_storage(const MeanElementSet& set0, const Time& propTime, Vehicle vehicle);

  private:
    std::unique_ptr<AveragedEquationsOfMotion> _eom; 
    bool _store = true;                              
    MeanElementHistory _history;                     

    MeanElementHistory propagate_impl(const MeanElementSet& set0, const Time& propTime, Vehicle& vehicle);

    MeanElementSetPartial evaluate_rate(const Time& time, const MeanElementSet& set, Vehicle& vehicle);

    Unitless compute_max_error(const MeanElementSet& setNew, const MeanElementSet& setError) const;

    bool is_valid(const Time& time, const MeanElementSet& set) const;

    StepEventOutcome check_events(Time&, MeanElementSet&, Vehicle&)
    {
        return { .isTerminal = false, .eventTriggered = false };
    }

    void on_step(const Time& time, const MeanElementSet& set, const Vehicle& vehicle, bool isForward);

    void record(const MeanElementSet& set, bool isForward);
};

} // namespace astro
} // namespace astrea
```





# File Integrator.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**propagation**](dir_55ae0edd352c6621ebfa1115f28a0fff.md) **>** [**numerical**](dir_89452d20321c19f5539a283cd906a79c.md) **>** [**Integrator.hpp**](Integrator_8hpp.md)

[Go to the documentation of this file](Integrator_8hpp.md)


```C++

#pragma once

#include <optional>
#include <vector>

#include <units/units.hpp>

#include <astro/astro.fwd.hpp>
#include <astro/propagation/equations_of_motion/EquationsOfMotion.hpp>
#include <astro/propagation/event_detection/EventDetector.hpp>
#include <astro/propagation/event_detection/Schedule.hpp>
#include <astro/propagation/numerical/RungeKuttaIntegrator.hpp>
#include <astro/propagation/numerical/StepWatcher.hpp>
#include <astro/state/State.hpp>
#include <astro/state/StateHistory.hpp>
#include <astro/time/Interval.hpp>
#include <astro/types/typedefs.hpp>

namespace astrea {
namespace astro {

class Integrator : public RungeKuttaIntegrator<Integrator, State, StatePartial> {

    friend class RungeKuttaIntegrator<Integrator, State, StatePartial>;

  public:
    Integrator() = default;

    Integrator(const IntegratorSettings& settings) :
        RungeKuttaIntegrator(settings),
        _propagateStm(settings.propagateStm)
    {
    }

    ~Integrator() = default;

    Integrator(const Integrator& other);

    Integrator(Integrator&& other) noexcept;

    Integrator& operator=(const Integrator& other);

    Integrator& operator=(Integrator&& other);

    StateHistory propagate(const State& state0, const Time& propTime, Vehicle vehicle);

    StateHistory propagate(const State& state0, const Date& endEpoch, Vehicle vehicle);

    State propagate_no_storage(const State& state0, const Time& propTime, Vehicle vehicle);

    State propagate_no_storage(const State& state0, const Date& endEpoch, Vehicle vehicle);

    void set_schedule(const Schedule& schedule);

    void clear();

    void add_event(const Event& event);

    void add_events(const std::vector<Event>& events);

    void clear_events();

    template <typename T>
        requires(std::derived_from<T, EquationsOfMotion>)
    void set_equations_of_motion(const T& eom)
    {
        _eom = std::make_unique<T>(eom);
    }

    void add_step_watcher(const StepWatcher& watcher);

    void clear_watchers();

  private:
    void copy_settings_from(const Integrator& other);

    bool _store = true;                      
    std::unique_ptr<EquationsOfMotion> _eom; 

    EventDetector _eventDetector;           
    Schedule _schedule;                     
    std::vector<StepWatcher> _stepWatchers; 

    bool _propagateStm = false; 

    StateHistory _history; 

    StateHistory propagate_impl(const State& state0, const Time& propTime, Vehicle vehicle);

    void setup();

    void record(const State& state, bool isForward);

    StatePartial evaluate_rate(const Time& time, const State& state, Vehicle& vehicle);

    Unitless compute_max_error(const State& stateNew, const State& stateError) const;

    bool is_valid(const Time& time, const State& state) const;

    StepEventOutcome check_events(Time& time, State& state, Vehicle& vehicle);

    void on_step(const Time& time, const State& state, const Vehicle& vehicle, bool isForward);
};

} // namespace astro
} // namespace astrea
```



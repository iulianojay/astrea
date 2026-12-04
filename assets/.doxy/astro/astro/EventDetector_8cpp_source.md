

# File EventDetector.cpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**propagation**](dir_55ae0edd352c6621ebfa1115f28a0fff.md) **>** [**event\_detection**](dir_283e5a6c8e70b5075f630fb83b6454d7.md) **>** [**EventDetector.cpp**](EventDetector_8cpp.md)

[Go to the documentation of this file](EventDetector_8cpp.md)


```C++
/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2025-2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <astro/propagation/event_detection/EventDetector.hpp>

#include <mp-units/math.h>

using namespace mp_units;
using mp_units::si::unit_symbols::s;

namespace astrea {
namespace astro {

EventDetector::EventDetector(const std::vector<Event>& events) { add_events(events); }

void EventDetector::add_event(const Event& event)
{
    _eventTrackers.push_back({ .id = static_cast<uint8_t>(_eventTrackers.size()), .event = event, .firstMeasurement = true });
}

void EventDetector::add_events(const std::vector<Event>& events)
{
    _eventTrackers.resize(events.size());
    for (std::size_t ii = 0; ii < events.size(); ++ii) {
        _eventTrackers[ii].id               = static_cast<uint8_t>(ii);
        _eventTrackers[ii].event            = events[ii];
        _eventTrackers[ii].firstMeasurement = true;
    }
}

void EventDetector::clear_events() { _eventTrackers.clear(); }

std::vector<Event> EventDetector::get_events() const
{
    std::vector<Event> events;
    for (const auto& tracker : _eventTrackers) {
        events.push_back(tracker.event);
    }
    return events;
}

gtl::btree_map<std::string, std::vector<Date>> EventDetector::get_event_times(const Date& epoch) const
{
    gtl::btree_map<std::string, std::vector<Date>> eventTimes;
    for (const auto& tracker : _eventTrackers) {
        std::vector<Date> dates;
        for (const auto& time : tracker.detectionTimes) {
            dates.push_back(epoch + time);
        }
        eventTimes[tracker.event.get_name()] = dates;
    }
    return eventTimes;
}

EventDetectionResult EventDetector::detect_and_trigger_events(Time& time, State& state, Vehicle& vehicle)
{

    // for (auto& tracker : _eventTrackers) {
    //     // If the event was triggered in the last step, skip it for this step
    //     std::cout << "ID: " << static_cast<int>(tracker.id) << std::endl;
    //     std::cout << "Event: " << tracker.event.get_name() << std::endl;
    //     std::cout << "First Measurement: " << tracker.firstMeasurement << std::endl;
    //     std::cout << "Previous Time: " << tracker.previousTime << std::endl;
    //     std::cout << "Previous Value: " << tracker.previousValue << std::endl;
    //     std::cout << "Previous State: " << tracker.previousState << std::endl;
    //     for (const auto& time : tracker.detectionTimes) {
    //         std::cout << "Detection Time: " << time << std::endl;
    //     }
    // }

    // Check for events since last time step
    auto detectedEventIds = detect_events(time, state, vehicle);

    // If no events were detected, exit
    if (detectedEventIds.empty()) { return { .isTerminal = false, .eventTriggered = false }; }

    // Sort by latest event detection time
    std::sort(detectedEventIds.begin(), detectedEventIds.end(), [&](const uint8_t a, const uint8_t b) {
        return _eventTrackers[a].previousTime < _eventTrackers[b].previousTime;
    });

    // Trigger the earliest event
    for (auto& idx : detectedEventIds) {
        // Note: ID is just the index right now
        EventTracker& tracker = _eventTrackers[idx];
        const Event& event    = tracker.event;

        // Store trigger time here -> We only want them stored if there's no event triggering by other events before this one
        tracker.detectionTimes.insert(tracker.previousTime);

        // If the event is terminal, exit, never trigger
        if (event.is_terminal()) { return { .isTerminal = true, .eventTriggered = false }; }

        // Trigger only the first event with a trigger action and return to the propagation loop to check for events again
        // TODO: This may end up with a lot of sluggish re-integration over the same times. Need to study and see if it's a
        // practical concern
        if (event.has_trigger_action()) {
            // implicit function sets event crossing time/state to previousTime/previousState
            // we overwrite the time/state to the previous time/state so that the trigger action is applied at the event crossing time/state
            time  = tracker.previousTime;
            state = tracker.previousState;
            event.trigger_action(time, state, vehicle);

            // Now we need to overwrite all the previous times and states for all trackers to the current time and state
            // in case this event trigger action changed the state or the vehicle in a way that would affect the other events
            for (auto& otherTracker : _eventTrackers) {
                if (otherTracker.id == idx) { continue; }
                otherTracker.previousTime  = time;
                otherTracker.previousState = state;
                otherTracker.previousValue = otherTracker.event.measure_event(time, state, vehicle);
            }
            break;
        }
    }
    return { .isTerminal = false, .eventTriggered = true };
}

std::vector<uint8_t> EventDetector::detect_events(const Time& time, const State& state, const Vehicle& vehicle)
{
    std::vector<uint8_t> detectedEventIds;
    for (auto& tracker : _eventTrackers) {
        const Event& event = tracker.event;

        // Measure event
        const Unitless value = event.measure_event(time, state, vehicle);

        // Test for a zero-crossing
        const bool eventDetected = detect_zero_crossing(time, value, tracker);

        if (eventDetected && value != 0.0) {
            // Find exact event time using bisection method
            auto [eventTime, eventState] = find_zero_crossing_time(time, tracker, state, vehicle);

            // Store the event detection time and state
            detectedEventIds.push_back(tracker.id);

            tracker.previousTime  = eventTime;
            tracker.previousState = eventState;
            tracker.previousValue = 0.0;
        }
        else {
            // Update the event tracker with the latest time and vehicle data
            tracker.previousTime  = time;
            tracker.previousState = state;
            tracker.previousValue = value;
        }
    }
    return detectedEventIds;
}

bool EventDetector::detect_zero_crossing(const Time& time, const Unitless& value, EventTracker& tracker) const
{
    // Setup
    const EventDirection direction = tracker.event.get_event_direction();
    const bool catchRising         = (direction == EventDirection::RISING || direction == EventDirection::ANY);
    const bool catchFalling        = (direction == EventDirection::FALLING || direction == EventDirection::ANY);

    // Have to ignore first measurement to avoid sign assumptions
    if (tracker.firstMeasurement) {
        tracker.firstMeasurement = false;
        return false;
    }
    else if (tracker.previousValue == 0.0) {
        if (value != 0.0) { // Previous time was an exact event time and this one isn't -> Not a crossing
            return false;
        }
        else { // Previous time was an exact event time and so is this one -> Assume it's a valid crossing
            return true;
        }
    }
    else {
        // Check for zero crossing
        if ((catchFalling && tracker.previousValue > 0.0 && value <= 0.0) ||
            (catchRising && tracker.previousValue < 0.0 && value >= 0.0)) {
            return true;
        }
    }
    return false;
}

std::tuple<Time, State>
    EventDetector::find_zero_crossing_time(const Time& time, const EventTracker& tracker, const State& state, const Vehicle& vehicle) const
{
    // Settings. Hard coding is fine
    static const Time ZERO_CROSSING_TOL      = 1.0 * s; 
    static const unsigned MAX_BISECTION_ITER = 100;     

    // Setup
    const Event& event             = tracker.event;
    const State& previousState     = tracker.previousState;
    const Time previousTime        = tracker.previousTime;
    const EventDirection direction = event.get_event_direction();
    const bool catchRising         = (direction == EventDirection::RISING || direction == EventDirection::ANY);
    const bool catchFalling        = (direction == EventDirection::FALLING || direction == EventDirection::ANY);

    // Bisection method to find the zero-crossing time
    Time lowerBound = previousTime;
    Time upperBound = time;
    unsigned iter   = 0;
    while (upperBound - lowerBound > ZERO_CROSSING_TOL && iter < MAX_BISECTION_ITER) {
        const Time midPoint = (lowerBound + upperBound) / 2.0;

        // Interpolate state at midPoint - this should be valid since the integrator is only stepping between states if
        // they're valid to linearize under whatever stepping scheme. It won't be perfect, but it's miles better than
        // iterating directly with the integrator steppers (which would be a nightmare to implement and would be very slow).
        const State midState = previousState.interpolate(previousTime, time, state, midPoint);

        // Measure event at midPoint
        const Unitless midValue = event.measure_event(midPoint, midState, vehicle);
        if (midValue == 0.0) {
            // Round to the nearest second to avoid re-detecting the same event multiple times
            return { midPoint, midState }; // Exact zero found
        }
        else if ((catchRising && midValue < 0.0) || (catchFalling && midValue > 0.0)) {
            lowerBound = midPoint; // Zero is in the upper half
        }
        else {
            upperBound = midPoint; // Zero is in the lower half
        }
        ++iter;
    }

    if (iter >= MAX_BISECTION_ITER) {
        std::cerr << "Warning: Maximum bisection iterations reached while finding zero-crossing time of "
                  << event.get_name() << ". Returning midpoint as best estimate.\n";
    }

    // Round to the nearest second to avoid re-detecting the same event multiple times
    const Time bestEstimate = (lowerBound + upperBound) / 2.0;
    const State bestState   = previousState.interpolate(previousTime, time, state, bestEstimate);
    return { bestEstimate, bestState }; // Return midpoint as the best estimate of the zero-crossing time
}

} // namespace astro
} // namespace astrea
```



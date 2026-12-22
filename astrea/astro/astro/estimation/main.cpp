#include <random>

#include <mp-units/random.h>
#include <mp-units/systems/si.h>

#include <astro/astro.hpp>
#include <tests/utilities/orbit_presets.hpp>
#include <units/units.hpp>

using namespace astrea;
using namespace astrea::astro;
using namespace mp_units;
using namespace mp_units::si;
using namespace mp_units::si::unit_symbols;

int main()
{
    // Configuration
    const Time timestep = 10.0 * s;
    const Time propTime = 1.0 * min;

    // Build initial state
    const auto mu  = get_mu<planets::Earth>();
    const auto leo = make_orbit_preset<Cartesian<frames::earth::icrf>>(OrbitPreset::LEO, mu);
    const Date epoch("2024-01-01 00:00:00.000");
    const auto covariance = CartesianCovariance<frames::earth::icrf>::from_diagonal(
        1.0 * pow<2>(m), 1.0 * pow<2>(m), 1.0 * pow<2>(m), 1.0 * pow<2>(m / s), 1.0 * pow<2>(m / s), 1.0 * pow<2>(m / s)
    );
    State state0(leo, epoch);
    state0.set_covariance(covariance);

    // Build spacecraft
    Spacecraft spacecraft(
        { .mass                      = 1000.0 * kg,
          .coefficientOfDrag         = 2.2 * one,
          .coefficientOfLift         = 0.3 * one,
          .coefficientOfReflectivity = 0.3 * one,
          .ramArea                   = 10.0 * pow<2>(m),
          .solarArea                 = 20.0 * pow<2>(m),
          .liftArea                  = 5.0 * pow<2>(m) }
    );
    Vehicle vehicle(spacecraft);


    // Build equations of motion
    ForceModel forces;
    forces.add<OblatenessForce, planets::Earth, 20, 20>();
    forces.add<AtmosphericForce, planets::Earth>();
    forces.add<SolarRadiationPressure>();
    forces.add<NBodyForce, moons::Moon, star::Sun>();

    EquinoctialVop eoms(forces);

    // Build propagator
    Integrator propagator;
    propagator.set_equations_of_motion(eoms);
    propagator.switch_fixed_timestep(true, timestep);

    // Propagate once as a baseline for random state data
    const auto referenceHistory = propagator.propagate(state0, propTime, vehicle);

    // Make some random state data to simulate GPS output
    std::random_device rd;
    std::default_random_engine rng(rd());
    mp_units::utility::uniform_real_distribution<Distance> inTrackDist(-100.0 * m, 100.0 * m);
    mp_units::utility::uniform_real_distribution<Distance> crossTrackDist(-10.0 * m, 10.0 * m);
    mp_units::utility::uniform_real_distribution<Distance> radialDist(-10.0 * m, 10.0 * m);

    StateHistory measurements;
    for (Time t = 0.0 * s; t < propTime; t += timestep) {
        // Just add some random RIC offsets to the reference state to simulate GPS measurements
        const auto date = epoch + t;
        const auto ref  = referenceHistory.get_state_at(date).in_element_set<Cartesian<frames::earth::icrf>>();

        const auto ricFrame = frames::dynamic::ric.instantaneous(ref.get_position(), ref.get_velocity());
        const RadiusVector<frames::dynamic::ric> randomOffset{ radialDist(rng), inTrackDist(rng), crossTrackDist(rng) };
        const auto offsetInertial = ricFrame.rotate_out_of_this_frame(randomOffset, date);

        const auto refWithOffset = ref + offsetInertial;
        measurements.fast_append(State(refWithOffset, date));
    }

    // Refine?
    State state = state0;
    for (std::size_t ii = 0; ii < 10; ++ii) {
        // Propagate
        const auto stateHistory = propagator.propagate(state, propTime, vehicle);

        // Update state for next iteration
        state = stateHistory.last();
    }
}
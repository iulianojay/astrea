#include "astro/state/StateHistory.hpp"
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
    const auto covariance0 = CartesianCovariance<frames::earth::icrf>::from_diagonal(
        1.0 * pow<2>(m), 1.0 * pow<2>(m), 1.0 * pow<2>(m), 1.0 * pow<2>(m / s), 1.0 * pow<2>(m / s), 1.0 * pow<2>(m / s)
    );
    State state0(leo, epoch);
    state0.set_covariance(covariance0);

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

    CowellsMethod eoms(forces);

    // Build propagator
    Integrator propagator;
    propagator.set_equations_of_motion(eoms);
    propagator.switch_fixed_timestep(true, timestep);

    // Propagate once as a baseline for random state data
    std::cout << "Propagating reference state... ";
    const auto referenceHistory = propagator.propagate(state0, propTime, vehicle);
    std::cout << "Reference state propagated." << std::endl;

    // Add some random RIC offsets to the reference state to simulate GPS measurements
    std::cout << "Building measurements... ";
    std::random_device rd;
    std::default_random_engine rng(rd());
    mp_units::utility::uniform_real_distribution<Distance> inTrackDist(-100.0 * m, 100.0 * m);
    mp_units::utility::uniform_real_distribution<Distance> crossTrackDist(-10.0 * m, 10.0 * m);
    mp_units::utility::uniform_real_distribution<Distance> radialDist(-10.0 * m, 10.0 * m);

    StateHistory measurements;
    for (Time t = 0.0 * s; t < propTime; t += timestep) {
        const auto date = epoch + t;
        const auto ref  = referenceHistory.get_state_at(date).in_element_set<Cartesian<frames::earth::icrf>>();

        const auto ricFrame = frames::dynamic::ric.instantaneous(ref.get_position(), ref.get_velocity());
        const RadiusVector<frames::dynamic::ric> randomOffset{ radialDist(rng), inTrackDist(rng), crossTrackDist(rng) };
        const auto offsetInertial = ricFrame.rotate_out_of_this_frame(randomOffset, date);

        const auto refWithOffset = ref + offsetInertial;
        measurements.fast_append(State(refWithOffset, date));
    }
    std::cout << "Measurements built." << std::endl;

    // Refine?
    std::cout << "Refining state...? ";
    StateHistory refinedHistory;
    const auto measurementCovariance = covariance0; // whatever
    for (Time t = 0.0 * s; t < propTime; t += timestep) {
        const auto date = epoch + t;
        // Get the propagated and measured states
        const auto propagatedState  = referenceHistory.get_state_at(date);
        const auto propagatedPosVel = propagatedState.in_element_set<Cartesian<frames::earth::icrf>>();
        const auto propagatedCovariance =
            std::get<CartesianCovariance<frames::earth::icrf>>(propagatedState.get_covariance().value().extract());

        const auto measuredState  = measurements.get_state_at(date);
        const auto measuredPosVel = measuredState.in_element_set<Cartesian<frames::earth::icrf>>();

        // Compute the residual and covariance of the residual
        const auto residual = propagatedPosVel - measuredPosVel;
        const auto residualCovariance = propagatedCovariance + measurementCovariance; // should be H*P*H^T but H (jacobian) is I here

        // // Compute the Kalman gain
        // const auto kalmanGain = propagatedCovariance * residualCovariance.inverse(); // should be P*H*S^-1

        // // Update the state and covariance
        // const auto updatedPosVel = propagatedPosVel + kalmanGain * residual;

        // // Pk = (I − Kk*​Hk​)*Pk*​(I − Kk​*Hk​)^T + Kk*​Rk*​Kk^T​
        // //    = (I − Kk)*Pk*​(I − Kk​​)^T + Kk*​Rk*​Kk^T
        // const auto eye               = CartesianCovariance<frames::earth::icrf>::identity();
        // const auto updatedCovariance = (eye - kalmanGain) * propagatedCovariance * (eye - kalmanGain).transpose() +
        //                                kalmanGain * measurementCovariance * kalmanGain.transpose();

        // // Build the updated state
        // State updatedState(updatedPosVel, date);
        // updatedState.set_covariance(Covariance(updatedCovariance));
        // refinedHistory.fast_append(updatedState);
    }
}
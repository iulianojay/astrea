#include "astro/state/StateHistory.hpp"
#include <iostream>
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
        10000.0 * pow<2>(m), 10000.0 * pow<2>(m), 10000.0 * pow<2>(m), 0.01 * pow<2>(m / s), 0.01 * pow<2>(m / s), 0.01 * pow<2>(m / s)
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
    const auto measurementCovariance = CartesianCovariance<frames::earth::icrf>::from_diagonal(
        25.0 * pow<2>(m), 25.0 * pow<2>(m), 25.0 * pow<2>(m), 0.0025 * pow<2>(m / s), 0.0025 * pow<2>(m / s), 0.0025 * pow<2>(m / s)
    );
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

        // Downcast to element matrices
        const auto rCov   = residualCovariance.force_to_element_matrix();
        const auto pCov   = propagatedCovariance.force_to_element_matrix();
        const auto mCov   = measurementCovariance.force_to_element_matrix();
        const auto res    = residual.force_to_element_array();
        const auto posvel = propagatedPosVel.force_to_element_array();

        // std::cout << "Propagated Position/Velocity:\n" << posvel << std::endl;
        // std::cout << "Residual:\n" << res << std::endl;
        // std::cout << "Residual Covariance:\n" << rCov << std::endl;
        // std::cout << "Propagated Covariance:\n" << pCov << std::endl;
        // std::cout << "Measurement Covariance:\n" << mCov << std::endl;

        // Compute the Kalman gain
        const auto kalmanGain = pCov * rCov.inverse(); // should be P*H*S^-1

        // Update the state and covariance
        const auto updatedPosVel = posvel + kalmanGain * res;

        // std::cout << "Updated Position/Velocity:\n" << updatedPosVel << std::endl;

        // Pk = (I − Kk*​Hk​)*Pk*​(I − Kk​*Hk​)^T + Kk*​Rk*​Kk^T​
        //    = (I − Kk)*Pk*​(I − Kk​​)^T + Kk*​Rk*​Kk^T
        const auto eye = decltype(kalmanGain)::identity();
        const auto updatedCovariance =
            (eye - kalmanGain) * pCov * (eye - kalmanGain).transpose() + kalmanGain * mCov * kalmanGain.transpose();

        // std::cout << "Updated Covariance:\n" << updatedCovariance << std::endl;

        // Upcast
        const auto updatedPosVelUpcast     = Cartesian<frames::earth::icrf>(updatedPosVel);
        const auto updatedCovarianceUpcast = CartesianCovariance<frames::earth::icrf>(updatedCovariance);

        // Build the updated state
        State updatedState(updatedPosVelUpcast, date);
        updatedState.set_covariance(Covariance(updatedCovarianceUpcast));
        refinedHistory.fast_append(updatedState);
    }
    std::cout << "State refined." << std::endl;

    std::cout << "Comparison:" << std::endl;
    for (Time t = 0.0 * s; t < propTime; t += timestep) {
        const auto date      = epoch + t;
        const auto reference = referenceHistory.get_state_at(date).in_element_set<Cartesian<frames::earth::icrf>>();
        const auto measured  = measurements.get_state_at(date).in_element_set<Cartesian<frames::earth::icrf>>();
        const auto refined   = refinedHistory.get_state_at(date).in_element_set<Cartesian<frames::earth::icrf>>();

        std::cout << "Date: " << date << std::endl;
        std::cout << "Reference Position/Velocity: " << reference << std::endl;
        std::cout << "Measured Position/Velocity: " << measured << std::endl;
        std::cout << "Refined Position/Velocity: " << refined << std::endl << std::endl;
    }
}
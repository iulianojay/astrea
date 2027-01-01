#include "astro/state/StateHistory.hpp"
#include <iostream>
#include <random>
#include <stdexcept>
#include <variant>

#include <mp-units/random.h>
#include <mp-units/systems/si.h>

#include <astro/astro.hpp>
#include <astro/estimation/EstimatorDiagnostics.hpp>
#include <astro/estimation/estimators/ExtendedKalmanFilter.hpp>
#include <astro/estimation/estimators/KalmanFilter.hpp>
#include <astro/estimation/estimators/StateEstimator.hpp>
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
    const auto measurementCovariance = CartesianCovariance<frames::earth::icrf>::from_diagonal(
        25.0 * pow<2>(m), 25.0 * pow<2>(m), 25.0 * pow<2>(m), 0.0025 * pow<2>(m / s), 0.0025 * pow<2>(m / s), 0.0025 * pow<2>(m / s)
    );

    StateHistory measurements;
    for (Time t = 0.0 * s; t < propTime; t += timestep) {
        const auto date = epoch + t;
        const auto ref  = referenceHistory.get_state_at(date).in_element_set<Cartesian<frames::earth::icrf>>();

        const auto ricFrame = frames::dynamic::ric.instantaneous(ref.get_position(), ref.get_velocity());
        const RadiusVector<frames::dynamic::ric> randomOffset{ radialDist(rng), inTrackDist(rng), crossTrackDist(rng) };
        const auto offsetInertial = ricFrame.rotate_out_of_this_frame(randomOffset, date);

        const auto refWithOffset = ref + offsetInertial;
        State measurement(refWithOffset, date);
        measurement.set_covariance(Covariance(measurementCovariance));
        measurements.fast_append(measurement);
    }
    std::cout << "Measurements built." << std::endl;

    // Refine recursively with predict-update steps.
    std::cout << "Refining state...? ";
    StateEstimator estimator{ KalmanFilter{} };
    const StateHistory refinedHistory = estimator.estimate(state0, measurements, propagator, vehicle);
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

    const auto covariance_to_cartesian_matrix = [](const Covariance& covariance) {
        using CartesianCovT = CartesianCovariance<frames::earth::icrf>;
        const auto* cartCov = std::get_if<CartesianCovT>(&covariance.extract());
        if (cartCov == nullptr) {
            throw std::runtime_error("Expected Cartesian covariance in ICRF frame for NIS/NEES diagnostics.");
        }
        return cartCov->force_to_element_matrix();
    };

    const auto diagnostics = estimation::evaluate_estimator_output<Cartesian<frames::earth::icrf>>(
        state0, referenceHistory, measurements, refinedHistory, propagator, vehicle, covariance_to_cartesian_matrix
    );

    const auto stateDof = 6.0 * one;

    std::cout << "RMSE (vs reference):" << std::endl;
    std::cout << "Measured position RMSE [km]: " << diagnostics.measuredPositionRmse << std::endl;
    std::cout << "Refined position RMSE [km]:  " << diagnostics.estimatedPositionRmse << std::endl;
    std::cout << "Measured velocity RMSE [km/s]: " << diagnostics.measuredVelocityRmse << std::endl;
    std::cout << "Refined velocity RMSE [km/s]:  " << diagnostics.estimatedVelocityRmse << std::endl;

    std::cout << "\nConsistency diagnostics (6-state Cartesian):" << std::endl;
    std::cout << "Average NIS:  " << diagnostics.averageNis << " (expected near " << stateDof << ")" << std::endl;
    std::cout << "Average NEES: " << diagnostics.averageNees << " (expected near " << stateDof << ")" << std::endl;
}
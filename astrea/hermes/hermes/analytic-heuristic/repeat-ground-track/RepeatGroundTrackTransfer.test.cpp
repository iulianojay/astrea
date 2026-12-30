/*
 * The GNU Lesser General Public License (LGPL)
 *
 * Copyright (c) 2026 Jay Iuliano
 *
 * This file is part of Astrea.
 * Astrea is free software: you can redistribute it and/or modify it under the terms of the GNU Lesser General Public License
 * as published by the Free Software Foundation, either version 3 of the License, or (at your option) any later version.
 * Astrea is distributed in the hope that it will be useful, but WITHOUT ANY WARRANTY; without even the implied warranty
 * of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the GNU Lesser General Public License for more details. You should
 * have received a copy of the GNU General Public License along with Astrea. If not, see <https://www.gnu.org/licenses/>.
 */

#include <any>
#include <cmath>
#include <memory>
#include <numbers>

#include <gtest/gtest.h>

#include <mp-units/math.h>
#include <mp-units/systems/si/math.h>

#include <astro/astro.hpp>

#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackModel.hpp>
#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackPlan.hpp>
#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackSolver.hpp>
#include <hermes/analytic-heuristic/repeat-ground-track/RepeatGroundTrackTransfer.hpp>
#include <hermes/analytic-heuristic/repeat-ground-track/WaypointTargeting.hpp>
#include <hermes/analytic-heuristic/repeat-ground-track/scheduling.hpp>
#include <hermes/secular/SecularDrift.hpp>
#include <hermes/secular/node_crossings.hpp>
#include <hermes/transfer/TransferSolver.hpp>

using namespace astrea;
using namespace hermes;
using namespace hermes::repeat_ground_track;

using mp_units::one;
using mp_units::non_si::day;
using mp_units::si::unit_symbols::deg;
using mp_units::si::unit_symbols::km;
using mp_units::si::unit_symbols::m;
using mp_units::si::unit_symbols::min;
using mp_units::si::unit_symbols::rad;
using mp_units::si::unit_symbols::s;

namespace {

const Angle SSO_INCLINATION = 97.8 * deg;           //!< Roughly sun-synchronous for a 15 rev/day orbit
const Velocity DRAG_RATE    = -20.0 * m / day;      //!< A prescribed natural decay
const Acceleration THRUST   = 2.0e-5 * m / (s * s); //!< A small electric thruster on a small satellite

/**
 * @brief Build a J2 drift with a prescribed decay, shared so models can hold it
 *
 * @return std::shared_ptr<const secular::SecularDriftModel> The drift model
 */
std::shared_ptr<const secular::SecularDriftModel> build_drift()
{
    return std::make_shared<secular::J2SecularDrift>(DRAG_RATE);
}

/**
 * @brief Build a 15 rev / 1 day sun-synchronous repeat-ground-track model
 *
 * @return RepeatGroundTrackModel The model
 */
RepeatGroundTrackModel build_model()
{
    const auto drift             = build_drift();
    const Distance semimajorAxis = RepeatGroundTrackModel::find_repeat_semimajor_axis(*drift, SSO_INCLINATION, 15, 1);
    return RepeatGroundTrackModel(drift, { .semimajorAxis = semimajorAxis, .inclination = SSO_INCLINATION, .revolutions = 15 });
}

} // namespace

TEST(RepeatGroundTrackModelTest, RepeatOrbitClosesItsCycle)
{
    const secular::J2SecularDrift drift;
    const Distance semimajorAxis = RepeatGroundTrackModel::find_repeat_semimajor_axis(drift, SSO_INCLINATION, 15, 1);
    const secular::SecularRates rates  = drift.compute_rates(semimajorAxis, SSO_INCLINATION);
    const AngularVelocity rotationRate = astro::get_rotation_rate<astro::frames::primary.origin>();

    // 15 nodal periods last exactly one nodal day
    EXPECT_NEAR((15.0 * rates.nodalPeriod * (rotationRate - rates.rightAscensionRate)).numerical_value_in(rad), 2.0 * std::numbers::pi, 1.0e-9);
    EXPECT_GT(semimajorAxis, 6900.0 * km);
    EXPECT_LT(semimajorAxis, 6970.0 * km);
}

TEST(RepeatGroundTrackModelTest, DriftRateMatchesTheLinearisedRateToFirstOrder)
{
    const RepeatGroundTrackModel model = build_model();
    const Distance reference           = model.get_reference().semimajorAxis;
    const Distance radius              = astro::get_equatorial_radius<astro::frames::primary.origin>();
    const AngularVelocity rotation     = astro::get_rotation_rate<astro::frames::primary.origin>();
    const AngularVelocity precession = model.get_drift_model().compute_rates(reference, SSO_INCLINATION).rightAscensionRate;

    // The reference holds its track, and the stable semimajor axis at the reference inclination is the reference
    EXPECT_NEAR(model.compute_drift_rate(reference, SSO_INCLINATION).numerical_value_in(m / s), 0.0, 1.0e-9);
    EXPECT_NEAR((model.find_stable_semimajor_axis(SSO_INCLINATION) - reference).numerical_value_in(m), 0.0, 1.0e-2);

    // The classic linearised drift rate: R [wE (1 - (a/a*)^1.5) + dOmega*/dt ((a*/a)^2 - 1)]
    for (const Distance& offset : { -2.0 * km, 1.0 * km, 3.0 * km }) {
        const double ratio = ((reference + offset) / reference).numerical_value_in(one);
        const Velocity beta =
            radius * (rotation * (1.0 - std::pow(ratio, 1.5)) + precession * (std::pow(ratio, -2.0) - 1.0)) / rad;
        const Velocity rate = model.compute_drift_rate(reference + offset, SSO_INCLINATION);
        EXPECT_NEAR((rate / beta).numerical_value_in(one), 1.0, 5.0e-3);
    }
}

TEST(RepeatGroundTrackModelTest, PolynomialRootsAreTheSmallestAdmissible)
{
    // d(t) = t (1 - 0.001 t): with a constant of 100 the roots are -91.6 and 1091.6
    const RepeatGroundTrackPolynomial polynomial(1.0 * m / s, -1.0e-3 * m / (s * s));
    ASSERT_TRUE(polynomial.find_nonnegative_root(100.0 * m).has_value());
    const Time root = *polynomial.find_nonnegative_root(100.0 * m);
    EXPECT_NEAR((polynomial.compute_displacement(root) + 100.0 * m).numerical_value_in(m), 0.0, 1.0e-9);
    EXPECT_GT(root, Time::zero());

    // d(t) - 100 m: the first crossing at 112.7 s comes before the second at 887.3 s
    const Time first = *polynomial.find_nonnegative_root(-100.0 * m);
    EXPECT_NEAR(first.numerical_value_in(s), 112.70166537925831, 1.0e-6);
    EXPECT_FALSE(polynomial.find_nonnegative_root(-100.0 * m, 100.0 * s).has_value());
    EXPECT_FALSE(polynomial.find_nonnegative_root(-300.0 * m).has_value()); // Beyond the parabola's peak of 250 m

    const auto [lower, upper] = polynomial.compute_displacement_bounds(0.0 * s, 1000.0 * s);
    EXPECT_NEAR(lower.numerical_value_in(m), 0.0, 1.0e-9);
    EXPECT_NEAR(upper.numerical_value_in(m), 250.0, 1.0e-9);
}

TEST(WaypointTargetingTest, ClosesOntoRepeatSlotsAtTheStableSemimajorAxis)
{
    const RepeatGroundTrackModel model = build_model();
    const Distance stable              = model.find_stable_semimajor_axis(SSO_INCLINATION);
    const Distance initial             = stable - 3.0 * km;
    const Distance spacing             = model.get_repeat_spacing();
    const Velocity thrustRate          = 1.0 * km / day;

    // Raise past the stable orbit and come back, so the drift can run either way
    const WaypointTargeting targeting(
        model, { initial, stable + 2.0 * km, stable }, { 1.0 * one, 1.0 * one }, SSO_INCLINATION, DRAG_RATE - thrustRate, DRAG_RATE + thrustRate, 60.0 * day
    );
    for (const Distance& initialError : { 40.0 * km, -150.0 * km, 900.0 * km }) {
        for (const Unitless& extraTimeRatio : { 0.0 * one, 0.5 * one }) {
            SCOPED_TRACE(std::format("{} km, extra {}", initialError.numerical_value_in(km), extraTimeRatio.numerical_value_in(one)));
            const std::optional<RepeatGroundTrackPlan> plan = targeting.find_closed_plan(initialError, extraTimeRatio);
            ASSERT_TRUE(plan.has_value());
            EXPECT_NEAR((plan->get_waypoints().back() - stable).numerical_value_in(m), 0.0, 1.0e-6);
            EXPECT_NEAR(compute_final_ground_track_error(*plan, model).numerical_value_in(m), 0.0, 1.0e-4);
            for (const PlanSegment& segment : plan->segments) {
                EXPECT_GE(segment.duration, Time::zero());
                EXPECT_LE(segment.semimajorAxisRate, DRAG_RATE + thrustRate + 1.0e-12 * m / s);
                EXPECT_GE(segment.semimajorAxisRate, DRAG_RATE - thrustRate - 1.0e-12 * m / s);
            }
        }
    }

    // A deep excursion below the stable orbit sweeps the ground track across several slots; every slot the search
    // returns is a whole number of spacings from the start and meets the deadline, and later choices take longer
    const RepeatSlotSearch search(WaypointTargeting(
        model, { initial, stable - 40.0 * km, stable }, { 1.0 * one, 1.0 * one }, SSO_INCLINATION, DRAG_RATE - thrustRate, DRAG_RATE + thrustRate, 200.0 * day
    ));
    std::vector<Time> durations;
    for (const Unitless& slotChoice : { 0.0 * one, 0.5 * one, 1.0 * one }) {
        const std::optional<RepeatGroundTrackPlan> plan = search.find_plan(900.0 * km, 0.0 * one, slotChoice);
        ASSERT_TRUE(plan.has_value());
        const double slots = (compute_final_ground_track_error(*plan, model) / spacing).numerical_value_in(one);
        EXPECT_NEAR(slots, std::round(slots), 1.0e-7);
        EXPECT_LE(plan->get_total_duration(), 200.0 * day);
        durations.push_back(plan->get_total_duration());
    }
    EXPECT_LT(durations.front(), durations.back());
}

TEST(WaypointTargetingTest, RejectsMalformedInputs)
{
    const RepeatGroundTrackModel model = build_model();
    const Distance stable              = model.find_stable_semimajor_axis(SSO_INCLINATION);
    EXPECT_THROW(WaypointTargeting(model, { stable }, {}, SSO_INCLINATION, -1.0 * m / s, 1.0 * m / s, 1.0 * day), std::invalid_argument);
    EXPECT_THROW(WaypointTargeting(model, { stable, stable }, { 1.0 * one }, SSO_INCLINATION, 1.0 * m / s, 2.0 * m / s, 1.0 * day), std::invalid_argument);
    const WaypointTargeting targeting(model, { stable - 1.0 * km, stable }, { 1.0 * one }, SSO_INCLINATION, -1.0 * m / s, 1.0 * m / s, 1.0 * day);
    EXPECT_THROW((void)targeting.find_closed_plan(0.0 * m, 1.5 * one), std::invalid_argument);
    EXPECT_THROW(RepeatSlotSearch(targeting, { .modulus = 2, .residue = 2 }), std::invalid_argument);
}

TEST(SchedulingTest, ArcsDeliverEachSegmentsThrustTime)
{
    const auto drift       = build_drift();
    const GravParam mu     = astro::get_mu<astro::frames::primary.origin>();
    const Distance initial = 6900.0 * km;
    const ArcScheduleSettings settings{ .burnDuration = 96.0 * min, .minimumGap = 30.0 * min, .successFraction = 0.9 * one };
    const RepeatGroundTrackPlan plan{ .segments = { { .duration = 2.0 * day, .semimajorAxisRate = 1.0 * km / day },
                                                    { .duration = 1.0 * day, .semimajorAxisRate = DRAG_RATE },
                                                    { .duration = 1.5 * day, .semimajorAxisRate = -0.5 * km / day } },
                                      .initialSemimajorAxis    = initial,
                                      .initialInclination      = SSO_INCLINATION,
                                      .initialGroundTrackError = 0.0 * m };

    const std::vector<ScheduledArc> arcs = schedule_thrust_arcs(plan, astro::J2000, *drift, THRUST, settings, mu);
    ASSERT_FALSE(arcs.empty());

    const std::vector<Distance> waypoints = plan.get_waypoints();
    astro::Date segmentStart              = astro::J2000;
    for (std::size_t index = 0; index < plan.segments.size(); ++index) {
        SCOPED_TRACE(index);
        const PlanSegment& segment    = plan.segments[index];
        const Distance middle         = 0.5 * (waypoints[index] + waypoints[index + 1]);
        const Time rateFactor         = 2.0 * mp_units::sqrt(middle * middle * middle / mu);
        const Time expectedThrustTime = mp_units::abs(segment.semimajorAxisRate - DRAG_RATE) / rateFactor /
                                        (THRUST * settings.successFraction) * segment.duration;

        Time thrustTime = Time::zero();
        for (const ScheduledArc& arc : arcs) {
            if (arc.segment != index) { continue; }
            EXPECT_GE(arc.interval.start, segmentStart);
            EXPECT_LE(arc.interval.end, segmentStart + segment.duration);
            EXPECT_EQ(arc.interval.direction[1] > 0.0 * one, segment.semimajorAxisRate > DRAG_RATE);
            thrustTime += arc.interval.end - arc.interval.start;
        }
        EXPECT_NEAR(thrustTime.numerical_value_in(s), expectedThrustTime.numerical_value_in(s), 1.0e-3);
        segmentStart = segmentStart + segment.duration;
    }

    // Consecutive arcs never overlap
    for (std::size_t index = 1; index < arcs.size(); ++index) {
        EXPECT_GE(arcs[index].interval.start, arcs[index - 1].interval.end);
    }

    // A rate needing more than the layout's duty cycle throws
    RepeatGroundTrackPlan tooFast = plan;
    tooFast.segments              = { { .duration = 1.0 * day, .semimajorAxisRate = 50.0 * km / day } };
    EXPECT_THROW((void)schedule_thrust_arcs(tooFast, astro::J2000, *drift, THRUST, settings, mu), std::invalid_argument);
}

/**
 * @brief Fixture with a J2-only Cowell integrator
 */
class RepeatGroundTrackSolverTest : public ::testing::Test {
  public:
    /**
     * @brief Set up the J2 force model
     */
    RepeatGroundTrackSolverTest()
    {
        forces.add<astro::OblatenessForce<astro::planets::Earth, 2, 0>>();
        eom = astro::CowellsMethod(forces);
        integrator.set_equations_of_motion(eom);
        integrator.set_abs_tol(1.0e-10);
        integrator.set_rel_tol(1.0e-10);
    }

    const GravParam mu = astro::get_mu<astro::frames::primary.origin>();
    astro::ForceModel forces;
    astro::CowellsMethod eom;
    astro::Integrator integrator;
    astro::Spacecraft spacecraft;
};

TEST_F(RepeatGroundTrackSolverTest, ReachesARepeatGroundTrackWithItsOwnDynamics)
{
    // Start an osculating 3 km (about 10 km in mean terms) below the 15 rev / day repeat orbit
    const secular::J2SecularDrift j2Drift;
    const Distance reference = RepeatGroundTrackModel::find_repeat_semimajor_axis(j2Drift, SSO_INCLINATION, 15, 1);
    const astro::Keplerian<astro::frames::primary> elements{ reference - 3.0 * km, 0.0 * one, SSO_INCLINATION,
                                                             30.0 * deg,           0.0 * deg, 200.0 * deg };
    const TransferProblem problem{ .departure = astro::State{ astro::Cartesian<astro::frames::primary>(elements, mu), astro::J2000 },
                                   .propulsion = { .thrustAcceleration = THRUST, .maxImpulseDeltaV = std::nullopt },
                                   .limits     = { .maxDuration = 30.0 * day },
                                   .mu         = mu };
    const DynamicsContext dynamics{ .integrator = integrator, .spacecraft = spacecraft };

    // Target a track 30 km east of where the first node lands
    const secular::NodeCrossing firstNode = secular::find_next_ascending_node(problem.departure, integrator, spacecraft, mu);
    const Distance radius = astro::get_equatorial_radius<astro::frames::primary.origin>();
    const RepeatGroundTrackTarget target{ .inclination   = SSO_INCLINATION,
                                          .revolutions   = 15,
                                          .nodeLongitude = firstNode.nodeLongitude + 30.0 * km / radius * rad };
    RepeatGroundTrackSettings settings;
    settings.decisions.intermediateSemimajorAxes = { reference + 5.0 * km };

    const RepeatGroundTrackSolver solver(target, settings);
    ASSERT_TRUE(solver.validate(problem).is_valid()) << solver.validate(problem).describe();

    const RepeatGroundTrackPlanner planner = solver.build_planner(problem, dynamics);
    EXPECT_NEAR(planner.get_initial_ground_track_error().numerical_value_in(km), -30.0, 1.0e-6);
    EXPECT_NEAR((planner.get_stable_semimajor_axis() - reference).numerical_value_in(km), 0.0, 1.0);

    const TransferSolution solution         = TransferSolver(solver).solve(problem, dynamics);
    const auto& transfer                    = std::any_cast<const RepeatGroundTrackTransfer&>(solution.native);
    const RepeatGroundTrackOutcome& outcome = transfer.get_outcome();
    EXPECT_TRUE(solution.status.isConverged) << solution.status.diagnostics.front();
    EXPECT_TRUE(solution.status.isWithinLimits);
    EXPECT_LT(mp_units::abs(outcome.semimajorAxisError), 20.0 * m);
    EXPECT_LT(mp_units::abs(outcome.slotResidual), 1.0 * km);
    EXPECT_GT(transfer.get_thrusting_time(), Time::zero());
    EXPECT_LT(solution.metrics.duration, 30.0 * day);

    // The planned delta-v matches the flown thrust
    const Velocity plannedDeltaV = compute_delta_v(transfer.get_plan(), planner.get_model().get_drift_model(), mu);
    EXPECT_NEAR((transfer.get_total_delta_v() / plannedDeltaV).numerical_value_in(one), 1.0, 1.0e-3);
}



# File astro.fwd.hpp

[**File List**](files.md) **>** [**astrea**](dir_b5324400686b7cece921533bb760c87a.md) **>** [**astro**](dir_1d4dcf10fc541574a93624f5c09a3d6f.md) **>** [**astro**](dir_84db6e3c60e44147f5214c05dc45afc2.md) **>** [**astro.fwd.hpp**](astro_8fwd_8hpp.md)

[Go to the documentation of this file](astro_8fwd_8hpp.md)


```C++

#pragma once

#include <concepts>

#include <astro/frames/framework/frame_concepts.hpp>
#include <astro/systems/system_concepts.hpp>
#include <astro/types/enums.hpp>

namespace astrea {
namespace astro {

class State;
class StatePartial;
class StateHistory;
class UserDefinedState;
class UserDefinedStatePartial;

// ELement sets
template <IsFrame auto _frame_>
class Cartesian;
template <IsFrame auto _frame_>
class Keplerian;
template <IsFrame auto _frame_>
class Equinoctial;
template <IsFrame auto _frame_>
class OsculatingDsstCoordinates;
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanKeplerian;
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanEquinoctial;
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanMotionKeplerian;
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanNonsingular;
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanDsstEquinoctial;
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanDelaunay;
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanPoincare;
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanKeplerianPartial;
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanEquinoctialPartial;
template <IsFrame auto _frame_>
class CartesianPartial;
template <IsFrame auto _frame_>
class KeplerianPartial;
template <IsFrame auto _frame_>
class EquinoctialPartial;

template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanKeplerian;
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanEquinoctial;
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanMotionKeplerian;
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanNonsingular;
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanDsstEquinoctial;
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanDelaunay;
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanPoincare;
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanKeplerianPartial;
template <IsFrame auto _frame_, MeanElementTheory _theory_>
class MeanEquinoctialPartial;

template <IsCelestialBody auto _body_>
class Geodetic;

class TwoLineElements;
class TwoLineElementsPartial;
struct GeneralPerturbations;
class OrbitalElements;
class OrbitalElementPartials;

template <typename State_T>
class StmBase;
template <IsFrame auto _frame_>
using CartesianStm = StmBase<Cartesian<_frame_>>;
template <IsFrame auto _frame_>
using KeplerianStm = StmBase<Keplerian<_frame_>>;
template <IsFrame auto _frame_>
using EquinoctialStm = StmBase<Equinoctial<_frame_>>;
class StateTransitionMatrix;

template <typename State_T>
class StmRateBase;
template <IsFrame auto _frame_>
using CartesianStmRate = StmRateBase<Cartesian<_frame_>>;
template <IsFrame auto _frame_>
using KeplerianStmRate = StmRateBase<Keplerian<_frame_>>;
template <IsFrame auto _frame_>
using EquinoctialStmRate = StmRateBase<Equinoctial<_frame_>>;
class StateTransitionMatrixRate;

template <typename State_T>
class JacobianBase;
template <IsFrame auto _frame_>
using CartesianJacobian = JacobianBase<Cartesian<_frame_>>;
template <IsFrame auto _frame_>
using KeplerianJacobian = JacobianBase<Keplerian<_frame_>>;
template <IsFrame auto _frame_>
using EquinoctialJacobian = JacobianBase<Equinoctial<_frame_>>;
class Jacobian;

template <typename State_T>
class CovarianceBase;
template <IsFrame auto _frame_>
using CartesianCovariance = CovarianceBase<Cartesian<_frame_>>;
template <IsFrame auto _frame_>
using KeplerianCovariance = CovarianceBase<Keplerian<_frame_>>;
template <IsFrame auto _frame_>
using EquinoctialCovariance = CovarianceBase<Equinoctial<_frame_>>;
class Covariance;

template <typename State_T>
class CovarianceRateBase;
template <IsFrame auto _frame_>
using CartesianCovarianceRate = CovarianceRateBase<Cartesian<_frame_>>;
template <IsFrame auto _frame_>
using KeplerianCovarianceRate = CovarianceRateBase<Keplerian<_frame_>>;
template <IsFrame auto _frame_>
using EquinoctialCovarianceRate = CovarianceRateBase<Equinoctial<_frame_>>;
class CovarianceRate;

// Quaternions
template <IsFrame auto _in_frame_, IsFrame auto _out_frame_>
class Quaternion;

template <IsFrame auto _in_frame_, IsFrame auto _out_frame_>
class QuaternionPartial;

template <RotationSequence sequence, RotationType rotationType, IsFrame auto _in_frame_, IsFrame auto _out_frame_>
class EulerAngles;

template <IsFrame auto _in_frame_, IsFrame auto _ref_frame_>
class AngularVelocities;

template <IsFrame auto _in_frame_, IsFrame auto _ref_frame_>
class AngularAccelerations;

class Attitude;
class AttitudePartials;

// Frames
template <typename Value_T, IsFrame auto _frame_>
struct CartesianVector;

namespace frames {

template <IsFrame auto _parent_>
struct EastNorthUp;
template <IsFrame auto _parent_>
struct LocalHorizontalLocalVertical;
template <IsFrame auto _parent_>
struct RadialInTrackCrossTrack;
template <IsFrame auto _parent_>
struct VelocityNormalBinormal;
template <IsFrame auto _parent_>
struct Perifocal;

} // namespace frames

template <IsFrame auto _in_frame_, IsFrame auto _out_frame_>
struct DirectionCosineMatrix;

// Platforms
template <class Spacecraft_T>
class Constellation;
template <class Spacecraft_T>
class Plane;
template <class Spacecraft_T>
class Shell;
class Spacecraft;
template <class Payload_T, class PayloadParameters_T>
class Payload;
class PayloadParameters;
template <class Payload_T>
class PayloadPlatform;
class Vehicle;

template <IsFrame auto _frame_>
class InertiaTensor;

// Propagation
class EquationsOfMotion;
class Integrator;
class LambertSolver;
class Event;
class EventDetector;
class Schedule;

struct Perturbation;
class ForceModel;
class PerturbingForce;
class SpaceWeatherProvider;

namespace space_weather {
class SpaceWeatherData;
}

// Time
class Date;
class Interval;
struct JulianDateClock;

} // namespace astro
} // namespace astrea
```



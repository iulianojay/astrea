

# Namespace astrea::astro



[**Namespace List**](namespaces.md) **>** [**astrea**](namespaceastrea.md) **>** [**astro**](namespaceastrea_1_1astro.md)


















## Namespaces

| Type | Name |
| ---: | :--- |
| namespace | [**DOP45**](namespaceastrea_1_1astro_1_1DOP45.md) <br> |
| namespace | [**DOP78**](namespaceastrea_1_1astro_1_1DOP78.md) <br> |
| namespace | [**RK45**](namespaceastrea_1_1astro_1_1RK45.md) <br> |
| namespace | [**RKF45**](namespaceastrea_1_1astro_1_1RKF45.md) <br> |
| namespace | [**RKF78**](namespaceastrea_1_1astro_1_1RKF78.md) <br> |
| namespace | [**axes**](namespaceastrea_1_1astro_1_1axes.md) <br> |
| namespace | [**barycenters**](namespaceastrea_1_1astro_1_1barycenters.md) <br> |
| namespace | [**detail**](namespaceastrea_1_1astro_1_1detail.md) <br> |
| namespace | [**eop**](namespaceastrea_1_1astro_1_1eop.md) <br> |
| namespace | [**frames**](namespaceastrea_1_1astro_1_1frames.md) <br> |
| namespace | [**moons**](namespaceastrea_1_1astro_1_1moons.md) <br> |
| namespace | [**planets**](namespaceastrea_1_1astro_1_1planets.md) <br> |
| namespace | [**plotting**](namespaceastrea_1_1astro_1_1plotting.md) <br> |
| namespace | [**space\_weather**](namespaceastrea_1_1astro_1_1space__weather.md) <br> |
| namespace | [**star**](namespaceastrea_1_1astro_1_1star.md) <br> |


## Classes

| Type | Name |
| ---: | :--- |
| class | [**AngularAccelerations**](classastrea_1_1astro_1_1AngularAccelerations.md) &lt;\_in\_frame\_, \_ref\_frame\_&gt;<br>_Class representing the angular sequence acceleration, which is the time derivative of the angular sequence velocity._  |
| class | [**AngularElementsInterface**](classastrea_1_1astro_1_1AngularElementsInterface.md) &lt;typename Derived\_T, \_body\_, Elements\_T&gt;<br> |
| class | [**AngularVelocities**](classastrea_1_1astro_1_1AngularVelocities.md) &lt;\_in\_frame\_, \_ref\_frame\_&gt;<br>_Class representing a sequence of angular velocities (either Euler or Tait-Bryan) for attitude transformations between frames._  |
| class | [**ArcThrustVehicle**](classastrea_1_1astro_1_1ArcThrustVehicle.md) <br>_A spacecraft that thrusts in arcs fixed to positions on its orbit._  |
| class | [**AtmosphericForce**](classastrea_1_1astro_1_1AtmosphericForce.md) &lt;\_body\_, \_model\_&gt;<br>_Class to compute the atmospheric force on a vehicle._  |
| class | [**Attitude**](classastrea_1_1astro_1_1Attitude.md) <br>_Class representing a set of orientation._  |
| class | [**AttitudePartials**](classastrea_1_1astro_1_1AttitudePartials.md) <br>_Class representing partial derivatives of orientation._  |
| class | [**AveragedEquationsOfMotion**](classastrea_1_1astro_1_1AveragedEquationsOfMotion.md) <br>_The rates of a mean element set: the motion averaged over one orbit._  |
| struct | [**Axis**](structastrea_1_1astro_1_1Axis.md) &lt;mp\_units::symbol\_text, auto...&gt;<br> |
| struct | [**Axis&lt; \_name\_ &gt;**](structastrea_1_1astro_1_1Axis_3_01__name___01_4.md) &lt;\_name\_&gt;<br> |
| struct | [**Axis&lt; \_name\_, \_parent\_ &gt;**](structastrea_1_1astro_1_1Axis_3_01__name___00_01__parent___01_4.md) &lt;\_name\_, \_parent\_&gt;<br> |
| struct | [**BadConversionRequest**](structastrea_1_1astro_1_1BadConversionRequest.md) &lt;auto...&gt;<br> |
| struct | [**Barycenter**](structastrea_1_1astro_1_1Barycenter.md) &lt;mp\_units::symbol\_text, auto...&gt;<br> |
| struct | [**Barycenter&lt; \_name\_ &gt;**](structastrea_1_1astro_1_1Barycenter_3_01__name___01_4.md) &lt;\_name\_&gt;<br>_No parent, no members._  |
| struct | [**Barycenter&lt; \_name\_, \_parent\_ &gt;**](structastrea_1_1astro_1_1Barycenter_3_01__name___00_01__parent___01_4.md) &lt;\_name\_, \_parent\_&gt;<br>_With parent, no members._  |
| struct | [**BarycentricCoordinateTimeClock**](structastrea_1_1astro_1_1BarycentricCoordinateTimeClock.md) <br>_A clock implementation for Barycentric Coordinate Time (TCB)._  |
| struct | [**BarycentricDynamicalTimeClock**](structastrea_1_1astro_1_1BarycentricDynamicalTimeClock.md) <br>_A clock implementation for Barycentric Dynamical Time (TDB)._  |
| struct | [**BodyFixedFrame**](structastrea_1_1astro_1_1BodyFixedFrame.md) &lt;\_name\_, \_origin\_, \_axis\_&gt;<br>_Body-fixed frame defined by a celestial body and its reference axes. The origin is at the center of mass of the body, and the axes are fixed to the body._  |
| class | [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) &lt;\_frame\_&gt;<br>_Class representing a_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector in astrodynamics._ |
| class | [**CartesianPartial**](classastrea_1_1astro_1_1CartesianPartial.md) &lt;\_frame\_&gt;<br>_Class representing a partial derivative of a_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state vector._ |
| struct | [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md) &lt;class Value\_T, \_frame\_&gt;<br>_Class representing a 3D vector in_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _coordinates._ |
| struct | [**CelestialBody**](structastrea_1_1astro_1_1CelestialBody.md) &lt;\_name\_, \_parent\_&gt;<br>[_**CelestialBody**_](structastrea_1_1astro_1_1CelestialBody.md) _class represents a celestial body in an astrodynamics system._ |
| struct | [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) <br>_Structure to hold the parameters of a celestial body._  |
| struct | [**CelestialBodyTypePack**](structastrea_1_1astro_1_1CelestialBodyTypePack.md) &lt;typename...&gt;<br>_Type-list used to attach member bodies to a_ [_**Barycenter**_](structastrea_1_1astro_1_1Barycenter.md) _._ |
| class | [**CircularRestrictedThreeBodyProblem**](classastrea_1_1astro_1_1CircularRestrictedThreeBodyProblem.md) <br>_Class implementing the Circular Restricted Three-Body Problem equations of motion._  |
| class | [**Constellation**](classastrea_1_1astro_1_1Constellation.md) &lt;class Spacecraft\_T&gt;<br>_A_ [_**Constellation**_](classastrea_1_1astro_1_1Constellation.md) _is a collection of_[_**Spacecraft**_](classastrea_1_1astro_1_1Spacecraft.md) _, organized into Shells and/or Planes._ |
| class | [**Covariance**](classastrea_1_1astro_1_1Covariance.md) <br>_Wrapper class representing a covariance matrix for orbital elements._  |
| class | [**CovarianceBase**](classastrea_1_1astro_1_1CovarianceBase.md) &lt;typename State\_T&gt;<br> |
| struct | [**CovarianceBaseImpl**](structastrea_1_1astro_1_1CovarianceBaseImpl.md) &lt;typename Derived\_T, typename Array\_T&gt;<br> |
| struct | [**CovarianceBaseImpl&lt; Derived\_T, ElementMatrix&lt; \_size\_, \_size\_, Elements\_T... &gt; &gt;**](structastrea_1_1astro_1_1CovarianceBaseImpl_3_01Derived__T_00_01ElementMatrix_3_01__size___00_01415c9517cdb86c5623e054a0b446abda.md) &lt;typename Derived\_T, \_size\_, Elements\_T&gt;<br> |
| class | [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) <br>_Wrapper class representing a covariance matrix for orbital elements._  |
| class | [**CovarianceRateBase**](classastrea_1_1astro_1_1CovarianceRateBase.md) &lt;typename State\_T&gt;<br> |
| class | [**CowellsMethod**](classastrea_1_1astro_1_1CowellsMethod.md) <br>_Class implementing Cowell's method for equations of motion._  |
| class | [**Cylindrical**](classastrea_1_1astro_1_1Cylindrical.md) &lt;\_body\_&gt;<br>_Class representing a_ [_**Cylindrical**_](classastrea_1_1astro_1_1Cylindrical.md) _state vector in astrodynamics._ |
| class | [**Date**](classastrea_1_1astro_1_1Date.md) <br>_Class representing a date in the astrea astro library._  |
| struct | [**DcmInterface**](structastrea_1_1astro_1_1DcmInterface.md) &lt;typename Value\_T, \_in\_frame\_, \_out\_frame\_&gt;<br>_Class representing a 3x3 matrix, used for matrices and their rates/accelerations._  |
| class | [**Deorbit**](classastrea_1_1astro_1_1Deorbit.md) <br>_A class representing a deorbit_ [_**Event**_](classastrea_1_1astro_1_1Event.md) _in the astrea astro platform. This class is used as a placeholder for Events that do not have a defined state or mass._ |
| struct | [**DirectionCosineMatrix**](structastrea_1_1astro_1_1DirectionCosineMatrix.md) &lt;\_in\_frame\_, \_out\_frame\_&gt;<br>_Class representing a direction cosine matrix (_ [_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _) for transforming vectors between state/frames._ |
| struct | [**DirectionCosineMatrixAccel**](structastrea_1_1astro_1_1DirectionCosineMatrixAccel.md) &lt;\_in\_frame\_, \_out\_frame\_&gt;<br>_Class representing a direction cosine matrix (_ [_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _) for transforming vectors between state/frames._ |
| struct | [**DirectionCosineMatrixRate**](structastrea_1_1astro_1_1DirectionCosineMatrixRate.md) &lt;\_in\_frame\_, \_out\_frame\_&gt;<br>_Class representing a direction cosine matrix (_ [_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _) for transforming vectors between state/frames._ |
| struct | [**DynamicAxis**](structastrea_1_1astro_1_1DynamicAxis.md) <br> |
| struct | [**DynamicFrame**](structastrea_1_1astro_1_1DynamicFrame.md) &lt;typename Self, \_parent\_, \_self\_&gt;<br>_Base class for all dynamic state/frames._  |
| struct | [**DynamicOrigin**](structastrea_1_1astro_1_1DynamicOrigin.md) <br> |
| struct | [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) &lt;\_n\_row\_, \_n\_col\_, Elements\_T&gt;<br>_Forward declaration of the_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _class template._ |
| struct | [**ElementMatrixElementTypes**](structastrea_1_1astro_1_1ElementMatrixElementTypes.md) &lt;typename T&gt;<br>_Helper trait that exposes the ordered element type list for_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _types._ |
| struct | [**ElementMatrixElementTypes&lt; ElementMatrix&lt; n\_row, n\_col, elements... &gt; &gt;**](structastrea_1_1astro_1_1ElementMatrixElementTypes_3_01ElementMatrix_3_01n__row_00_01n__col_00_01elements_8_8_8_01_4_01_4.md) &lt;n\_row, n\_col, elements&gt;<br> |
| class | [**EquationsOfMotion**](classastrea_1_1astro_1_1EquationsOfMotion.md) <br>_Base class for equations of motion in astrodynamics._  |
| class | [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md) &lt;\_frame\_&gt;<br>_The_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _class represents the equinoctial orbital elements._ |
| class | [**EquinoctialPartial**](classastrea_1_1astro_1_1EquinoctialPartial.md) &lt;\_frame\_&gt;<br>_Class representing a partial derivative of an_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state vector._ |
| class | [**EquinoctialVop**](classastrea_1_1astro_1_1EquinoctialVop.md) <br>_Class implementing the_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _VOP equations of motion._ |
| class | [**EulerAngles**](classastrea_1_1astro_1_1EulerAngles.md) &lt;sequence, rotation\_type, \_in\_frame\_, \_out\_frame\_&gt;<br>_Class representing a sequence of angles (either Euler or Tait-Bryan) for attitude transformations between frames._  |
| class | [**Event**](classastrea_1_1astro_1_1Event.md) <br>_A class representing a_ [_**Event**_](classastrea_1_1astro_1_1Event.md) _in the astrea astro platform. This class serves as a base for user-defined Events and provides a common interface._ |
| struct | [**EventDetectionResult**](structastrea_1_1astro_1_1EventDetectionResult.md) <br> |
| class | [**EventDetector**](classastrea_1_1astro_1_1EventDetector.md) <br>_A class for detecting events in the astrea astro platform._  |
| struct | [**ExtraRegisteredFrames**](structastrea_1_1astro_1_1ExtraRegisteredFrames.md) &lt;typename&gt;<br>_Trait that users specialize to register additional_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _frames._ |
| struct | [**FixedOffsetAxis**](structastrea_1_1astro_1_1FixedOffsetAxis.md) &lt;\_parent\_, \_phi\_, \_theta\_, \_psi\_, \_sequence\_&gt;<br> |
| struct | [**FixedOffsetFrame**](structastrea_1_1astro_1_1FixedOffsetFrame.md) &lt;auto...&gt;<br>_Class representing a fixed offset frame, which is defined by a fixed spatial and/or angular offset from a parent frame._  |
| struct | [**FixedOffsetFrame&lt; \_name\_, \_parent\_, \_phi\_, \_theta\_, \_psi\_, \_sequence\_, Args... &gt;**](structastrea_1_1astro_1_1FixedOffsetFrame_3_01__name___00_01__parent___00_01__phi___00_01__theta96154ff31cb8eb7d055f0d1372ec2a1e.md) &lt;\_name\_, \_parent\_, \_phi\_, \_theta\_, \_psi\_, \_sequence\_, Args&gt;<br>_Specialization of_ [_**FixedOffsetFrame**_](structastrea_1_1astro_1_1FixedOffsetFrame.md) _for an angular offset with no spatial misalignment that lets the name be specified._ |
| struct | [**FixedOffsetFrame&lt; \_name\_, \_parent\_, \_x\_, \_y\_, \_z\_, Args... &gt;**](structastrea_1_1astro_1_1FixedOffsetFrame_3_01__name___00_01__parent___00_01__x___00_01__y___00_01__z___00_01Args_8_8_8_01_4.md) &lt;\_name\_, \_parent\_, \_x\_, \_y\_, \_z\_, Args&gt;<br>_Specialization of_ [_**FixedOffsetFrame**_](structastrea_1_1astro_1_1FixedOffsetFrame.md) _for a spatial offset with no angular misalignment that lets the name be specified._ |
| struct | [**FixedOffsetFrame&lt; \_name\_, \_parent\_, \_x\_, \_y\_, \_z\_, \_phi\_, \_theta\_, \_psi\_, \_sequence\_, Args... &gt;**](structastrea_1_1astro_1_1FixedOffsetFrame_3_01__name___00_01__parent___00_01__x___00_01__y___00_682f817510ea200b9f1d77fc37d45a92.md) &lt;\_name\_, \_parent\_, \_x\_, \_y\_, \_z\_, \_phi\_, \_theta\_, \_psi\_, \_sequence\_, Args&gt;<br>_Specialization of_ [_**FixedOffsetFrame**_](structastrea_1_1astro_1_1FixedOffsetFrame.md) _for a combined spatial and angular offset that lets the name be specified._ |
| struct | [**FixedOffsetFrame&lt; \_parent\_, \_phi\_, \_theta\_, \_psi\_, \_sequence\_, Args... &gt;**](structastrea_1_1astro_1_1FixedOffsetFrame_3_01__parent___00_01__phi___00_01__theta___00_01__psi_9e091a834f5483531831878cbc7beda5.md) &lt;\_parent\_, \_phi\_, \_theta\_, \_psi\_, \_sequence\_, Args&gt;<br>_Specialization of_ [_**FixedOffsetFrame**_](structastrea_1_1astro_1_1FixedOffsetFrame.md) _for a pure angular offset (no spatial offset)._ |
| struct | [**FixedOffsetFrame&lt; \_parent\_, \_x\_, \_y\_, \_z\_, Args... &gt;**](structastrea_1_1astro_1_1FixedOffsetFrame_3_01__parent___00_01__x___00_01__y___00_01__z___00_01Args_8_8_8_01_4.md) &lt;\_parent\_, \_x\_, \_y\_, \_z\_, Args&gt;<br>_Specialization of_ [_**FixedOffsetFrame**_](structastrea_1_1astro_1_1FixedOffsetFrame.md) _for a pure spatial offset (no angular misalignment)._ |
| struct | [**FixedOffsetFrame&lt; \_parent\_, \_x\_, \_y\_, \_z\_, \_phi\_, \_theta\_, \_psi\_, \_sequence\_, Args... &gt;**](structastrea_1_1astro_1_1FixedOffsetFrame_3_01__parent___00_01__x___00_01__y___00_01__z___00_01_3721297a9a90e06cc0beab0e7a99da8d.md) &lt;\_parent\_, \_x\_, \_y\_, \_z\_, \_phi\_, \_theta\_, \_psi\_, \_sequence\_, Args&gt;<br>_Specialization of_ [_**FixedOffsetFrame**_](structastrea_1_1astro_1_1FixedOffsetFrame.md) _for a combined spatial and angular offset._ |
| struct | [**FixedOffsetOrigin**](structastrea_1_1astro_1_1FixedOffsetOrigin.md) &lt;\_parent\_, \_x\_, \_y\_, \_z\_&gt;<br> |
| class | [**ForceModel**](classastrea_1_1astro_1_1ForceModel.md) <br>_Class to manage multiple force models and compute the total force on a vehicle._  |
| struct | [**Frame**](structastrea_1_1astro_1_1Frame.md) &lt;mp\_units::symbol\_text, auto...&gt;<br> |
| struct | [**Frame&lt; \_name\_, \_origin\_, \_axis\_ &gt;**](structastrea_1_1astro_1_1Frame_3_01__name___00_01__origin___00_01__axis___01_4.md) &lt;\_name\_, \_origin\_, \_axis\_&gt;<br>[_**Frame**_](structastrea_1_1astro_1_1Frame.md) _with origin and axis only (no name, no parent)._ |
| struct | [**Frame&lt; \_name\_, \_origin\_, \_axis\_, \_parent\_ &gt;**](structastrea_1_1astro_1_1Frame_3_01__name___00_01__origin___00_01__axis___00_01__parent___01_4.md) &lt;\_name\_, \_origin\_, \_axis\_, \_parent\_&gt;<br>[_**Frame**_](structastrea_1_1astro_1_1Frame.md) _with origin, axis, and parent (no name)._ |
| struct | [**GeneralPerturbations**](structastrea_1_1astro_1_1GeneralPerturbations.md) <br>[_**GeneralPerturbations**_](structastrea_1_1astro_1_1GeneralPerturbations.md) _structure representing a Ground Position (GP) object from SpaceTrack._ |
| class | [**Geocentric**](classastrea_1_1astro_1_1Geocentric.md) &lt;\_body\_&gt;<br>_Class representing a_ [_**Geocentric**_](classastrea_1_1astro_1_1Geocentric.md) _state vector in astrodynamics._ |
| struct | [**GeocentricAxes**](structastrea_1_1astro_1_1GeocentricAxes.md) &lt;\_name\_&gt;<br> |
| struct | [**GeocentricCoordinateTimeClock**](structastrea_1_1astro_1_1GeocentricCoordinateTimeClock.md) <br>_A clock implementation for_ [_**Geocentric**_](classastrea_1_1astro_1_1Geocentric.md) _Coordinate Time (TCG)._ |
| class | [**Geodetic**](classastrea_1_1astro_1_1Geodetic.md) &lt;\_body\_&gt;<br>_Class representing a_ [_**Geodetic**_](classastrea_1_1astro_1_1Geodetic.md) _state vector in astrodynamics._ |
| class | [**HarrisPriesterAtmosphere**](classastrea_1_1astro_1_1HarrisPriesterAtmosphere.md) <br>_The Harris-Priester atmospheric model for Earth._  |
| class | [**ImpulsiveBurn**](classastrea_1_1astro_1_1ImpulsiveBurn.md) <br>_A class representing an impulsive burn_ [_**Event**_](classastrea_1_1astro_1_1Event.md) _. It triggers when the true anomaly wraps around (i.e. at perigee), and applies the total impulsive delta-v from all thrusters to the vehicle in the velocity direction._ |
| class | [**InertiaTensor**](classastrea_1_1astro_1_1InertiaTensor.md) &lt;\_frame\_&gt;<br>_A class representing an inertia matrix in the astrea astro platform._  |
| class | [**Integrator**](classastrea_1_1astro_1_1Integrator.md) <br>[_**Integrator**_](classastrea_1_1astro_1_1Integrator.md) _class for numerical propagation of orbital mechanics problems._ |
| struct | [**IntegratorSettings**](structastrea_1_1astro_1_1IntegratorSettings.md) <br>_Settings shared by every integrator._  |
| class | [**Interval**](classastrea_1_1astro_1_1Interval.md) <br>_Represents a time interval with a start and end time._  |
| struct | [**IsCompatibleElementMatrixImpl**](structastrea_1_1astro_1_1IsCompatibleElementMatrixImpl.md) &lt;typename T1, typename T2&gt;<br>_Helper struct to determine if two ElementMatrices are compatible for operations._  |
| struct | [**IsCompatibleElementMatrixImpl&lt; ElementMatrix&lt; n\_row, n\_col, elements... &gt;, ElementMatrix&lt; n\_row\_u, n\_col\_u, elements\_u... &gt; &gt;**](structastrea_1_1astro_1_1IsCompatibleElementMatrixImpl_3_01ElementMatrix_3_01n__row_00_01n__col_48e062debeff01117e89cd31bdb30c6b.md) &lt;n\_row, n\_col, n\_row\_u, n\_col\_u, elements, elements\_u&gt;<br>_Specialization of_ [_**IsCompatibleElementMatrixImpl**_](structastrea_1_1astro_1_1IsCompatibleElementMatrixImpl.md) _for two_[_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _types._ |
| struct | [**IsElementMatrixT**](structastrea_1_1astro_1_1IsElementMatrixT.md) &lt;typename T&gt;<br>_Helper struct to check if a type is an_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
| struct | [**IsElementMatrixT&lt; ElementMatrix&lt; R, C, Es... &gt; &gt;**](structastrea_1_1astro_1_1IsElementMatrixT_3_01ElementMatrix_3_01R_00_01C_00_01Es_8_8_8_01_4_01_4.md) &lt;R, C, Es&gt;<br>_Specialization of_ [_**IsElementMatrixT**_](structastrea_1_1astro_1_1IsElementMatrixT.md) _for_[_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _types._ |
| class | [**J2MeanVop**](classastrea_1_1astro_1_1J2MeanVop.md) <br>_Class implementing the J2 Mean VOP equations of motion._  |
| class | [**JacchiaRobertsAtmosphere**](classastrea_1_1astro_1_1JacchiaRobertsAtmosphere.md) <br>_The Jaccia-Roberts atmospheric model for Earth._  |
| class | [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) <br>_Wrapper class representing a_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _matrix._ |
| class | [**JacobianBase**](classastrea_1_1astro_1_1JacobianBase.md) &lt;typename State\_T&gt;<br> |
| struct | [**JacobianBaseImpl**](structastrea_1_1astro_1_1JacobianBaseImpl.md) &lt;typename Derived\_T, typename Array\_T&gt;<br> |
| struct | [**JacobianBaseImpl&lt; Derived\_T, ElementMatrix&lt; \_size\_, \_size\_, Elements\_T... &gt; &gt;**](structastrea_1_1astro_1_1JacobianBaseImpl_3_01Derived__T_00_01ElementMatrix_3_01__size___00_01__7102800b785b6121974294023b502ee5.md) &lt;typename Derived\_T, \_size\_, Elements\_T&gt;<br> |
| struct | [**JplEphemerisTable**](structastrea_1_1astro_1_1JplEphemerisTable.md) <br>_Base class for any JPL_ [_**CelestialBody**_](structastrea_1_1astro_1_1CelestialBody.md) _table._ |
| struct | [**JulianDateClock**](structastrea_1_1astro_1_1JulianDateClock.md) <br>_A clock implementation for Julian Dates._  |
| class | [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) &lt;\_frame\_&gt;<br>_The_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _class represents the_[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _orbital elements._ |
| class | [**KeplerianPartial**](classastrea_1_1astro_1_1KeplerianPartial.md) &lt;\_frame\_&gt;<br>_Class representing a partial derivative of a_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state vector._ |
| class | [**KeplerianVop**](classastrea_1_1astro_1_1KeplerianVop.md) <br>_Class implementing the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _VOP equations of motion._ |
| class | [**LambertSolver**](classastrea_1_1astro_1_1LambertSolver.md) <br>_Class for solving Lambert's problem._  |
| class | [**LegendreCache**](classastrea_1_1astro_1_1LegendreCache.md) &lt;\_body\_, \_degree\_, \_order\_&gt;<br>_Class to cache Legendre polynomial coefficients for a given celestial_ _body_ _, degree, and order._ |
| class | [**MeanDelaunay**](classastrea_1_1astro_1_1MeanDelaunay.md) &lt;\_frame\_, \_theory\_&gt;<br>_The_ [_**MeanDelaunay**_](classastrea_1_1astro_1_1MeanDelaunay.md) _class represents mean Delaunay canonical elements._ |
| class | [**MeanDsstEquinoctial**](classastrea_1_1astro_1_1MeanDsstEquinoctial.md) &lt;\_frame\_, \_theory\_&gt;<br>_The_ [_**MeanDsstEquinoctial**_](classastrea_1_1astro_1_1MeanDsstEquinoctial.md) _class represents mean equinoctial elements in the convention of the Draper Semianalytical Satellite Theory (Broucke and Cefola)._ |
| class | [**MeanElementHistory**](classastrea_1_1astro_1_1MeanElementHistory.md) <br>_Mean element sets in increasing epoch order, from a_ [_**MeanElementIntegrator**_](classastrea_1_1astro_1_1MeanElementIntegrator.md) _._ |
| class | [**MeanElementIntegrator**](classastrea_1_1astro_1_1MeanElementIntegrator.md) <br>_Integrates mean (orbit-averaged) element sets with averaged equations of motion._  |
| class | [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) <br>_Mean (orbit-averaged) elements at an epoch._  |
| class | [**MeanElementSetPartial**](classastrea_1_1astro_1_1MeanElementSetPartial.md) <br>_The time derivative of a mean element set._  |
| class | [**MeanElementsInterface**](classastrea_1_1astro_1_1MeanElementsInterface.md) &lt;typename Derived\_T, \_frame\_, \_theory\_, Elements\_T&gt;<br>_Base class for mean orbital element sets._  |
| class | [**MeanEquinoctial**](classastrea_1_1astro_1_1MeanEquinoctial.md) &lt;\_frame\_, \_theory\_&gt;<br>_The_ [_**MeanEquinoctial**_](classastrea_1_1astro_1_1MeanEquinoctial.md) _class represents mean equinoctial orbital elements._ |
| class | [**MeanEquinoctialPartial**](classastrea_1_1astro_1_1MeanEquinoctialPartial.md) &lt;\_frame\_, \_theory\_&gt;<br>_Class representing the rates of a_ [_**MeanEquinoctial**_](classastrea_1_1astro_1_1MeanEquinoctial.md) _element set._ |
| class | [**MeanKeplerian**](classastrea_1_1astro_1_1MeanKeplerian.md) &lt;\_frame\_, \_theory\_&gt;<br>_The_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _class represents mean_[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _orbital elements._ |
| class | [**MeanKeplerianPartial**](classastrea_1_1astro_1_1MeanKeplerianPartial.md) &lt;\_frame\_, \_theory\_&gt;<br>_Class representing the rates of a_ [_**MeanKeplerian**_](classastrea_1_1astro_1_1MeanKeplerian.md) _element set._ |
| class | [**MeanMotionKeplerian**](classastrea_1_1astro_1_1MeanMotionKeplerian.md) &lt;\_frame\_, \_theory\_&gt;<br>_The_ [_**MeanMotionKeplerian**_](classastrea_1_1astro_1_1MeanMotionKeplerian.md) _class represents mean_[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _elements with the mean motion in place of the semimajor axis._ |
| class | [**MeanNonsingular**](classastrea_1_1astro_1_1MeanNonsingular.md) &lt;\_frame\_, \_theory\_&gt;<br>_The_ [_**MeanNonsingular**_](classastrea_1_1astro_1_1MeanNonsingular.md) _class represents mean nonsingular orbital elements._ |
| class | [**MeanPoincare**](classastrea_1_1astro_1_1MeanPoincare.md) &lt;\_frame\_, \_theory\_&gt;<br>_The_ [_**MeanPoincare**_](classastrea_1_1astro_1_1MeanPoincare.md) _class represents mean Poincaré canonical elements._ |
| class | [**NBodyForce**](classastrea_1_1astro_1_1NBodyForce.md) &lt;bodies&gt;<br>_Class to compute the gravitational force due to multiple celestial bodies._  |
| class | [**Nrlmsise00Atmosphere**](classastrea_1_1astro_1_1Nrlmsise00Atmosphere.md) <br> |
| class | [**NullEvent**](classastrea_1_1astro_1_1NullEvent.md) <br>_A class representing a null_ [_**Event**_](classastrea_1_1astro_1_1Event.md) _in the astrea astro platform. This class is used as a placeholder for Events that do not have a defined state or mass._ |
| class | [**NullVehicle**](classastrea_1_1astro_1_1NullVehicle.md) <br>_A class representing a null vehicle in the astrea astro platform. This class is used as a placeholder for vehicles that do not have a defined state or mass._  |
| class | [**NumericallyAveragedEquationsOfMotion**](classastrea_1_1astro_1_1NumericallyAveragedEquationsOfMotion.md) <br>_Averages the Gauss variational equations of any force model (and the vehicle's thrust) over one orbit._  |
| class | [**OblatenessForce**](classastrea_1_1astro_1_1OblatenessForce.md) &lt;\_body\_, \_degree\_, \_order\_&gt;<br>_Class to compute the gravitational force due to the oblateness of a celestial_ _body_ _._ |
| class | [**OrbitalElementPartials**](classastrea_1_1astro_1_1OrbitalElementPartials.md) <br>_Class representing partial derivatives of orbital elements._  |
| class | [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) <br>_Class representing a set of orbital elements._  |
| class | [**OrbitalElementsInterface**](classastrea_1_1astro_1_1OrbitalElementsInterface.md) &lt;typename Derived\_T, Elements\_T&gt;<br> |
| struct | [**Origin**](structastrea_1_1astro_1_1Origin.md) &lt;mp\_units::symbol\_text, auto...&gt;<br> |
| struct | [**Origin&lt; \_name\_ &gt;**](structastrea_1_1astro_1_1Origin_3_01__name___01_4.md) &lt;\_name\_&gt;<br> |
| struct | [**Origin&lt; \_name\_, \_parent\_ &gt;**](structastrea_1_1astro_1_1Origin_3_01__name___00_01__parent___01_4.md) &lt;\_name\_, \_parent\_&gt;<br> |
| class | [**OsculatingDsstCoordinates**](classastrea_1_1astro_1_1OsculatingDsstCoordinates.md) &lt;\_frame\_&gt;<br>_An osculating state in the direct DSST equinoctial coordinates, in a given frame._  |
| class | [**Payload**](classastrea_1_1astro_1_1Payload.md) &lt;class Payload\_T, class PayloadParameters\_T&gt;<br>[_**Payload**_](classastrea_1_1astro_1_1Payload.md) _class representing a payload on a platform._ |
| class | [**PayloadParameters**](classastrea_1_1astro_1_1PayloadParameters.md) <br>_Class for storing and managing payload parameters._  |
| class | [**PayloadPlatform**](classastrea_1_1astro_1_1PayloadPlatform.md) &lt;class Payload\_T&gt;<br>_The_ [_**PayloadPlatform**_](classastrea_1_1astro_1_1PayloadPlatform.md) _class represents a platform that can have payloads attached to it. It provides methods to attach payloads and retrieve the list of attached payloads._ |
| struct | [**Perturbation**](structastrea_1_1astro_1_1Perturbation.md) <br>_Struct to hold the results of a perturbation force computation, including both acceleration and torque._  |
| class | [**PerturbingForce**](classastrea_1_1astro_1_1PerturbingForce.md) <br>_Abstract base class for force models in astrodynamics._  |
| class | [**Plane**](classastrea_1_1astro_1_1Plane.md) &lt;class Spacecraft\_T&gt;<br>_A_ [_**Plane**_](classastrea_1_1astro_1_1Plane.md) _is a collection of_[_**Spacecraft**_](classastrea_1_1astro_1_1Spacecraft.md) _that share the same orbital elements._ |
| struct | [**PrimaryFrameSelection**](structastrea_1_1astro_1_1PrimaryFrameSelection.md) &lt;typename&gt;<br>_Compile-time selection of astrea's primary inertial frame._  |
| class | [**ProfiledThrustVehicle**](classastrea_1_1astro_1_1ProfiledThrustVehicle.md) <br>_A spacecraft that also flies a piecewise-constant thrust profile._  |
| class | [**Quaternion**](classastrea_1_1astro_1_1Quaternion.md) &lt;\_in\_frame\_, \_out\_frame\_&gt;<br>_Class representing a quaternion for attitude rotations between frames._  |
| class | [**QuaternionPartial**](classastrea_1_1astro_1_1QuaternionPartial.md) &lt;\_in\_frame\_, \_out\_frame\_&gt;<br>_Class representing the partial derivative of a quaternion with respect to time, used for integration._  |
| struct | [**ReferenceAxes**](structastrea_1_1astro_1_1ReferenceAxes.md) &lt;\_name\_&gt;<br> |
| class | [**RungeKuttaIntegrator**](classastrea_1_1astro_1_1RungeKuttaIntegrator.md) &lt;class Derived, class Value, class Rate&gt;<br>_Adaptive (or fixed-step) explicit Runge-Kutta integration of a strongly-typed value._  |
| class | [**Schedule**](classastrea_1_1astro_1_1Schedule.md) <br>_A class representing a_ [_**Schedule**_](classastrea_1_1astro_1_1Schedule.md) _in the astrea astro library. The_[_**Schedule**_](classastrea_1_1astro_1_1Schedule.md) _is responsible for scheduling and managing Events that are set to trigger at specific Dates during propagation._ |
| class | [**Shell**](classastrea_1_1astro_1_1Shell.md) &lt;class Spacecraft\_T&gt;<br>_A_ [_**Shell**_](classastrea_1_1astro_1_1Shell.md) _is a collection of planes, each containing a set of_[_**Spacecraft**_](classastrea_1_1astro_1_1Spacecraft.md) _. It is used to represent sub-constellations of satellites in orbit._ |
| struct | [**SolarFluxData**](structastrea_1_1astro_1_1SolarFluxData.md) <br>_Struct to hold solar flux data._  |
| class | [**SolarRadiationPressure**](classastrea_1_1astro_1_1SolarRadiationPressure.md) <br>_Class to compute the solar radiation pressure force on a spacecraft._  |
| class | [**SpaceWeatherData**](classastrea_1_1astro_1_1SpaceWeatherData.md) <br>_Class to hold space weather data read from a file._  |
| struct | [**SpaceWeatherParameters**](structastrea_1_1astro_1_1SpaceWeatherParameters.md) <br>_Struct to hold space weather parameters for a specific date._  |
| class | [**SpaceWeatherProvider**](classastrea_1_1astro_1_1SpaceWeatherProvider.md) <br>_Lightweight provider that shares an immutable space weather data snapshot. Using this layer of abstraction for now to enable data hot-swapping in the future if needed._  |
| class | [**Spacecraft**](classastrea_1_1astro_1_1Spacecraft.md) <br>_A class representing a spacecraft in the astrea astro platform. This class encapsulates the properties of a spacecraft, including its mass, dynamic coefficients, and surface areas._  |
| class | [**Spherical**](classastrea_1_1astro_1_1Spherical.md) &lt;\_body\_&gt;<br>_Class representing a_ [_**Spherical**_](classastrea_1_1astro_1_1Spherical.md) _state vector in astrodynamics._ |
| class | [**State**](classastrea_1_1astro_1_1State.md) <br>_Class representing the state of an astronomical object. This class encapsulates the orbital elements, epoch, and the astrodynamics system that the state belongs to. It also optionally includes the attitude of the object as a quaternion._  |
| class | [**StateHistory**](classastrea_1_1astro_1_1StateHistory.md) <br>_Class to manage the history of states for an object over date._  |
| class | [**StatePartial**](classastrea_1_1astro_1_1StatePartial.md) <br> |
| struct | [**StateSpec**](structastrea_1_1astro_1_1StateSpec.md) &lt;typename OrbitalElements\_T, typename Attitude\_T, typename UserDefinedElements\_T&gt;<br> |
| class | [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) <br>_Wrapper class representing a state transition matrix (STM)._  |
| class | [**StateTransitionMatrixRate**](classastrea_1_1astro_1_1StateTransitionMatrixRate.md) <br> |
| struct | [**StepEventOutcome**](structastrea_1_1astro_1_1StepEventOutcome.md) <br>_What an integrator's event hook reports before each step._  |
| struct | [**StepWatcher**](structastrea_1_1astro_1_1StepWatcher.md) <br>_Function wrapper class for watching the state of the integrator at each step. This can be used for plotting or logging the state during propagation._  |
| class | [**StmBase**](classastrea_1_1astro_1_1StmBase.md) &lt;typename State\_T&gt;<br> |
| struct | [**StmBaseImpl**](structastrea_1_1astro_1_1StmBaseImpl.md) &lt;typename Derived\_T, typename Array\_T&gt;<br> |
| struct | [**StmBaseImpl&lt; Derived\_T, ElementMatrix&lt; \_size\_, \_size\_, Elements\_T... &gt; &gt;**](structastrea_1_1astro_1_1StmBaseImpl_3_01Derived__T_00_01ElementMatrix_3_01__size___00_01__size_4928c85075a9dc6657ee58df6adfd334.md) &lt;typename Derived\_T, \_size\_, Elements\_T&gt;<br> |
| class | [**StmRateBase**](classastrea_1_1astro_1_1StmRateBase.md) &lt;typename State\_T&gt;<br> |
| struct | [**SynodicAxis**](structastrea_1_1astro_1_1SynodicAxis.md) &lt;\_primary\_, \_secondary\_&gt;<br>[_**Axis**_](structastrea_1_1astro_1_1Axis.md) _defined by the line connecting two celestial bodies and the plane of motion of the secondary around the primary._ |
| struct | [**SynodicFrame**](structastrea_1_1astro_1_1SynodicFrame.md) &lt;\_name\_, \_origin\_, \_primary\_, \_secondary\_&gt;<br>_Synodic frame defined by the line connecting two celestial bodies and the plane of motion of the secondary around the primary._  |
| struct | [**TerrestrialTimeClock**](structastrea_1_1astro_1_1TerrestrialTimeClock.md) <br>_A clock implementation for Terrestrial Time (TT)._  |
| struct | [**ThrustArc**](structastrea_1_1astro_1_1ThrustArc.md) <br>_A constant-acceleration thrust arc centred on a point of the orbit._  |
| struct | [**ThrustInterval**](structastrea_1_1astro_1_1ThrustInterval.md) <br>_A window of constant thrust acceleration with a constant direction in the local orbital frame._  |
| class | [**ThrustProfile**](classastrea_1_1astro_1_1ThrustProfile.md) <br>_A time-ordered set of non-overlapping constant-thrust intervals; no thrust outside them._  |
| class | [**Thruster**](classastrea_1_1astro_1_1Thruster.md) <br>[_**Thruster**_](classastrea_1_1astro_1_1Thruster.md) _class representing a thruster on a platform._ |
| class | [**ThrusterParameters**](classastrea_1_1astro_1_1ThrusterParameters.md) <br>_Class for storing and managing thruster parameters._  |
| struct | [**TopocentricFrame**](structastrea_1_1astro_1_1TopocentricFrame.md) &lt;\_name\_, \_parent\_, \_lat\_, \_lon\_, \_alt\_&gt;<br>_A frame that is topocentric to a given body, defined relative to some body-fixed frame by a specific latitude, longitude, and altitude._  |
| class | [**TurnThrustersOff**](classastrea_1_1astro_1_1TurnThrustersOff.md) <br>_A class representing a_ [_**TurnThrustersOff**_](classastrea_1_1astro_1_1TurnThrustersOff.md) __[_**Event**_](classastrea_1_1astro_1_1Event.md) _in the astrea astro platform. This class is used as a placeholder for Events that do not have a defined state or mass._ |
| class | [**TurnThrustersOn**](classastrea_1_1astro_1_1TurnThrustersOn.md) <br>_A class representing a_ [_**TurnThrustersOn**_](classastrea_1_1astro_1_1TurnThrustersOn.md) __[_**Event**_](classastrea_1_1astro_1_1Event.md) _in the astrea astro platform. This class is used as a placeholder for Events that do not have a defined state or mass._ |
| class | [**TwoBody**](classastrea_1_1astro_1_1TwoBody.md) <br>_Class implementing the Two Body equations of motion._  |
| class | [**TwoLineElements**](classastrea_1_1astro_1_1TwoLineElements.md) <br>_Class representing the two-line element (TLE) format for orbital data._  |
| struct | [**UT1Clock**](structastrea_1_1astro_1_1UT1Clock.md) <br>_A clock implementation for Universal Time (UT1)._  |
| class | [**UserDefinedState**](classastrea_1_1astro_1_1UserDefinedState.md) <br>_Type-erased wrapper for user-defined state extensions._  |
| class | [**UserDefinedStatePartial**](classastrea_1_1astro_1_1UserDefinedStatePartial.md) <br>_Type-erased wrapper for user-defined state partial extensions._  |
| class | [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) <br>_A class representing a vehicle in the astrea astro platform. This class serves as a base for user-defined vehicles and provides a common interface._  |
| struct | [**ems**](structastrea_1_1astro_1_1ems.md) <br> |
| struct | [**is\_cartesian\_vector**](structastrea_1_1astro_1_1is__cartesian__vector.md) &lt;class T&gt;<br> |
| struct | [**is\_cartesian\_vector&lt; CartesianVector&lt; Value\_T, frame &gt; &gt;**](structastrea_1_1astro_1_1is__cartesian__vector_3_01CartesianVector_3_01Value__T_00_01frame_01_4_01_4.md) &lt;class Value\_T, frame&gt;<br> |
| struct | [**uniform\_element\_array\_impl**](structastrea_1_1astro_1_1uniform__element__array__impl.md) &lt;size, typename Element\_T, typename Seq&gt;<br> |
| struct | [**uniform\_element\_array\_impl&lt; size, Element\_T, std::index\_sequence&lt; I... &gt; &gt;**](structastrea_1_1astro_1_1uniform__element__array__impl_3_01size_00_01Element__T_00_01std_1_1inde505323003a2db73f98650448953019ea.md) &lt;size, typename Element\_T, I&gt;<br> |


## Public Types

| Type | Name |
| ---: | :--- |
| typedef [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Acceleration, frame &gt; | [**AccelerationVector**](#typedef-accelerationvector)  <br>_Type alias for a vector representing acceleration in 3D space._  |
| enum [**EnumType**](namespaceastrea_1_1astro.md#typedef-enumtype) | [**ArcCentre**](#enum-arccentre)  <br>_Where on the orbit a thrust arc is centred._  |
| typedef std::tuple&lt; std::decay\_t&lt; decltype(frames::primary)&gt; &gt; | [**AutomaticallyRegisteredFrames**](#typedef-automaticallyregisteredframes)  <br>_The built-in set of_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _frames known to astrea._ |
| typedef [**MeanDsstEquinoctial**](classastrea_1_1astro_1_1MeanDsstEquinoctial.md)&lt; frames::primary, MeanElementTheory::DSST &gt; | [**AveragedElements**](#typedef-averagedelements)  <br>_The mean element set integrated by averaged propagation: DSST mean equinoctial elements in the primary frame._  |
| typedef [**BarycentricCoordinateTimeClock::time\_point**](structastrea_1_1astro_1_1BarycentricCoordinateTimeClock.md#typedef-time_point) | [**BarycentricCoordinateTime**](#typedef-barycentriccoordinatetime)  <br>_A type alias for Barycentric Coordinate Time time points._  |
| typedef std::chrono::time\_point&lt; [**BarycentricCoordinateTimeClock**](structastrea_1_1astro_1_1BarycentricCoordinateTimeClock.md), Duration &gt; | [**BarycentricCoordinateTimePoint**](#typedef-barycentriccoordinatetimepoint)  <br>_A time point type for Barycentric Coordinate Time, using the_ [_**BarycentricCoordinateTimeClock**_](structastrea_1_1astro_1_1BarycentricCoordinateTimeClock.md) _._ |
| typedef [**BarycentricDynamicalTimeClock::time\_point**](structastrea_1_1astro_1_1BarycentricDynamicalTimeClock.md#typedef-time_point) | [**BarycentricDynamicalTime**](#typedef-barycentricdynamicaltime)  <br>_A type alias for Barycentric Dynamical Time time points._  |
| typedef std::chrono::time\_point&lt; [**BarycentricDynamicalTimeClock**](structastrea_1_1astro_1_1BarycentricDynamicalTimeClock.md), Duration &gt; | [**BarycentricDynamicalTimePoint**](#typedef-barycentricdynamicaltimepoint)  <br>_A time point type for Barycentric Dynamical Time, using the_ [_**BarycentricDynamicalTimeClock**_](structastrea_1_1astro_1_1BarycentricDynamicalTimeClock.md) _._ |
| typedef [**AngularVelocities**](classastrea_1_1astro_1_1AngularVelocities.md)&lt; [**frames::dynamic::body**](structastrea_1_1astro_1_1frames_1_1dynamic_1_1body.md), [**frames::earth::icrf**](structastrea_1_1astro_1_1frames_1_1earth_1_1icrf.md) &gt; | [**BodyAngleVelocities**](#typedef-bodyanglevelocities)  <br>_Type alias for a ICRF-&gt;body angle sequence velocity._  |
| typedef [**EulerAngles**](classastrea_1_1astro_1_1EulerAngles.md)&lt; RotationSequence::ZXZ, RotationType::INTRINSIC, [**frames::dynamic::body**](structastrea_1_1astro_1_1frames_1_1dynamic_1_1body.md), [**frames::earth::icrf**](structastrea_1_1astro_1_1frames_1_1earth_1_1icrf.md) &gt; | [**BodyAngles**](#typedef-bodyangles)  <br>_Type alias for a ICRF-&gt;body angle sequence._  |
| typedef [**AngularAccelerations**](classastrea_1_1astro_1_1AngularAccelerations.md)&lt; [**frames::dynamic::body**](structastrea_1_1astro_1_1frames_1_1dynamic_1_1body.md), [**frames::earth::icrf**](structastrea_1_1astro_1_1frames_1_1earth_1_1icrf.md) &gt; | [**BodyAngularAcceleration**](#typedef-bodyangularacceleration)  <br>_Type alias for a ICRF-&gt;body angle sequence acceleration._  |
| typedef [**Quaternion**](classastrea_1_1astro_1_1Quaternion.md)&lt; [**frames::dynamic::body**](structastrea_1_1astro_1_1frames_1_1dynamic_1_1body.md), [**frames::earth::icrf**](structastrea_1_1astro_1_1frames_1_1earth_1_1icrf.md) &gt; | [**BodyQuaternion**](#typedef-bodyquaternion)  <br>_Type alias for a ICRF-&gt;body quaternion._  |
| typedef [**QuaternionPartial**](classastrea_1_1astro_1_1QuaternionPartial.md)&lt; [**frames::dynamic::body**](structastrea_1_1astro_1_1frames_1_1dynamic_1_1body.md), [**frames::earth::icrf**](structastrea_1_1astro_1_1frames_1_1earth_1_1icrf.md) &gt; | [**BodyQuaternionRate**](#typedef-bodyquaternionrate)  <br>_Type alias for a ICRF-&gt;body quaternion derivative._  |
| typedef [**CircularRestrictedThreeBodyProblem**](classastrea_1_1astro_1_1CircularRestrictedThreeBodyProblem.md) | [**CR3BP**](#typedef-cr3bp)  <br> |
| typedef [**CovarianceBase**](classastrea_1_1astro_1_1CovarianceBase.md)&lt; [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md)&lt; \_frame\_ &gt; &gt; | [**CartesianCovariance**](#typedef-cartesiancovariance)  <br>_Type alias for a_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _covariance matrix in a given frame._ |
| typedef [**CovarianceRateBase**](classastrea_1_1astro_1_1CovarianceRateBase.md)&lt; [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md)&lt; \_frame\_ &gt; &gt; | [**CartesianCovarianceRate**](#typedef-cartesiancovariancerate)  <br>_Type alias for a_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _covariance matrix in a given frame._ |
| typedef [**JacobianBase**](classastrea_1_1astro_1_1JacobianBase.md)&lt; [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md)&lt; \_frame\_ &gt; &gt; | [**CartesianJacobian**](#typedef-cartesianjacobian)  <br>_Type alias for a_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) __[_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _matrix in a given frame._ |
| typedef [**StmBase**](classastrea_1_1astro_1_1StmBase.md)&lt; [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md)&lt; \_frame\_ &gt; &gt; | [**CartesianStm**](#typedef-cartesianstm)  <br>_Type alias for a_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state transition matrix in a given frame._ |
| typedef [**StmRateBase**](classastrea_1_1astro_1_1StmRateBase.md)&lt; [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md)&lt; \_frame\_ &gt; &gt; | [**CartesianStmRate**](#typedef-cartesianstmrate)  <br>_Type alias for a_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state transition matrix in a given frame._ |
| enum [**EnumType**](namespaceastrea_1_1astro.md#typedef-enumtype) | [**CelestialBodyType**](#enum-celestialbodytype)  <br>_Celestial body types._  |
| typedef std::tuple&lt; mp\_units::quantity&lt; mp\_units::si::unit\_symbols::rad/(astrea::units::unit\_symbols::jc \*astrea::units::unit\_symbols::jc)&gt;, mp\_units::quantity&lt; mp\_units::si::unit\_symbols::rad &gt;, mp\_units::quantity&lt; mp\_units::si::unit\_symbols::rad &gt;, mp\_units::quantity&lt; mp\_units::si::unit\_symbols::rad/astrea::units::unit\_symbols::jc &gt; &gt; | [**CoefficientPack**](#typedef-coefficientpack)  <br>_Type alias for a tuple of linear expansion coefficients._  |
| enum  | [**Coordinate**](#enum-coordinate)  <br> |
| typedef typename [**detail::tuple\_to\_variant**](structastrea_1_1astro_1_1detail_1_1tuple__to__variant.md)&lt; typename [**detail::multi\_tuple\_cat**](structastrea_1_1astro_1_1detail_1_1multi__tuple__cat.md)&lt; typename [**detail::apply\_nttp\_template**](structastrea_1_1astro_1_1detail_1_1apply__nttp__template.md)&lt; [**CartesianCovarianceRate**](namespaceastrea_1_1astro.md#typedef-cartesiancovariancerate), [**detail::AllRegisteredFrames**](namespaceastrea_1_1astro_1_1detail.md#typedef-allregisteredframes) &gt;::type, typename [**detail::apply\_nttp\_template**](structastrea_1_1astro_1_1detail_1_1apply__nttp__template.md)&lt; FrameIndexedTypes, [**detail::AllRegisteredFrames**](namespaceastrea_1_1astro_1_1detail.md#typedef-allregisteredframes) &gt;::type... &gt;::type &gt;::type | [**CovarianceRateVariant**](#typedef-covarianceratevariant)  <br>_Type alias for a variant type that can hold any of the covariance matrix types._  |
| typedef typename [**detail::tuple\_to\_variant**](structastrea_1_1astro_1_1detail_1_1tuple__to__variant.md)&lt; typename [**detail::multi\_tuple\_cat**](structastrea_1_1astro_1_1detail_1_1multi__tuple__cat.md)&lt; typename [**detail::apply\_nttp\_template**](structastrea_1_1astro_1_1detail_1_1apply__nttp__template.md)&lt; [**CartesianCovariance**](namespaceastrea_1_1astro.md#typedef-cartesiancovariance), [**detail::AllRegisteredFrames**](namespaceastrea_1_1astro_1_1detail.md#typedef-allregisteredframes) &gt;::type, typename [**detail::apply\_nttp\_template**](structastrea_1_1astro_1_1detail_1_1apply__nttp__template.md)&lt; FrameIndexedTypes, [**detail::AllRegisteredFrames**](namespaceastrea_1_1astro_1_1detail.md#typedef-allregisteredframes) &gt;::type... &gt;::type &gt;::type | [**CovarianceVariant**](#typedef-covariancevariant)  <br>_Type alias for a variant type that can hold any of the covariance matrix types._  |
| typedef [**DirectionCosineMatrix**](structastrea_1_1astro_1_1DirectionCosineMatrix.md)&lt; \_in\_frame\_, \_out\_frame\_ &gt; | [**DCM**](#typedef-dcm)  <br>_Alias for_ [_**DirectionCosineMatrix**_](structastrea_1_1astro_1_1DirectionCosineMatrix.md) _with a specific output frame type._ |
| typedef [**DirectionCosineMatrixAccel**](structastrea_1_1astro_1_1DirectionCosineMatrixAccel.md)&lt; \_in\_frame\_, \_out\_frame\_ &gt; | [**DcmAccel**](#typedef-dcmaccel)  <br>_Alias for_ [_**DirectionCosineMatrixAccel**_](structastrea_1_1astro_1_1DirectionCosineMatrixAccel.md) _with a specific output frame type._ |
| typedef [**DirectionCosineMatrixRate**](structastrea_1_1astro_1_1DirectionCosineMatrixRate.md)&lt; \_in\_frame\_, \_out\_frame\_ &gt; | [**DcmRate**](#typedef-dcmrate)  <br>_Alias for_ [_**DirectionCosineMatrixRate**_](structastrea_1_1astro_1_1DirectionCosineMatrixRate.md) _with a specific output frame type._ |
| typedef [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Unitless, frame &gt; | [**Direction**](#typedef-direction)  <br>_Type alias for a vector representing unit vectors in 3D space._  |
| enum  | [**EarthAtmosphereModel**](#enum-earthatmospheremodel)  <br>_Enumeration of supported Earth atmosphere models._  |
| typedef [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md)&lt; size, 1, Elements\_T... &gt; | [**ElementArray**](#typedef-elementarray)  <br>_Type representing a column vector of elements._  |
| typedef uint32\_t | [**EnumType**](#typedef-enumtype)  <br>_Type definition for enumeration types._  |
| typedef [**CovarianceBase**](classastrea_1_1astro_1_1CovarianceBase.md)&lt; [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md)&lt; \_frame\_ &gt; &gt; | [**EquinoctialCovariance**](#typedef-equinoctialcovariance)  <br>_Type alias for an_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _covariance matrix in a given frame._ |
| typedef [**CovarianceRateBase**](classastrea_1_1astro_1_1CovarianceRateBase.md)&lt; [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md)&lt; \_frame\_ &gt; &gt; | [**EquinoctialCovarianceRate**](#typedef-equinoctialcovariancerate)  <br>_Type alias for an_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _covariance matrix in a given frame._ |
| typedef [**JacobianBase**](classastrea_1_1astro_1_1JacobianBase.md)&lt; [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md)&lt; \_frame\_ &gt; &gt; | [**EquinoctialJacobian**](#typedef-equinoctialjacobian)  <br>_Type alias for an_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) __[_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _matrix in a given frame._ |
| typedef [**StmBase**](classastrea_1_1astro_1_1StmBase.md)&lt; [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md)&lt; \_frame\_ &gt; &gt; | [**EquinoctialStm**](#typedef-equinoctialstm)  <br>_Type alias for an_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state transition matrix in a given frame._ |
| typedef [**StmRateBase**](classastrea_1_1astro_1_1StmRateBase.md)&lt; [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md)&lt; \_frame\_ &gt; &gt; | [**EquinoctialStmRate**](#typedef-equinoctialstmrate)  <br>_Type alias for an_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state transition matrix in a given frame._ |
| enum  | [**EventDirection**](#enum-eventdirection)  <br> |
| typedef [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Force, frame &gt; | [**ForceVector**](#typedef-forcevector)  <br>_Type alias for a vector representing force vectors in 3D space._  |
| enum [**EnumType**](namespaceastrea_1_1astro.md#typedef-enumtype) | [**FrameAxis**](#enum-frameaxis)  <br>_Reference frames axes._  |
| typedef std::chrono::time\_point&lt; [**GeocentricCoordinateTimeClock**](structastrea_1_1astro_1_1GeocentricCoordinateTimeClock.md), Duration &gt; | [**GeocentricCoordinateDateTime**](#typedef-geocentriccoordinatedatetime)  <br>_A time point type for_ [_**Geocentric**_](classastrea_1_1astro_1_1Geocentric.md) _Coordinate Time, using the_[_**GeocentricCoordinateTimeClock**_](structastrea_1_1astro_1_1GeocentricCoordinateTimeClock.md) _._ |
| typedef [**GeocentricCoordinateTimeClock::time\_point**](structastrea_1_1astro_1_1GeocentricCoordinateTimeClock.md#typedef-time_point) | [**GeocentricCoordinateTime**](#typedef-geocentriccoordinatetime)  <br>_A type alias for_ [_**Geocentric**_](classastrea_1_1astro_1_1Geocentric.md) _Coordinate Time time points._ |
| typedef typename [**detail::tuple\_to\_variant**](structastrea_1_1astro_1_1detail_1_1tuple__to__variant.md)&lt; typename [**detail::multi\_tuple\_cat**](structastrea_1_1astro_1_1detail_1_1multi__tuple__cat.md)&lt; typename [**detail::apply\_nttp\_template**](structastrea_1_1astro_1_1detail_1_1apply__nttp__template.md)&lt; [**CartesianJacobian**](namespaceastrea_1_1astro.md#typedef-cartesianjacobian), [**detail::AllRegisteredFrames**](namespaceastrea_1_1astro_1_1detail.md#typedef-allregisteredframes) &gt;::type, typename [**detail::apply\_nttp\_template**](structastrea_1_1astro_1_1detail_1_1apply__nttp__template.md)&lt; FrameIndexedTypes, [**detail::AllRegisteredFrames**](namespaceastrea_1_1astro_1_1detail.md#typedef-allregisteredframes) &gt;::type... &gt;::type &gt;::type | [**JacobianVariant**](#typedef-jacobianvariant)  <br>_Variant type for_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _matrices._ |
| typedef [**JulianDateClock::time\_point**](structastrea_1_1astro_1_1JulianDateClock.md#typedef-time_point) | [**JulianDate**](#typedef-juliandate)  <br>_A type alias for Julian_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _time points._ |
| typedef std::chrono::time\_point&lt; [**JulianDateClock**](structastrea_1_1astro_1_1JulianDateClock.md), Duration &gt; | [**JulianDateTime**](#typedef-juliandatetime)  <br>_A time point type for Julian Dates, using the_ [_**JulianDateClock**_](structastrea_1_1astro_1_1JulianDateClock.md) _._ |
| typedef [**CovarianceBase**](classastrea_1_1astro_1_1CovarianceBase.md)&lt; [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md)&lt; \_frame\_ &gt; &gt; | [**KeplerianCovariance**](#typedef-kepleriancovariance)  <br>_Type alias for a_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _covariance matrix in a given frame._ |
| typedef [**CovarianceRateBase**](classastrea_1_1astro_1_1CovarianceRateBase.md)&lt; [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md)&lt; \_frame\_ &gt; &gt; | [**KeplerianCovarianceRate**](#typedef-kepleriancovariancerate)  <br>_Type alias for a_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _covariance matrix in a given frame._ |
| typedef [**JacobianBase**](classastrea_1_1astro_1_1JacobianBase.md)&lt; [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md)&lt; \_frame\_ &gt; &gt; | [**KeplerianJacobian**](#typedef-keplerianjacobian)  <br>_Type alias for a_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) __[_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _matrix in a given frame._ |
| typedef [**StmBase**](classastrea_1_1astro_1_1StmBase.md)&lt; [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md)&lt; \_frame\_ &gt; &gt; | [**KeplerianStm**](#typedef-keplerianstm)  <br>_Type alias for a_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state transition matrix in a given frame._ |
| typedef [**StmRateBase**](classastrea_1_1astro_1_1StmRateBase.md)&lt; [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md)&lt; \_frame\_ &gt; &gt; | [**KeplerianStmRate**](#typedef-keplerianstmrate)  <br>_Type alias for a_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state transition matrix in a given frame._ |
| enum [**EnumType**](namespaceastrea_1_1astro.md#typedef-enumtype) | [**MeanElementTheory**](#enum-meanelementtheory)  <br>_Mean element theories, i.e. the analytical averaging theory used to derive a set of mean orbital elements._  |
| enum std::uint8\_t | [**MeasurementType**](#enum-measurementtype)  <br>_Enumeration for the type of space weather measurement._  |
| typedef typename [**detail::tuple\_to\_variant**](structastrea_1_1astro_1_1detail_1_1tuple__to__variant.md)&lt; typename [**detail::multi\_tuple\_cat**](structastrea_1_1astro_1_1detail_1_1multi__tuple__cat.md)&lt; typename [**detail::apply\_nttp\_template**](structastrea_1_1astro_1_1detail_1_1apply__nttp__template.md)&lt; [**CartesianPartial**](classastrea_1_1astro_1_1CartesianPartial.md), [**detail::AllRegisteredFrames**](namespaceastrea_1_1astro_1_1detail.md#typedef-allregisteredframes) &gt;::type, typename [**detail::apply\_nttp\_template**](structastrea_1_1astro_1_1detail_1_1apply__nttp__template.md)&lt; FrameIndexedTypes, [**detail::AllRegisteredFrames**](namespaceastrea_1_1astro_1_1detail.md#typedef-allregisteredframes) &gt;::type... &gt;::type &gt;::type | [**OrbitalElementPartialVariant**](#typedef-orbitalelementpartialvariant)  <br> |
| typedef typename [**detail::tuple\_to\_variant**](structastrea_1_1astro_1_1detail_1_1tuple__to__variant.md)&lt; typename [**detail::multi\_tuple\_cat**](structastrea_1_1astro_1_1detail_1_1multi__tuple__cat.md)&lt; typename [**detail::apply\_nttp\_template**](structastrea_1_1astro_1_1detail_1_1apply__nttp__template.md)&lt; [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md), [**detail::AllRegisteredFrames**](namespaceastrea_1_1astro_1_1detail.md#typedef-allregisteredframes) &gt;::type, typename [**detail::apply\_nttp\_template**](structastrea_1_1astro_1_1detail_1_1apply__nttp__template.md)&lt; FrameIndexedTypes, [**detail::AllRegisteredFrames**](namespaceastrea_1_1astro_1_1detail.md#typedef-allregisteredframes) &gt;::type... &gt;::type &gt;::type | [**OrbitalElementVariant**](#typedef-orbitalelementvariant)  <br>_Variant of all frame-indexed element types expanded over every registered frame._  |
| typedef decltype(mp\_units::sqrt(std::declval&lt; SpecificAngularMomentum &gt;())) | [**PoincareMomentum**](#typedef-poincaremomentum)  <br>_The units of the Poincaré momenta ξ, η, p and q, i.e. the square root of a specific angular momentum._  |
| typedef [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Distance, frame &gt; | [**RadiusVector**](#typedef-radiusvector)  <br>_Type alias for a vector representing a radius in 3D space._  |
| enum  | [**RotationSequence**](#enum-rotationsequence)  <br>_Enum representing possible Euler angle sequences._  |
| enum  | [**RotationType**](#enum-rotationtype)  <br>_Enum representing whether the rotation sequence is intrinsic or extrinsic._  |
| typedef [**PrimaryFrameSelection**](structastrea_1_1astro_1_1PrimaryFrameSelection.md)&lt;&gt; | [**SelectedPrimaryFrame**](#typedef-selectedprimaryframe)  <br> |
| enum [**EnumType**](namespaceastrea_1_1astro.md#typedef-enumtype) | [**StepMethod**](#enum-stepmethod)  <br>_Enumeration for different Runge-Kutta stepper methods._  |
| typedef typename [**detail::tuple\_to\_variant**](structastrea_1_1astro_1_1detail_1_1tuple__to__variant.md)&lt; typename [**detail::multi\_tuple\_cat**](structastrea_1_1astro_1_1detail_1_1multi__tuple__cat.md)&lt; typename [**detail::apply\_nttp\_template**](structastrea_1_1astro_1_1detail_1_1apply__nttp__template.md)&lt; [**CartesianStmRate**](namespaceastrea_1_1astro.md#typedef-cartesianstmrate), [**detail::AllRegisteredFrames**](namespaceastrea_1_1astro_1_1detail.md#typedef-allregisteredframes) &gt;::type, typename [**detail::apply\_nttp\_template**](structastrea_1_1astro_1_1detail_1_1apply__nttp__template.md)&lt; FrameIndexedTypes, [**detail::AllRegisteredFrames**](namespaceastrea_1_1astro_1_1detail.md#typedef-allregisteredframes) &gt;::type... &gt;::type &gt;::type | [**StmRateVariant**](#typedef-stmratevariant)  <br>_Variant type for the_ [_**StateTransitionMatrixRate**_](classastrea_1_1astro_1_1StateTransitionMatrixRate.md) _class._ |
| typedef typename [**detail::tuple\_to\_variant**](structastrea_1_1astro_1_1detail_1_1tuple__to__variant.md)&lt; typename [**detail::multi\_tuple\_cat**](structastrea_1_1astro_1_1detail_1_1multi__tuple__cat.md)&lt; typename [**astrea::astro::detail::apply\_nttp\_template**](structastrea_1_1astro_1_1detail_1_1apply__nttp__template.md)&lt; [**CartesianStm**](namespaceastrea_1_1astro.md#typedef-cartesianstm), [**astrea::astro::detail::AllRegisteredFrames**](namespaceastrea_1_1astro_1_1detail.md#typedef-allregisteredframes) &gt;::type, typename [**astrea::astro::detail::apply\_nttp\_template**](structastrea_1_1astro_1_1detail_1_1apply__nttp__template.md)&lt; FrameIndexedTypes, [**astrea::astro::detail::AllRegisteredFrames**](namespaceastrea_1_1astro_1_1detail.md#typedef-allregisteredframes) &gt;::type... &gt;::type &gt;::type | [**StmVariant**](#typedef-stmvariant)  <br>_Type alias for a variant type that can hold any of the state transition matrix types._  |
| enum [**EnumType**](namespaceastrea_1_1astro.md#typedef-enumtype) | [**SystemCenter**](#enum-systemcenter)  <br>_System center types._  |
| typedef std::chrono::time\_point&lt; [**TerrestrialTimeClock**](structastrea_1_1astro_1_1TerrestrialTimeClock.md), Duration &gt; | [**TerrestrialDateTime**](#typedef-terrestrialdatetime)  <br>_A time point type for Terrestrial Time, using the_ [_**TerrestrialTimeClock**_](structastrea_1_1astro_1_1TerrestrialTimeClock.md) _._ |
| typedef [**TerrestrialTimeClock::time\_point**](structastrea_1_1astro_1_1TerrestrialTimeClock.md#typedef-time_point) | [**TerrestrialTime**](#typedef-terrestrialtime)  <br>_A type alias for Terrestrial Time time points._  |
| typedef [**PayloadPlatform**](classastrea_1_1astro_1_1PayloadPlatform.md)&lt; [**Thruster**](classastrea_1_1astro_1_1Thruster.md) &gt; | [**ThrusterPlatform**](#typedef-thrusterplatform)  <br>[_**Thruster**_](classastrea_1_1astro_1_1Thruster.md) _platform type definition._ |
| typedef [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Moment, frame &gt; | [**TorqueVector**](#typedef-torquevector)  <br>_Type alias for a vector representing moment vectors in 3D space._  |
| typedef typename [**uniform\_element\_array\_impl**](structastrea_1_1astro_1_1uniform__element__array__impl.md)&lt; size, Element\_T &gt;::type | [**UniformElementArray**](#typedef-uniformelementarray)  <br>_Type representing a column vector of uniform elements._  |
| typedef std::chrono::time\_point&lt; [**UT1Clock**](structastrea_1_1astro_1_1UT1Clock.md), Duration &gt; | [**UniversalDateTime**](#typedef-universaldatetime)  <br>_A time point type for Universal Time, using the_ [_**UT1Clock**_](structastrea_1_1astro_1_1UT1Clock.md) _._ |
| typedef [**UT1Clock::time\_point**](structastrea_1_1astro_1_1UT1Clock.md#typedef-time_point) | [**UniversalTime**](#typedef-universaltime)  <br>_A type alias for UT1 time points._  |
| typedef [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Velocity, frame &gt; | [**VelocityVector**](#typedef-velocityvector)  <br>_Type alias for a vector representing velocity in 3D space._  |
| typedef std::remove\_cv\_t&lt; std::remove\_reference\_t&lt; T &gt; &gt; | [**remove\_cv\_ref**](#typedef-remove_cv_ref)  <br> |
| typedef decltype(std::tuple\_cat(std::declval&lt; Tuples &gt;()...)) | [**tuple\_cat\_type\_t**](#typedef-tuple_cat_type_t)  <br> |




## Public Attributes

| Type | Name |
| ---: | :--- |
|  bool | [**always\_false**](#variable-always_false)   = `false`<br>_A helper variable template that is always false, used for static\_asserts in templates that should never be instantiated._  |
|  bool | [**is\_cartesian\_vector\_v**](#variable-is_cartesian_vector_v)   = `[**is\_cartesian\_vector**](structastrea_1_1astro_1_1is__cartesian__vector.md)&lt;T&gt;::value`<br> |
|  auto | [**primary**](#variable-primary)  <br> |
|  auto | [**primary\_axes**](#variable-primary_axes)   = `SelectedPrimaryFrame::axis`<br> |
|  auto | [**primary\_body**](#variable-primary_body)   = `SelectedPrimaryFrame::body`<br> |


## Public Static Attributes

| Type | Name |
| ---: | :--- |
|  const [**astro::RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; astro::frames::dynamic::ric &gt; | [**CENTER**](#variable-center)   = `/* multi line expression */`<br> |
|  const int | [**COSINE\_EXPONENT**](#variable-cosine_exponent)   = `4`<br> |
|  const size\_t | [**DEFAULT\_SHELL\_ID**](#variable-default_shell_id)   = `SIZE\_MAX`<br> |
|  const Angle | [**DIURNAL\_LAG**](#variable-diurnal_lag)   = `30.0 \* deg`<br> |
|  const std::map&lt; Altitude, std::tuple&lt; Density, Density &gt; &gt; | [**HARRIS\_PRIESTER\_ATMOSPHERE**](#variable-harris_priester_atmosphere)  <br> |
|  mp\_units::quantity\_point | [**J2K**](#variable-j2k)   = `J2000`<br>_A constant representing the J2000 epoch in Julian_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _format, used as a reference point._ |
|  const std::map&lt; Altitude, std::tuple&lt; Altitude, Density, Altitude &gt; &gt; | [**JACCHIA\_ROBERTS\_ATMOSPHERE**](#variable-jacchia_roberts_atmosphere)   = `/* multi line expression */`<br> |
|  mp\_units::quantity\_point | [**MJDStart**](#variable-mjdstart)   = `MJD0`<br>_A constant representing the start of the Modified Julian_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _epoch._ |
|  const [**astro::RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; astro::frames::dynamic::ric &gt; | [**NADIR\_RIC**](#variable-nadir_ric)   = `/* multi line expression */`<br> |
|  const [**astro::RadiusVector**](namespaceastrea_1_1astro.md#typedef-radiusvector)&lt; astro::frames::dynamic::ric &gt; | [**RADIAL\_RIC**](#variable-radial_ric)   = `/* multi line expression */`<br> |














## Public Functions

| Type | Name |
| ---: | :--- |
|  bool | [**all\_have\_valid\_transformation**](#function-all_have_valid_transformation) () <br> |
|  bool | [**all\_have\_valid\_transformation\_impl**](#function-all_have_valid_transformation_impl) (std::index\_sequence&lt; I... &gt;) <br> |
|  unsigned | [**assign\_id**](#function-assign_id) () <br> |
|  Distance | [**calculate\_geocentric\_radius**](#function-calculate_geocentric_radius) (const Angle & lat) <br>_Calculate the geocentric radius given latitude and Earth's radii._  |
|  Time | [**calculate\_local\_solar\_time**](#function-calculate_local_solar_time) (const [**State**](classastrea_1_1astro_1_1State.md) & state) <br>_Calculate the local solar time for a given state._  |
|  bool | [**check\_all\_bodies\_share\_a\_parent**](#function-check_all_bodies_share_a_parent) () <br>_Checks if all bodies in the pack share the same parent._  |
|  auto | [**compose\_name**](#function-compose_name) () <br>_Helper function to compose the name of a_ [_**FixedOffsetFrame**_](structastrea_1_1astro_1_1FixedOffsetFrame.md) _based on its parent frame's name and its offset values. This generates a descriptive name that includes the parent frame and the specific offsets applied._ |
|  auto | [**compose\_name**](#function-compose_name) () <br>_Helper function to compose the name of a_ [_**FixedOffsetFrame**_](structastrea_1_1astro_1_1FixedOffsetFrame.md) _with ONLY angular offsets based on its parent frame's name and its offset values. This generates a descriptive name that includes the parent frame and the specific angular offsets applied._ |
|  auto | [**compose\_name**](#function-compose_name) () <br>_Helper function to compose the name of a_ [_**FixedOffsetFrame**_](structastrea_1_1astro_1_1FixedOffsetFrame.md) _with both spatial and angular offsets based on its parent frame's name and its offset values. This generates a descriptive name that includes the parent frame and the specific spatial and angular offsets applied._ |
|  [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) | [**compute\_mean\_element\_set**](#function-compute_mean_element_set) (const [**State**](classastrea_1_1astro_1_1State.md) & state, [**Integrator**](classastrea_1_1astro_1_1Integrator.md) & integrator, const [**Vehicle**](classastrea_1_1astro_1_1Vehicle.md) & vehicle, std::size\_t revolutions=1, std::size\_t samplesPerRevolution=64, const GravParam & mu=[**get\_mu**](namespaceastrea_1_1astro.md#function-get_mu)&lt; frames::primary.origin &gt;()) <br>_Compute the mean elements of a state by averaging its trajectory over whole revolutions._  |
|  Angle | [**convert\_eccentric\_anomaly\_to\_mean\_anomaly**](#function-convert_eccentric_anomaly_to_mean_anomaly) (const Angle & ea, const Unitless ecc) <br>_Convert the eccentric anomaly to the mean anomaly._  |
|  Angle | [**convert\_mean\_anomaly\_to\_eccentric\_anomaly**](#function-convert_mean_anomaly_to_eccentric_anomaly) (const Angle & ma, const Unitless ecc) <br>_Convert the mean anomaly to the eccentric anomaly by solving Kepler's equation with Halley's method._  |
|  Angle | [**convert\_mean\_anomaly\_to\_true\_anomaly**](#function-convert_mean_anomaly_to_true_anomaly) (const Angle & ma, const Unitless ecc) <br>_Convert the mean anomaly to the true anomaly._  |
|  Angle | [**convert\_true\_anomaly\_to\_mean\_anomaly**](#function-convert_true_anomaly_to_mean_anomaly) (const Angle & ta, const Unitless ecc) <br>_Convert the true anomaly to the mean anomaly._  |
|  [**JulianDate**](namespaceastrea_1_1astro.md#typedef-juliandate) | [**epoch\_to\_julian\_date**](#function-epoch_to_julian_date) (const std::string & epoch, const std::string format="%Y-%m-%d %H:%M:%S") <br>_Convert a string representation of a date to a_ [_**JulianDate**_](namespaceastrea_1_1astro.md#typedef-juliandate) _object._ |
|  bool | [**equivalent**](#function-equivalent) (Lhs lhs, Rhs rhs) <br> |
|  bool | [**equivalent**](#function-equivalent) (Lhs lhs, Rhs rhs) <br> |
|  bool | [**equivalent**](#function-equivalent) (Lhs lhs, Rhs rhs) <br>_Checks if two frames are equivalent, considering their parent frames and any fixed offsets (spatial or angular)._  |
|  bool | [**equivalent**](#function-equivalent) (Lhs t, Rhs u) <br> |
|  auto | [**f\_to\_fixed\_string**](#function-f_to_fixed_string) () <br>_Helper function to convert a double value to a fixed string at compile time. This is used for generating frame names that include the offset values._  |
|  Density | [**find\_atmospheric\_density**](#function-find_atmospheric_density) (const [**State**](classastrea_1_1astro_1_1State.md) &, const Args & ...) <br>_Primary template for atmospheric density — returns zero by default._  |
|  Density | [**find\_atmospheric\_density&lt; moons::Titan &gt;**](#function-find_atmospheric_density-moons::titan) (const [**State**](classastrea_1_1astro_1_1State.md) & state) <br>_Find the atmospheric density for Titan using a tabulated model._  |
|  Density | [**find\_atmospheric\_density&lt; planets::Earth, EarthAtmosphereModel::HARRIS\_PRIESTER &gt;**](#function-find_atmospheric_density-planets::earth-earthatmospheremodel::harris_priester) (const [**State**](classastrea_1_1astro_1_1State.md) & state) <br>_Find the atmospheric density for Earth using the Harris-Priester model._  |
|  Density | [**find\_atmospheric\_density&lt; planets::Earth, EarthAtmosphereModel::JACCHIA\_ROBERTS &gt;**](#function-find_atmospheric_density-planets::earth-earthatmospheremodel::jacchia_roberts) (const [**State**](classastrea_1_1astro_1_1State.md) & state) <br>_Find the atmospheric density for Earth using the Jacchia-Roberts model._  |
|  Density | [**find\_atmospheric\_density&lt; planets::Earth, EarthAtmosphereModel::NRLMSISE00 &gt;**](#function-find_atmospheric_density-planets::earth-earthatmospheremodel::nrlmsise00) (const [**State**](classastrea_1_1astro_1_1State.md) & state, const [**SpaceWeatherParameters**](structastrea_1_1astro_1_1SpaceWeatherParameters.md) & spaceWeatherParameters) <br>_Find the atmospheric density for Earth using the NRLMSISE-00 model._  |
|  Density | [**find\_atmospheric\_density&lt; planets::Mars &gt;**](#function-find_atmospheric_density-planets::mars) (const [**State**](classastrea_1_1astro_1_1State.md) & state) <br>_Find the atmospheric density for Mars using a tabulated model._  |
|  Density | [**find\_atmospheric\_density&lt; planets::Venus &gt;**](#function-find_atmospheric_density-planets::venus) (const [**State**](classastrea_1_1astro_1_1State.md) & state) <br>_Find the atmospheric density for Venus using a tabulated model._  |
|  auto | [**find\_axis\_in\_ancestors**](#function-find_axis_in_ancestors) (Axis\_T axis, Axis\_U target) <br> |
|  auto | [**find\_common\_ancestor**](#function-find_common_ancestor) (Axis\_T axis, Axis\_U axis\_u) <br> |
|  auto | [**find\_common\_ancestor**](#function-find_common_ancestor) () <br>_Finds the closest common ancestor of the given celestial bodies._  |
|  [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Acceleration, get\_parent\_frame(\_body\_, [**axes::icrf**](structastrea_1_1astro_1_1axes_1_1icrf.md))&gt; | [**get\_acceleration\_at**](#function-get_acceleration_at) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _fallback for get\_acceleration\_at._ |
|  [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Acceleration, frame &gt; | [**get\_acceleration\_at\_impl**](#function-get_acceleration_at_impl) ([**Date**](classastrea_1_1astro_1_1Date.md) date) <br> |
|  auto | [**get\_acceleration\_relative\_to\_ancestor**](#function-get_acceleration_relative_to_ancestor) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>_Get the acceleration of a celestial body relative to the root at a specific date._  |
|  Angle | [**get\_axial\_tilt**](#function-get_axial_tilt) () <br>_Get the axial tilt of the celestial body._  |
|  auto | [**get\_body\_fixed\_frame**](#function-get_body_fixed_frame) () <br>_Get the body-fixed rotating frame for a celestial body._  |
|  [**CelestialBodyType**](namespaceastrea_1_1astro.md#enum-celestialbodytype) | [**get\_body\_type**](#function-get_body_type) () <br>_Get the type of the celestial body._  |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters**](#function-get_celestial_body_parameters) () = delete<br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; moons::Callisto &gt;**](#function-get_celestial_body_parameters-moons::callisto) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; moons::Deimos &gt;**](#function-get_celestial_body_parameters-moons::deimos) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; moons::Europa &gt;**](#function-get_celestial_body_parameters-moons::europa) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; moons::Ganymede &gt;**](#function-get_celestial_body_parameters-moons::ganymede) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; moons::Iapetus &gt;**](#function-get_celestial_body_parameters-moons::iapetus) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; moons::Io &gt;**](#function-get_celestial_body_parameters-moons::io) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; moons::Moon &gt;**](#function-get_celestial_body_parameters-moons::moon) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; moons::Oberon &gt;**](#function-get_celestial_body_parameters-moons::oberon) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; moons::Phobos &gt;**](#function-get_celestial_body_parameters-moons::phobos) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; moons::Rhea &gt;**](#function-get_celestial_body_parameters-moons::rhea) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; moons::Titan &gt;**](#function-get_celestial_body_parameters-moons::titan) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; moons::Titania &gt;**](#function-get_celestial_body_parameters-moons::titania) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; moons::Triton &gt;**](#function-get_celestial_body_parameters-moons::triton) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; planets::Earth &gt;**](#function-get_celestial_body_parameters-planets::earth) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; planets::Jupiter &gt;**](#function-get_celestial_body_parameters-planets::jupiter) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; planets::Mars &gt;**](#function-get_celestial_body_parameters-planets::mars) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; planets::Mercury &gt;**](#function-get_celestial_body_parameters-planets::mercury) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; planets::Neptune &gt;**](#function-get_celestial_body_parameters-planets::neptune) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; planets::Saturn &gt;**](#function-get_celestial_body_parameters-planets::saturn) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; planets::Uranus &gt;**](#function-get_celestial_body_parameters-planets::uranus) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; planets::Venus &gt;**](#function-get_celestial_body_parameters-planets::venus) () <br> |
|  [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md) | [**get\_celestial\_body\_parameters&lt; star::Sun &gt;**](#function-get_celestial_body_parameters-star::sun) () <br> |
|  auto | [**get\_chebyshev\_table\_coefficients**](#function-get_chebyshev_table_coefficients) ([**Date**](classastrea_1_1astro_1_1Date.md) date) <br>_Get the Chebyshev polynomial coefficients for the celestial body at a specific date._  |
|  auto | [**get\_covariance\_element\_matrix**](#function-get_covariance_element_matrix) () <br> |
|  auto | [**get\_covariance\_rate\_element\_matrix**](#function-get_covariance_rate_element_matrix) () <br> |
|  Distance | [**get\_crash\_radius**](#function-get_crash_radius) () <br>_Get the crash radius of the celestial body._  |
|  [**DirectionCosineMatrix**](structastrea_1_1astro_1_1DirectionCosineMatrix.md)&lt; frame, frame\_u &gt; | [**get\_dcm**](#function-get_dcm) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>_Get the_ [_**Direction**_](namespaceastrea_1_1astro.md#typedef-direction) _Cosine Matrix (_[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _) for the J2000 to ICRF at a given date._ |
|  [**DirectionCosineMatrix**](structastrea_1_1astro_1_1DirectionCosineMatrix.md)&lt; in\_frame, out\_frame &gt; | [**get\_dcm**](#function-get_dcm) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>_Get the_ [_**Direction**_](namespaceastrea_1_1astro.md#typedef-direction) _Cosine Matrix (_[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _) for the body-fixed frame at a given date._ |
|  [**DirectionCosineMatrix**](structastrea_1_1astro_1_1DirectionCosineMatrix.md)&lt; in\_frame, out\_frame &gt; | [**get\_dcm**](#function-get_dcm) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>_Get the_ [_**Direction**_](namespaceastrea_1_1astro.md#typedef-direction) _Cosine Matrix (_[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _) for a synodic frame at a given date._ |
|  [**DirectionCosineMatrix**](structastrea_1_1astro_1_1DirectionCosineMatrix.md)&lt; parent, frame &gt; | [**get\_dcm**](#function-get_dcm) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>_Retrieves the direction cosine matrix representing the fixed angular offset from the parent frame to the given_ [_**FixedOffsetFrame**_](structastrea_1_1astro_1_1FixedOffsetFrame.md) _._ |
|  [**DirectionCosineMatrix**](structastrea_1_1astro_1_1DirectionCosineMatrix.md)&lt; in\_frame, out\_frame &gt; | [**get\_dcm**](#function-get_dcm) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _from any Earth-centred ICRF frame to_[_**frames::earth::cep**_](structastrea_1_1astro_1_1frames_1_1earth_1_1cep.md) _(true equator and equinox of date)._ |
|  [**DirectionCosineMatrix**](structastrea_1_1astro_1_1DirectionCosineMatrix.md)&lt; in\_frame, out\_frame &gt; | [**get\_dcm**](#function-get_dcm) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _from_[_**frames::earth::icrf**_](structastrea_1_1astro_1_1frames_1_1earth_1_1icrf.md) _to_[_**frames::earth::teme**_](structastrea_1_1astro_1_1frames_1_1earth_1_1teme.md) _(true equator, mean equinox of date)._ |
|  [**DirectionCosineMatrix**](structastrea_1_1astro_1_1DirectionCosineMatrix.md)&lt; in\_frame, out\_frame &gt; | [**get\_dcm**](#function-get_dcm) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _from any Earth-centred ICRF frame (including the canonical_[_**frames::earth::icrf**_](structastrea_1_1astro_1_1frames_1_1earth_1_1icrf.md) _) to any Earth-centred body-fixed frame._ |
|  [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm)&lt; frame, frame\_u &gt; | [**get\_dcm**](#function-get_dcm) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) = delete<br>_Get the_ [_**Direction**_](namespaceastrea_1_1astro.md#typedef-direction) _Cosine Matrix (_[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _) for the J2000 to ICRF at a given date._ |
|  [**DirectionCosineMatrix**](structastrea_1_1astro_1_1DirectionCosineMatrix.md)&lt; [**frames::earth::cep**](structastrea_1_1astro_1_1frames_1_1earth_1_1cep.md), frames::earth::itrf &gt; | [**get\_dcm&lt; frames::earth::cep, frames::earth::itrf &gt;**](#function-get_dcm-frames::earth::cep-frames::earth::itrf) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _from_[_**frames::earth::cep**_](structastrea_1_1astro_1_1frames_1_1earth_1_1cep.md) _to frames::earth::itrf._ |
|  [**DcmAccel**](namespaceastrea_1_1astro.md#typedef-dcmaccel)&lt; frame, frame\_u &gt; | [**get\_dcm\_accel**](#function-get_dcm_accel) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) = delete<br> |
|  auto | [**get\_dcm\_from\_root\_frame**](#function-get_dcm_from_root_frame) () <br>_Retrieves the accumulated direction cosine matrix from the root frame to the given_ [_**FixedOffsetFrame**_](structastrea_1_1astro_1_1FixedOffsetFrame.md) _by recursively composing the DCMs along the parent chain._ |
|  [**DirectionCosineMatrixRate**](structastrea_1_1astro_1_1DirectionCosineMatrixRate.md)&lt; in\_frame, out\_frame &gt; | [**get\_dcm\_rate**](#function-get_dcm_rate) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>_Get the_ [_**Direction**_](namespaceastrea_1_1astro.md#typedef-direction) _Cosine Matrix (_[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _) rate for the body-fixed frame at a given date._ |
|  [**DcmRate**](namespaceastrea_1_1astro.md#typedef-dcmrate)&lt; frame, frame\_u &gt; | [**get\_dcm\_rate**](#function-get_dcm_rate) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) = delete<br>_Get the_ [_**Direction**_](namespaceastrea_1_1astro.md#typedef-direction) _Cosine Matrix (_[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _) rate for the body-fixed frame at a given date._ |
|  std::filesystem::path | [**get\_default\_space\_weather\_data**](#function-get_default_space_weather_data) () <br>_Return the path to the default Astro space weather data file._  |
|  Unitless | [**get\_eccentricity**](#function-get_eccentricity) ([**Date**](classastrea_1_1astro_1_1Date.md) date) <br>_Get the eccentricity of the celestial body._  |
|  BodyUnitlessPerTime | [**get\_eccentricity\_rate**](#function-get_eccentricity_rate) () <br>_Get the eccentricity rate of the celestial body._  |
|  Distance | [**get\_equatorial\_radius**](#function-get_equatorial_radius) () <br>_Get the equatorial radius of the celestial body._  |
|  auto | [**get\_gravity\_coefficient\_file**](#function-get_gravity_coefficient_file) () <br>_Get the full set of gravitational coefficients of the celestial body._  |
|  Angle | [**get\_inclination**](#function-get_inclination) ([**Date**](classastrea_1_1astro_1_1Date.md) date) <br>_Get the inclination of the celestial body._  |
|  BodyAngularVelocity | [**get\_inclination\_rate**](#function-get_inclination_rate) () <br>_Get the inclination rate of the celestial body._  |
|  Unitless | [**get\_j2**](#function-get_j2) () <br>_Get the J2 gravitational coefficient of the celestial body._  |
|  Unitless | [**get\_j3**](#function-get_j3) () <br>_Get the J3 gravitational coefficient of the celestial body._  |
|  auto | [**get\_jacobian\_partial\_matrix**](#function-get_jacobian_partial_matrix) () <br> |
|  [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md)&lt; get\_parent\_frame(\_body\_, [**axes::icrf**](structastrea_1_1astro_1_1axes_1_1icrf.md))&gt; | [**get\_keplerian\_elements\_at**](#function-get_keplerian_elements_at) ([**Date**](classastrea_1_1astro_1_1Date.md) date) <br>_Get the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _elements of a celestial body at a specific date using a linear approximation._ |
|  [**CoefficientPack**](namespaceastrea_1_1astro.md#typedef-coefficientpack) | [**get\_linear\_expansion\_coefficients**](#function-get_linear_expansion_coefficients) () <br>_Get the linear expansion coefficients for the celestial body's mean anomaly correction._  |
|  [**CoefficientPack**](namespaceastrea_1_1astro.md#typedef-coefficientpack) | [**get\_linear\_expansion\_coefficients&lt; planets::Jupiter &gt;**](#function-get_linear_expansion_coefficients-planets::jupiter) () <br>_Get the linear expansion coefficients for Jupiter's orbital elements._  |
|  [**CoefficientPack**](namespaceastrea_1_1astro.md#typedef-coefficientpack) | [**get\_linear\_expansion\_coefficients&lt; planets::Neptune &gt;**](#function-get_linear_expansion_coefficients-planets::neptune) () <br>_Get the coefficients for the linear expansion of Neptune's orbital elements._  |
|  [**CoefficientPack**](namespaceastrea_1_1astro.md#typedef-coefficientpack) | [**get\_linear\_expansion\_coefficients&lt; planets::Saturn &gt;**](#function-get_linear_expansion_coefficients-planets::saturn) () <br>_Get the coefficients for the linear expansion of Saturn's orbital elements._  |
|  [**CoefficientPack**](namespaceastrea_1_1astro.md#typedef-coefficientpack) | [**get\_linear\_expansion\_coefficients&lt; planets::Uranus &gt;**](#function-get_linear_expansion_coefficients-planets::uranus) () <br>_Get the coefficients for the linear expansion of Uranus' orbital elements._  |
|  Angle | [**get\_longitude\_of\_perigee**](#function-get_longitude_of_perigee) ([**Date**](classastrea_1_1astro_1_1Date.md) date) <br>_Get the longitude of perigee of the celestial body._  |
|  BodyAngularVelocity | [**get\_longitude\_of\_perigee\_rate**](#function-get_longitude_of_perigee_rate) () <br>_Get the longitude of perigee rate of the celestial body._  |
|  Mass | [**get\_mass**](#function-get_mass) () <br>_Get the mass of the celestial body._  |
|  Angle | [**get\_mean\_anomaly**](#function-get_mean_anomaly) ([**Date**](classastrea_1_1astro_1_1Date.md) date) <br>_Get the mean anomaly of the celestial body._  |
|  Angle | [**get\_mean\_longitude**](#function-get_mean_longitude) ([**Date**](classastrea_1_1astro_1_1Date.md) date) <br>_Get the mean longitude of the celestial body._  |
|  BodyAngularVelocity | [**get\_mean\_longitude\_rate**](#function-get_mean_longitude_rate) () <br>_Get the mean longitude rate of the celestial body._  |
|  GravParam | [**get\_mu**](#function-get_mu) () <br>_Get the gravitational parameter (mu) of the celestial body or barycenter._  |
|  auto | [**get\_offset\_from\_frame**](#function-get_offset_from_frame) () <br>_Retrieves the fixed spatial offset from the parent frame to the given_ [_**FixedOffsetFrame**_](structastrea_1_1astro_1_1FixedOffsetFrame.md) _._ |
|  auto | [**get\_offset\_from\_root\_frame**](#function-get_offset_from_root_frame) () <br>_Retrieves the displacement from the root origin to the frame origin, expressed in root axes._  |
|  auto | [**get\_parent**](#function-get_parent) (Origin\_T origin) <br> |
|  auto | [**get\_parent**](#function-get_parent) () <br>_Get the parent body of a celestial body._  |
|  auto | [**get\_parent\_frame**](#function-get_parent_frame) (Origin\_T origin, Axis\_T axis) <br> |
|  auto | [**get\_parent\_name**](#function-get_parent_name) (Origin\_T origin) <br> |
|  auto | [**get\_planet\_from\_pack**](#function-get_planet_from_pack) () <br>_Returns the single PLANET in the pack (assumes exactly one exists)._  |
|  Distance | [**get\_polar\_radius**](#function-get_polar_radius) () <br>_Get the polar radius of the celestial body._  |
|  [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Distance, get\_parent\_frame(\_body\_, [**axes::icrf**](structastrea_1_1astro_1_1axes_1_1icrf.md))&gt; | [**get\_position\_at**](#function-get_position_at) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _fallback for get\_position\_at._ |
|  [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Distance, frame &gt; | [**get\_position\_at\_impl**](#function-get_position_at_impl) ([**Date**](classastrea_1_1astro_1_1Date.md) date) <br>_Get the position of the celestial body at a specific date in a specified frame using Chebyshev polynomials._  |
|  auto | [**get\_position\_relative\_to\_ancestor**](#function-get_position_relative_to_ancestor) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>_Get the position of a celestial body relative to the root at a specific date._  |
|  auto | [**get\_relative\_acceleration**](#function-get_relative_acceleration) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>_Get the relative acceleration between two celestial bodies at a specific date._  |
|  auto | [**get\_relative\_position**](#function-get_relative_position) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>_Get the relative position between two celestial bodies at a specific date._  |
|  auto | [**get\_relative\_velocity**](#function-get_relative_velocity) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>_Get the relative position between two celestial bodies at a specific date._  |
|  [**RotationSequence**](namespaceastrea_1_1astro.md#enum-rotationsequence) | [**get\_reverse\_sequence**](#function-get_reverse_sequence) ([**RotationSequence**](namespaceastrea_1_1astro.md#enum-rotationsequence) sequence) <br>_Get the reverse of a Tait-Bryan sequence (e.g., XYZ -&gt; ZYX)._  |
|  Angle | [**get\_right\_ascension**](#function-get_right_ascension) ([**Date**](classastrea_1_1astro_1_1Date.md) date) <br>_Get the right ascension of the celestial body._  |
|  BodyAngularVelocity | [**get\_right\_ascension\_rate**](#function-get_right_ascension_rate) () <br>_Get the right ascension rate of the celestial body._  |
|  auto | [**get\_root\_frame**](#function-get_root_frame) () <br>_Retrieves the root frame of a given fixed offset frame by recursively traversing the parent chain._  |
|  AngularVelocity | [**get\_rotation\_rate**](#function-get_rotation_rate) () <br>_Get the rotation rate of the celestial body._  |
|  Distance | [**get\_semimajor**](#function-get_semimajor) ([**Date**](classastrea_1_1astro_1_1Date.md) date) <br>_Get the semimajor axis of the celestial body._  |
|  InterplanetaryVelocity | [**get\_semimajor\_rate**](#function-get_semimajor_rate) () <br>_Get the semimajor axis rate of the celestial body._  |
|  std::array&lt; int, 3 &gt; | [**get\_sequence\_numbers**](#function-get_sequence_numbers) ([**RotationSequence**](namespaceastrea_1_1astro.md#enum-rotationsequence) sequence) <br> |
|  Time | [**get\_sidereal\_period**](#function-get_sidereal_period) () <br>_Get the sidereal period of the celestial body._  |
|  Distance | [**get\_sphere\_of\_influence**](#function-get_sphere_of_influence) () <br>_Get the sphere of influence of the celestial body._  |
|  auto | [**get\_stm\_element\_matrix**](#function-get_stm_element_matrix) () <br> |
|  auto | [**get\_stm\_rate\_element\_matrix**](#function-get_stm_rate_element_matrix) () <br> |
|  auto | [**get\_time\_since\_reference\_epoch**](#function-get_time_since_reference_epoch) ([**Date**](classastrea_1_1astro_1_1Date.md) date) <br> |
|  Angle | [**get\_true\_anomaly**](#function-get_true_anomaly) ([**Date**](classastrea_1_1astro_1_1Date.md) date) <br>_Get the true anomaly of the celestial body._  |
|  std::size\_t | [**get\_variant\_index**](#function-get_variant_index) () <br> |
|  [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Velocity, get\_parent\_frame(\_body\_, [**axes::icrf**](structastrea_1_1astro_1_1axes_1_1icrf.md))&gt; | [**get\_velocity\_at**](#function-get_velocity_at) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _fallback for get\_velocity\_at._ |
|  [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Velocity, frame &gt; | [**get\_velocity\_at\_impl**](#function-get_velocity_at_impl) ([**Date**](classastrea_1_1astro_1_1Date.md) date) <br>_Get the velocity of the celestial body at a specific date in a specified frame using Chebyshev polynomials._  |
|  auto | [**get\_velocity\_relative\_to\_ancestor**](#function-get_velocity_relative_to_ancestor) (const [**Date**](classastrea_1_1astro_1_1Date.md) & date) <br>_Get the velocity of a celestial body relative to the root at a specific date._  |
|  auto | [**get\_x\_offset\_from\_lla**](#function-get_x_offset_from_lla) () <br>_Retrieves the X offset from the given latitude, longitude, and altitude relative to the parent body-fixed frame._  |
|  auto | [**get\_y\_offset\_from\_lla**](#function-get_y_offset_from_lla) () <br>_Retrieves the Y offset from the given latitude, longitude, and altitude relative to the parent body-fixed frame._  |
|  auto | [**get\_z\_offset\_from\_lla**](#function-get_z_offset_from_lla) () <br>_Retrieves the Z offset from the given latitude, longitude, and altitude relative to the parent body-fixed frame._  |
|  auto | [**has\_axis**](#function-has_axis) (Frame\_T, Axis\_T) <br> |
|  bool | [**has\_mean\_motion\_convention**](#function-has_mean_motion_convention) (const [**MeanElementTheory**](namespaceastrea_1_1astro.md#enum-meanelementtheory) theory) <br>_Whether the mean motion of a mean element theory is defined, i.e. a relation between the mean semimajor axis and the secular rate of the mean anomaly is available._  |
|  auto | [**has\_origin**](#function-has_origin) (Frame\_T, Origin\_T) <br> |
|  bool | [**has\_osculating\_conversion**](#function-has_osculating_conversion) (const [**MeanElementTheory**](namespaceastrea_1_1astro.md#enum-meanelementtheory) theory) <br>_Whether astrea implements osculating &lt;-&gt; mean element conversions for a mean element theory._  |
|  bool | [**has\_parent**](#function-has_parent) () <br>_Check if a celestial body has a parent body defined._  |
|  bool | [**has\_same\_axis**](#function-has_same_axis) (T t, U u) <br>_Concept to determine if two frames share the same axis._  |
|  bool | [**has\_same\_origin**](#function-has_same_origin) (T t, U u) <br>_Concept to determine if two frames share the same origin._  |
|  bool | [**has\_same\_parent**](#function-has_same_parent) (T t, U u) <br>_Helper function to determine if two frames share the same parent frame. This is used in the get\_dcm function for FixedOffsetFrames to ensure that the input and output frames share the same parent frame._  |
|  bool | [**has\_same\_parent**](#function-has_same_parent) (T t, U u) <br>_Specialization of has\_same\_parent for frames that are both derived frames. This checks if the parent types are the same._  |
|  bool | [**has\_same\_parent**](#function-has_same_parent) (T t, U u) <br>_Specialization of has\_same\_parent for frames that are both root frames. Root frames are considered to share the same parent (themselves)._  |
|  bool | [**has\_secular\_rates**](#function-has_secular_rates) (const [**MeanElementTheory**](namespaceastrea_1_1astro.md#enum-meanelementtheory) theory) <br>_Whether astrea implements the secular rates of the mean elements for a mean element theory._  |
|  bool | [**have\_same\_misalignment**](#function-have_same_misalignment) (Lhs lhs, Rhs rhs) <br>_Checks if two fixed offset frames have the same angular misalignment._  |
|  bool | [**have\_same\_offsets**](#function-have_same_offsets) (Lhs lhs, Rhs rhs) <br>_Checks if two fixed offset frames have the same spatial offsets._  |
|  bool | [**is\_aligned\_with\_parent**](#function-is_aligned_with_parent) (Frame\_T frame) <br>_Checks if a fixed offset frame is aligned with its parent frame._  |
|  bool | [**is\_ancestor\_of**](#function-is_ancestor_of) () <br>_Returns true if Ancestor is Body itself or appears anywhere in Body's parent chain._  |
|  bool | [**is\_proper\_euler\_sequence**](#function-is_proper_euler_sequence) ([**RotationSequence**](namespaceastrea_1_1astro.md#enum-rotationsequence) sequence) <br> |
|  bool | [**is\_same\_body**](#function-is_same_body) () <br>_Check if two celestial bodies are the same._  |
|  Angle | [**julian\_date\_to\_body\_sidereal\_time**](#function-julian_date_to_body_sidereal_time) ([**JulianDate**](namespaceastrea_1_1astro.md#typedef-juliandate) date) <br>_Compute the equivalent of Greenwich Sidereal Time for an arbitrary celestial body._  |
|  Angle | [**julian\_date\_to\_sidereal\_time**](#function-julian_date_to_sidereal_time) (const [**JulianDate**](namespaceastrea_1_1astro.md#typedef-juliandate) & date) <br>_Convert a_ [_**JulianDate**_](namespaceastrea_1_1astro.md#typedef-juliandate) _to a string representation._ |
|  auto | [**make\_frame**](#function-make_frame) (Origin\_T origin, Axis\_T axis) <br> |
|  const char \* | [**mean\_theory\_to\_string**](#function-mean_theory_to_string) (const [**MeanElementTheory**](namespaceastrea_1_1astro.md#enum-meanelementtheory) theory) <br>_Human-readable name of a mean element theory._  |
|  bool | [**misalignment\_is\_zero**](#function-misalignment_is_zero) (Axis\_T axis) <br> |
|  bool | [**offset\_is\_zero**](#function-offset_is_zero) (Origin\_T origin) <br> |
|  [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; decltype(Value\_T{} \*Value\_U{}), frame &gt; | [**operator\***](#function-operator) (const Value\_U & scalar, const [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Value\_T, frame &gt; & vec) <br>_Scalar multiplication operator for_ [_**CartesianVector**_](structastrea_1_1astro_1_1CartesianVector.md) _._ |
|  [**DcmInterface**](structastrea_1_1astro_1_1DcmInterface.md)&lt; decltype(Value\_T{} \*Value\_U{}), in\_frame, out\_frame &gt; | [**operator\***](#function-operator_1) (const Value\_T & scalar, const [**DcmInterface**](structastrea_1_1astro_1_1DcmInterface.md)&lt; Value\_U, in\_frame, out\_frame &gt; & matrix) <br>_Multiply the matrix by a scalar value (element-wise multiplication)._  |
|  [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; decltype(MomentOfInertia{} \*AngularVelocity{}), in\_frame &gt; | [**operator\***](#function-operator_2) (const [**InertiaTensor**](classastrea_1_1astro_1_1InertiaTensor.md)&lt; in\_frame &gt; & inertiaTensor, const [**AngularVelocities**](classastrea_1_1astro_1_1AngularVelocities.md)&lt; in\_frame, ref\_frame &gt; & vec) <br>_Scalar multiplication operator for_ [_**AngularVelocities**_](classastrea_1_1astro_1_1AngularVelocities.md) _with an_[_**InertiaTensor**_](classastrea_1_1astro_1_1InertiaTensor.md) _._ |
|  [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; decltype(Value\_U{} \*AngularAcceleration{}), in\_frame &gt; | [**operator\***](#function-operator_3) (const Value\_U & scalar, const [**AngularAccelerations**](classastrea_1_1astro_1_1AngularAccelerations.md)&lt; in\_frame, ref\_frame &gt; & accel) <br>_Scalar multiplication operator for a quantity multiplied by_ [_**AngularAccelerations**_](classastrea_1_1astro_1_1AngularAccelerations.md) _, resulting in a_[_**CartesianVector**_](structastrea_1_1astro_1_1CartesianVector.md) _._ |
|  [**AngularVelocities**](classastrea_1_1astro_1_1AngularVelocities.md)&lt; in\_frame, ref\_frame &gt; | [**operator\***](#function-operator_4) (const Time & time, const [**AngularAccelerations**](classastrea_1_1astro_1_1AngularAccelerations.md)&lt; in\_frame, ref\_frame &gt; & accel) <br>_Scalar multiplication operator for Time multiplied by_ [_**AngularAccelerations**_](classastrea_1_1astro_1_1AngularAccelerations.md) _, resulting in an_[_**AngularVelocities**_](classastrea_1_1astro_1_1AngularVelocities.md) _._ |
|  [**EulerAngles**](classastrea_1_1astro_1_1EulerAngles.md)&lt; sequence, rotation\_type, \_in\_frame\_, \_out\_frame\_ &gt; | [**operator\***](#function-operator_5) (const Unitless & scalar, const [**EulerAngles**](classastrea_1_1astro_1_1EulerAngles.md)&lt; sequence, rotation\_type, \_in\_frame\_, \_out\_frame\_ &gt; & vec) <br>_Scalar multiplication operator for EulerAngless._  |
|  [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) | [**operator\***](#function-operator_6) (const Time & dt, const [**StateTransitionMatrixRate**](classastrea_1_1astro_1_1StateTransitionMatrixRate.md) & stmRate) <br> |
|  auto | [**operator\***](#function-operator_7) (const T & scalar, const [**astrea::astro::ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md)&lt; \_n\_row\_, \_n\_col\_, Elements\_T... &gt; & arr) <br>_Scalar multiplication between a scalar and an_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._ |
|  [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; decltype(Value\_T{} \*Value\_U{}), frame &gt; | [**operator/**](#function-operator_8) (const Value\_U & scalar, const [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Value\_T, frame &gt; & vec) <br>_Scalar division operator for_ [_**CartesianVector**_](structastrea_1_1astro_1_1CartesianVector.md) _._ |
|  [**EulerAngles**](classastrea_1_1astro_1_1EulerAngles.md)&lt; sequence, rotation\_type, \_in\_frame\_, \_out\_frame\_ &gt; | [**operator/**](#function-operator_9) (const Unitless & scalar, const [**EulerAngles**](classastrea_1_1astro_1_1EulerAngles.md)&lt; sequence, rotation\_type, \_in\_frame\_, \_out\_frame\_ &gt; & vec) <br>_Scalar division operator for EulerAngless._  |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_10) (std::ostream & os, const [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt; Value\_T, frame &gt; & state) <br>_Overload the output stream operator for_ [_**CartesianVector**_](structastrea_1_1astro_1_1CartesianVector.md) _._ |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_11) (std::ostream & os, const [**AngularVelocities**](classastrea_1_1astro_1_1AngularVelocities.md)&lt; in\_frame, ref\_frame &gt; & angleSequenceRate) <br>_Output stream operator for_ [_**AngularVelocities**_](classastrea_1_1astro_1_1AngularVelocities.md) _._ |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_12) (std::ostream & os, const [**AngularAccelerations**](classastrea_1_1astro_1_1AngularAccelerations.md)&lt; in\_frame, ref\_frame &gt; & angleSequenceAccel) <br>_Output stream operator for_ [_**AngularAccelerations**_](classastrea_1_1astro_1_1AngularAccelerations.md) _._ |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_13) (std::ostream & os, const [**Attitude**](classastrea_1_1astro_1_1Attitude.md) & attitude) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_14) (std::ostream & os, const [**AttitudePartials**](classastrea_1_1astro_1_1AttitudePartials.md) & attitude) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_15) (std::ostream & os, const [**EulerAngles**](classastrea_1_1astro_1_1EulerAngles.md)&lt; sequence, rotation\_type, \_in\_frame\_, \_out\_frame\_ &gt; & angleSequence) <br>_Output stream operator for_ [_**EulerAngles**_](classastrea_1_1astro_1_1EulerAngles.md) _._ |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_16) (std::ostream & os, const [**Quaternion**](classastrea_1_1astro_1_1Quaternion.md)&lt; in\_frame, out\_frame &gt; & quaternion) <br>_Stream insertion operator for the_ [_**Quaternion**_](classastrea_1_1astro_1_1Quaternion.md) _class, allowing for easy printing of quaternion components._ |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_17) (std::ostream & os, const [**QuaternionPartial**](classastrea_1_1astro_1_1QuaternionPartial.md)&lt; in\_frame, out\_frame &gt; & quaternion) <br>_Stream insertion operator for the_ [_**QuaternionPartial**_](classastrea_1_1astro_1_1QuaternionPartial.md) _class, allowing for easy printing of quaternion derivative components._ |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_18) (std::ostream & os, const [**Covariance**](classastrea_1_1astro_1_1Covariance.md) & covariance) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_19) (std::ostream & os, const [**CovarianceRate**](classastrea_1_1astro_1_1CovarianceRate.md) & covariance) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_20) (std::ostream & os, const [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) & jacobian) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_21) (std::ostream & os, const [**StateTransitionMatrix**](classastrea_1_1astro_1_1StateTransitionMatrix.md) & stm) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_22) (std::ostream & os, const [**StateTransitionMatrixRate**](classastrea_1_1astro_1_1StateTransitionMatrixRate.md) & stmRate) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_23) (std::ostream & os, const [**CovarianceBase**](classastrea_1_1astro_1_1CovarianceBase.md)&lt; State\_T &gt; & covariance) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_24) (std::ostream & os, const [**CovarianceRateBase**](classastrea_1_1astro_1_1CovarianceRateBase.md)&lt; State\_T &gt; & covarianceRate) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_25) (std::ostream & os, const [**JacobianBase**](classastrea_1_1astro_1_1JacobianBase.md)&lt; State\_T &gt; & jacobian) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_26) (std::ostream & os, const [**StmBase**](classastrea_1_1astro_1_1StmBase.md)&lt; State\_T &gt; & stm) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_27) (std::ostream & os, const [**StmRateBase**](classastrea_1_1astro_1_1StmRateBase.md)&lt; State\_T &gt; & stmRate) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_28) (std::ostream & os, [**MeanDelaunay**](classastrea_1_1astro_1_1MeanDelaunay.md)&lt; \_frame\_, \_theory\_ &gt; const & elements) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_29) (std::ostream & os, [**MeanDsstEquinoctial**](classastrea_1_1astro_1_1MeanDsstEquinoctial.md)&lt; \_frame\_, \_theory\_ &gt; const & elements) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_30) (std::ostream & os, [**MeanEquinoctial**](classastrea_1_1astro_1_1MeanEquinoctial.md)&lt; \_frame\_, \_theory\_ &gt; const & elements) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_31) (std::ostream & os, [**MeanKeplerian**](classastrea_1_1astro_1_1MeanKeplerian.md)&lt; \_frame\_, \_theory\_ &gt; const & elements) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_32) (std::ostream & os, [**MeanMotionKeplerian**](classastrea_1_1astro_1_1MeanMotionKeplerian.md)&lt; \_frame\_, \_theory\_ &gt; const & elements) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_33) (std::ostream & os, [**MeanNonsingular**](classastrea_1_1astro_1_1MeanNonsingular.md)&lt; \_frame\_, \_theory\_ &gt; const & elements) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_34) (std::ostream & os, [**MeanPoincare**](classastrea_1_1astro_1_1MeanPoincare.md)&lt; \_frame\_, \_theory\_ &gt; const & elements) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_35) (std::ostream & os, const [**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) & set) <br>_Print a mean element set._  |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_36) (std::ostream & os, const std::optional&lt; T &gt; & opt) <br>_Overloaded output stream operator for an optional type._  |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_37) (std::ostream & os, const [**GeneralPerturbations**](structastrea_1_1astro_1_1GeneralPerturbations.md) & gp) <br>_Overloaded output stream operator for_ [_**GeneralPerturbations**_](structastrea_1_1astro_1_1GeneralPerturbations.md) _._ |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_38) (std::ostream & os, [**TwoLineElements**](classastrea_1_1astro_1_1TwoLineElements.md) const & elements) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_39) (std::ostream & os, [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md)&lt; \_frame\_ &gt; const & elements) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_40) (std::ostream & os, [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md)&lt; \_frame\_ &gt; const & elements) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_41) (std::ostream & os, [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md)&lt; \_frame\_ &gt; const & elements) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_42) (std::ostream & os, const [**OrbitalElements**](classastrea_1_1astro_1_1OrbitalElements.md) & elements) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_43) (std::ostream & os, const [**OrbitalElementPartials**](classastrea_1_1astro_1_1OrbitalElementPartials.md) & elements) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_44) (std::ostream & os, const [**State**](classastrea_1_1astro_1_1State.md) & state) <br> |
|  std::ostream & | [**operator&lt;&lt;**](#function-operator_45) (std::ostream & os, const [**Date**](classastrea_1_1astro_1_1Date.md) & obj) <br> |
|  bool | [**planes\_are\_nearly\_equal**](#function-planes_are_nearly_equal) (const [**State**](classastrea_1_1astro_1_1State.md) & elem1, const [**State**](classastrea_1_1astro_1_1State.md) & elem2, const Unitless & relTol) <br> |
|  auto | [**quantity\_list\_to\_fixed\_string**](#function-quantity_list_to_fixed_string) () <br>_Helper function to convert a list of quantities to a comma-separated fixed string at compile time. This is used for generating frame names that include multiple offset values._  |
|  auto | [**quantity\_to\_fixed\_string**](#function-quantity_to_fixed_string) () <br>_Helper function to convert a quantity to a fixed string at compile time, including its numerical value and unit symbol. This is used for generating frame names that include the offset values._  |
|  std::vector&lt; [**SpaceWeatherParameters**](structastrea_1_1astro_1_1SpaceWeatherParameters.md) &gt; | [**read\_space\_weather\_file**](#function-read_space_weather_file) (const std::filesystem::path & filePath, std::optional&lt; [**Date**](classastrea_1_1astro_1_1Date.md) &gt; startDate=std::nullopt, std::optional&lt; [**Date**](classastrea_1_1astro_1_1Date.md) &gt; endDate=std::nullopt) <br>_Reads space weather data from a file and returns it as a_ [_**SpaceWeatherData**_](classastrea_1_1astro_1_1SpaceWeatherData.md) _object._ |
|  void | [**throw\_mismatched\_types**](#function-throw_mismatched_types) () <br>_Throws an exception for mismatched types in orbital elements._  |
|  bool | [**uniform\_dot\_products\_impl**](#function-uniform_dot_products_impl) (std::index\_sequence&lt; idx... &gt;) <br>_Helper function to check if the dot products of two_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _types are uniform._ |
|  bool | [**variant\_contains**](#function-variant_contains) () <br>_Checks whether type T is one of the alternatives in VariantType._  |
|  Angle | [**wrap\_angle**](#function-wrap_angle) (const Angle & angle) noexcept<br>_Sanitize an angle to ensure it is within the range [0, 2π)._  |
|  Angle | [**wrap\_angle\_to\_pi**](#function-wrap_angle_to_pi) (const Angle & angle) noexcept<br>_Sanitize an angle to ensure it is within the range [0, π)._  |
|  Angle | [**wrap\_to\_pm\_pi**](#function-wrap_to_pm_pi) (const Angle & angle) noexcept<br> |


## Public Static Functions

| Type | Name |
| ---: | :--- |
|  [**JulianDate**](namespaceastrea_1_1astro.md#typedef-juliandate) | [**J2000**](#function-j2000) ([**JulianDateClock::duration**](structastrea_1_1astro_1_1JulianDateClock.md#typedef-duration){ 2451545.0 }) <br>_A constant representing the J2000 epoch in Julian_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _format._ |
|  [**JulianDate**](namespaceastrea_1_1astro.md#typedef-juliandate) | [**MJD0**](#function-mjd0) ([**JulianDateClock::duration**](structastrea_1_1astro_1_1JulianDateClock.md#typedef-duration){ 2400000.5 }) <br>_A constant representing the Modified Julian_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _epoch in Julian_[_**Date**_](classastrea_1_1astro_1_1Date.md) _format._ |


























## Public Types Documentation




### typedef AccelerationVector 

_Type alias for a vector representing acceleration in 3D space._ 
```C++
using astrea::astro::AccelerationVector =  CartesianVector<Acceleration, frame>;
```




<hr>



### enum ArcCentre 

_Where on the orbit a thrust arc is centred._ 
```C++
enum astrea::astro::ArcCentre {
    ASCENDING_NODE,
    NORTH_ANTINODE,
    DESCENDING_NODE,
    SOUTH_ANTINODE,
    PERIGEE,
    APOGEE
};
```




<hr>



### typedef AutomaticallyRegisteredFrames 

_The built-in set of_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _frames known to astrea._
```C++
using astrea::astro::AutomaticallyRegisteredFrames =  std::tuple<std::decay_t<decltype(frames::primary)>>;
```



Add new built-in frames here as additional tuple elements. 


        

<hr>



### typedef AveragedElements 

_The mean element set integrated by averaged propagation: DSST mean equinoctial elements in the primary frame._ 
```C++
using astrea::astro::AveragedElements =  MeanDsstEquinoctial<frames::primary, MeanElementTheory::DSST>;
```



The mean longitude is kept unwrapped so it can be integrated and interpolated continuously. 


        

<hr>



### typedef BarycentricCoordinateTime 

_A type alias for Barycentric Coordinate Time time points._ 
```C++
using astrea::astro::BarycentricCoordinateTime =  BarycentricCoordinateTimeClock::time_point;
```



This is a convenience type alias for TCB time points using the [**BarycentricCoordinateTimeClock**](structastrea_1_1astro_1_1BarycentricCoordinateTimeClock.md). 


        

<hr>



### typedef BarycentricCoordinateTimePoint 

_A time point type for Barycentric Coordinate Time, using the_ [_**BarycentricCoordinateTimeClock**_](structastrea_1_1astro_1_1BarycentricCoordinateTimeClock.md) _._
```C++
using astrea::astro::BarycentricCoordinateTimePoint =  std::chrono::time_point<BarycentricCoordinateTimeClock, Duration>;
```





**Template parameters:**


* `Duration` The duration type to use for the time point. This should be a duration type that is compatible with [**BarycentricCoordinateTimeClock**](structastrea_1_1astro_1_1BarycentricCoordinateTimeClock.md). 




        

<hr>



### typedef BarycentricDynamicalTime 

_A type alias for Barycentric Dynamical Time time points._ 
```C++
using astrea::astro::BarycentricDynamicalTime =  BarycentricDynamicalTimeClock::time_point;
```



This is a convenience type alias for TDB time points using the [**BarycentricDynamicalTimeClock**](structastrea_1_1astro_1_1BarycentricDynamicalTimeClock.md). 


        

<hr>



### typedef BarycentricDynamicalTimePoint 

_A time point type for Barycentric Dynamical Time, using the_ [_**BarycentricDynamicalTimeClock**_](structastrea_1_1astro_1_1BarycentricDynamicalTimeClock.md) _._
```C++
using astrea::astro::BarycentricDynamicalTimePoint =  std::chrono::time_point<BarycentricDynamicalTimeClock, Duration>;
```





**Template parameters:**


* `Duration` The duration type to use for the time point. This should be a duration type that is compatible with [**BarycentricDynamicalTimeClock**](structastrea_1_1astro_1_1BarycentricDynamicalTimeClock.md). 




        

<hr>



### typedef BodyAngleVelocities 

_Type alias for a ICRF-&gt;body angle sequence velocity._ 
```C++
using astrea::astro::BodyAngleVelocities =  AngularVelocities<frames::dynamic::body, frames::earth::icrf>;
```




<hr>



### typedef BodyAngles 

_Type alias for a ICRF-&gt;body angle sequence._ 
```C++
using astrea::astro::BodyAngles =  EulerAngles<RotationSequence::ZXZ, RotationType::INTRINSIC, frames::dynamic::body, frames::earth::icrf>;
```




<hr>



### typedef BodyAngularAcceleration 

_Type alias for a ICRF-&gt;body angle sequence acceleration._ 
```C++
using astrea::astro::BodyAngularAcceleration =  AngularAccelerations<frames::dynamic::body, frames::earth::icrf>;
```




<hr>



### typedef BodyQuaternion 

_Type alias for a ICRF-&gt;body quaternion._ 
```C++
using astrea::astro::BodyQuaternion =  Quaternion<frames::dynamic::body, frames::earth::icrf>;
```




<hr>



### typedef BodyQuaternionRate 

_Type alias for a ICRF-&gt;body quaternion derivative._ 
```C++
using astrea::astro::BodyQuaternionRate =  QuaternionPartial<frames::dynamic::body, frames::earth::icrf>;
```




<hr>



### typedef CR3BP 

```C++
using astrea::astro::CR3BP =  CircularRestrictedThreeBodyProblem;
```




<hr>



### typedef CartesianCovariance 

_Type alias for a_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _covariance matrix in a given frame._
```C++
using astrea::astro::CartesianCovariance =  CovarianceBase<Cartesian<_frame_>>;
```





**Template parameters:**


* `_frame_` The frame in which the covariance matrix is defined. 




        

<hr>



### typedef CartesianCovarianceRate 

_Type alias for a_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _covariance matrix in a given frame._
```C++
using astrea::astro::CartesianCovarianceRate =  CovarianceRateBase<Cartesian<_frame_>>;
```





**Template parameters:**


* `_frame_` The frame in which the covariance matrix is defined. 




        

<hr>



### typedef CartesianJacobian 

_Type alias for a_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) __[_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _matrix in a given frame._
```C++
using astrea::astro::CartesianJacobian =  JacobianBase<Cartesian<_frame_>>;
```





**Template parameters:**


* `_frame_` The frame in which the [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) matrix is defined. 




        

<hr>



### typedef CartesianStm 

_Type alias for a_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state transition matrix in a given frame._
```C++
using astrea::astro::CartesianStm =  StmBase<Cartesian<_frame_>>;
```





**Template parameters:**


* `_frame_` The frame in which the state transition matrix is defined. 




        

<hr>



### typedef CartesianStmRate 

_Type alias for a_ [_**Cartesian**_](classastrea_1_1astro_1_1Cartesian.md) _state transition matrix in a given frame._
```C++
using astrea::astro::CartesianStmRate =  StmRateBase<Cartesian<_frame_>>;
```





**Template parameters:**


* `_frame_` The frame in which the state transition matrix is defined. 




        

<hr>



### enum CelestialBodyType 

_Celestial body types._ 
```C++
enum astrea::astro::CelestialBodyType {
    UNSET,
    STAR,
    PLANET,
    MOON
};
```




<hr>



### typedef CoefficientPack 

_Type alias for a tuple of linear expansion coefficients._ 
```C++
using astrea::astro::CoefficientPack =  std::tuple<
    mp_units::quantity<mp_units::si::unit_symbols::rad / (astrea::units::unit_symbols::jc * astrea::units::unit_symbols::jc)>,
    mp_units::quantity<mp_units::si::unit_symbols::rad>,
    mp_units::quantity<mp_units::si::unit_symbols::rad>,
    mp_units::quantity<mp_units::si::unit_symbols::rad / astrea::units::unit_symbols::jc>>;
```



The four fields are (B, C, S, F): Me = L - w + B\*T^2 + C\*cos(F\*T) + S\*sin(F\*T) where T is time since reference epoch in Julian centuries. 


        

<hr>



### enum Coordinate 

```C++
enum astrea::astro::Coordinate {
    X,
    Y,
    Z
};
```




<hr>



### typedef CovarianceRateVariant 

_Type alias for a variant type that can hold any of the covariance matrix types._ 
```C++
using astrea::astro::CovarianceRateVariant =  typename detail::tuple_to_variant<typename detail::multi_tuple_cat<
    typename detail::apply_nttp_template<CartesianCovarianceRate, detail::AllRegisteredFrames>::type,
    typename detail::apply_nttp_template<FrameIndexedTypes, detail::AllRegisteredFrames>::type...>::type>::type;
```





**Template parameters:**


* `FrameIndexedTypes` Additional frame-indexed covariance types to include in the variant. 




        

<hr>



### typedef CovarianceVariant 

_Type alias for a variant type that can hold any of the covariance matrix types._ 
```C++
using astrea::astro::CovarianceVariant =  typename detail::tuple_to_variant<typename detail::multi_tuple_cat<
    typename detail::apply_nttp_template<CartesianCovariance, detail::AllRegisteredFrames>::type,
    typename detail::apply_nttp_template<FrameIndexedTypes, detail::AllRegisteredFrames>::type...>::type>::type;
```





**Template parameters:**


* `FrameIndexedTypes` Additional frame-indexed covariance types to include in the variant. 




        

<hr>



### typedef DCM 

_Alias for_ [_**DirectionCosineMatrix**_](structastrea_1_1astro_1_1DirectionCosineMatrix.md) _with a specific output frame type._
```C++
using astrea::astro::DCM =  DirectionCosineMatrix<_in_frame_, _out_frame_>;
```



This alias simplifies the usage of [**DirectionCosineMatrix**](structastrea_1_1astro_1_1DirectionCosineMatrix.md) by allowing the user to specify the output frame type.




**Template parameters:**


* `_out_frame_` The frame type to which the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) applies. 




        

<hr>



### typedef DcmAccel 

_Alias for_ [_**DirectionCosineMatrixAccel**_](structastrea_1_1astro_1_1DirectionCosineMatrixAccel.md) _with a specific output frame type._
```C++
using astrea::astro::DcmAccel =  DirectionCosineMatrixAccel<_in_frame_, _out_frame_>;
```



This alias simplifies the usage of [**DirectionCosineMatrixAccel**](structastrea_1_1astro_1_1DirectionCosineMatrixAccel.md) by allowing the user to specify the output frame type.




**Template parameters:**


* `_out_frame_` The frame type to which the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) applies. 




        

<hr>



### typedef DcmRate 

_Alias for_ [_**DirectionCosineMatrixRate**_](structastrea_1_1astro_1_1DirectionCosineMatrixRate.md) _with a specific output frame type._
```C++
using astrea::astro::DcmRate =  DirectionCosineMatrixRate<_in_frame_, _out_frame_>;
```



This alias simplifies the usage of [**DirectionCosineMatrixRate**](structastrea_1_1astro_1_1DirectionCosineMatrixRate.md) by allowing the user to specify the output frame type.




**Template parameters:**


* `_out_frame_` The frame type to which the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) applies. 




        

<hr>



### typedef Direction 

_Type alias for a vector representing unit vectors in 3D space._ 
```C++
using astrea::astro::Direction =  CartesianVector<Unitless, frame>;
```



This is used for direction vectors that do not have units of distance, velocity, or acceleration. 


        

<hr>



### enum EarthAtmosphereModel 

_Enumeration of supported Earth atmosphere models._ 
```C++
enum astrea::astro::EarthAtmosphereModel {
    JACCHIA_ROBERTS,
    NRLMSISE00,
    HARRIS_PRIESTER
};
```




<hr>



### typedef ElementArray 

_Type representing a column vector of elements._ 
```C++
using astrea::astro::ElementArray =  ElementMatrix<size, 1, Elements_T...>;
```




<hr>



### typedef EnumType 

_Type definition for enumeration types._ 
```C++
using astrea::astro::EnumType =  uint32_t;
```




<hr>



### typedef EquinoctialCovariance 

_Type alias for an_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _covariance matrix in a given frame._
```C++
using astrea::astro::EquinoctialCovariance =  CovarianceBase<Equinoctial<_frame_>>;
```





**Template parameters:**


* `_frame_` The frame in which the covariance matrix is defined. 




        

<hr>



### typedef EquinoctialCovarianceRate 

_Type alias for an_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _covariance matrix in a given frame._
```C++
using astrea::astro::EquinoctialCovarianceRate =  CovarianceRateBase<Equinoctial<_frame_>>;
```





**Template parameters:**


* `_frame_` The frame in which the covariance matrix is defined. 




        

<hr>



### typedef EquinoctialJacobian 

_Type alias for an_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) __[_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _matrix in a given frame._
```C++
using astrea::astro::EquinoctialJacobian =  JacobianBase<Equinoctial<_frame_>>;
```





**Template parameters:**


* `_frame_` The frame in which the [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) matrix is defined. 




        

<hr>



### typedef EquinoctialStm 

_Type alias for an_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state transition matrix in a given frame._
```C++
using astrea::astro::EquinoctialStm =  StmBase<Equinoctial<_frame_>>;
```





**Template parameters:**


* `_frame_` The frame in which the state transition matrix is defined. 




        

<hr>



### typedef EquinoctialStmRate 

_Type alias for an_ [_**Equinoctial**_](classastrea_1_1astro_1_1Equinoctial.md) _state transition matrix in a given frame._
```C++
using astrea::astro::EquinoctialStmRate =  StmRateBase<Equinoctial<_frame_>>;
```





**Template parameters:**


* `_frame_` The frame in which the state transition matrix is defined. 




        

<hr>



### enum EventDirection 

```C++
enum astrea::astro::EventDirection {
    RISING,
    FALLING,
    ANY
};
```




<hr>



### typedef ForceVector 

_Type alias for a vector representing force vectors in 3D space._ 
```C++
using astrea::astro::ForceVector =  CartesianVector<Force, frame>;
```



This is used for vectors that represent forces acting on a vehicle. 


        

<hr>



### enum FrameAxis 

_Reference frames axes._ 
```C++
enum astrea::astro::FrameAxis {
    UNSET,
    ICRF,
    J2000,
    FIXED_ROTATING,
    LVLH,
    RIC,
    VNB,
    ENU
};
```




<hr>



### typedef GeocentricCoordinateDateTime 

_A time point type for_ [_**Geocentric**_](classastrea_1_1astro_1_1Geocentric.md) _Coordinate Time, using the_[_**GeocentricCoordinateTimeClock**_](structastrea_1_1astro_1_1GeocentricCoordinateTimeClock.md) _._
```C++
using astrea::astro::GeocentricCoordinateDateTime =  std::chrono::time_point<GeocentricCoordinateTimeClock, Duration>;
```





**Template parameters:**


* `Duration` The duration type to use for the time point. This should be a duration type that is compatible with [**GeocentricCoordinateTimeClock**](structastrea_1_1astro_1_1GeocentricCoordinateTimeClock.md). 




        

<hr>



### typedef GeocentricCoordinateTime 

_A type alias for_ [_**Geocentric**_](classastrea_1_1astro_1_1Geocentric.md) _Coordinate Time time points._
```C++
using astrea::astro::GeocentricCoordinateTime =  GeocentricCoordinateTimeClock::time_point;
```



This is a convenience type alias for TCG time points using the [**GeocentricCoordinateTimeClock**](structastrea_1_1astro_1_1GeocentricCoordinateTimeClock.md). 


        

<hr>



### typedef JacobianVariant 

_Variant type for_ [_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _matrices._
```C++
using astrea::astro::JacobianVariant =  typename detail::tuple_to_variant<typename detail::multi_tuple_cat<
    typename detail::apply_nttp_template<CartesianJacobian, detail::AllRegisteredFrames>::type,
    typename detail::apply_nttp_template<FrameIndexedTypes, detail::AllRegisteredFrames>::type...>::type>::type;
```



This variant can hold any of the [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) matrix types ([**Cartesian**](classastrea_1_1astro_1_1Cartesian.md), [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md), [**Equinoctial**](classastrea_1_1astro_1_1Equinoctial.md)) expanded over all registered frames. Additional frame-indexed [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) types can be added via the FrameIndexedTypes template parameter.




**Template parameters:**


* `FrameIndexedTypes` Additional frame-indexed [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) types to include in the variant. 




        

<hr>



### typedef JulianDate 

_A type alias for Julian_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _time points._
```C++
using astrea::astro::JulianDate =  JulianDateClock::time_point;
```



This is a convenience type alias for Julian [**Date**](classastrea_1_1astro_1_1Date.md) time points using the [**JulianDateClock**](structastrea_1_1astro_1_1JulianDateClock.md). 


        

<hr>



### typedef JulianDateTime 

_A time point type for Julian Dates, using the_ [_**JulianDateClock**_](structastrea_1_1astro_1_1JulianDateClock.md) _._
```C++
using astrea::astro::JulianDateTime =  std::chrono::time_point<JulianDateClock, Duration>;
```





**Template parameters:**


* `Duration` The duration type to use for the time point. This should be a duration type that is compatible with [**JulianDateClock**](structastrea_1_1astro_1_1JulianDateClock.md). 




        

<hr>



### typedef KeplerianCovariance 

_Type alias for a_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _covariance matrix in a given frame._
```C++
using astrea::astro::KeplerianCovariance =  CovarianceBase<Keplerian<_frame_>>;
```





**Template parameters:**


* `_frame_` The frame in which the covariance matrix is defined. 




        

<hr>



### typedef KeplerianCovarianceRate 

_Type alias for a_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _covariance matrix in a given frame._
```C++
using astrea::astro::KeplerianCovarianceRate =  CovarianceRateBase<Keplerian<_frame_>>;
```





**Template parameters:**


* `_frame_` The frame in which the covariance matrix is defined. 




        

<hr>



### typedef KeplerianJacobian 

_Type alias for a_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) __[_**Jacobian**_](classastrea_1_1astro_1_1Jacobian.md) _matrix in a given frame._
```C++
using astrea::astro::KeplerianJacobian =  JacobianBase<Keplerian<_frame_>>;
```





**Template parameters:**


* `_frame_` The frame in which the [**Jacobian**](classastrea_1_1astro_1_1Jacobian.md) matrix is defined. 




        

<hr>



### typedef KeplerianStm 

_Type alias for a_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state transition matrix in a given frame._
```C++
using astrea::astro::KeplerianStm =  StmBase<Keplerian<_frame_>>;
```





**Template parameters:**


* `_frame_` The frame in which the state transition matrix is defined. 




        

<hr>



### typedef KeplerianStmRate 

_Type alias for a_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _state transition matrix in a given frame._
```C++
using astrea::astro::KeplerianStmRate =  StmRateBase<Keplerian<_frame_>>;
```





**Template parameters:**


* `_frame_` The frame in which the state transition matrix is defined. 




        

<hr>



### enum MeanElementTheory 

_Mean element theories, i.e. the analytical averaging theory used to derive a set of mean orbital elements._ 
```C++
enum astrea::astro::MeanElementTheory {
    BROUWER,
    KOZAI,
    SGP4,
    DSST
};
```



Mean elements are only meaningful relative to the theory that produced them, so the theory is carried in the type of the mean element set. 


        

<hr>



### enum MeasurementType 

_Enumeration for the type of space weather measurement._ 
```C++
enum astrea::astro::MeasurementType {
    OBSERVED = 0,
    DAILY_PREDICTED = 1,
    MONTHLY_PREDICTED = 2,
    MONTHLY_FIT = 3
};
```




<hr>



### typedef OrbitalElementPartialVariant 

```C++
using astrea::astro::OrbitalElementPartialVariant =  typename detail::tuple_to_variant<typename detail::multi_tuple_cat<
    typename detail::apply_nttp_template<CartesianPartial, detail::AllRegisteredFrames>::type,
    typename detail::apply_nttp_template<FrameIndexedTypes, detail::AllRegisteredFrames>::type...>::type>::type;
```




<hr>



### typedef OrbitalElementVariant 

_Variant of all frame-indexed element types expanded over every registered frame._ 
```C++
using astrea::astro::OrbitalElementVariant =  typename detail::tuple_to_variant<typename detail::multi_tuple_cat<
    typename detail::apply_nttp_template<Cartesian, detail::AllRegisteredFrames>::type,
    typename detail::apply_nttp_template<FrameIndexedTypes, detail::AllRegisteredFrames>::type...>::type>::type;
```



The first element type ([**Cartesian**](classastrea_1_1astro_1_1Cartesian.md)) is always included. Any additional frame-indexed templates passed as FrameIndexedTypes are also expanded over all registered frames. Typically used as:



```C++
using ElementVariant = OrbitalElementVariant<Keplerian, Equinoctial>;
```



Adding a frame to [**ExtraRegisteredFrames**](structastrea_1_1astro_1_1ExtraRegisteredFrames.md) automatically adds a new instantiation of every listed template to this variant.


To register frames from user code, see [**ExtraRegisteredFrames**](structastrea_1_1astro_1_1ExtraRegisteredFrames.md) in [**astro/frames/definitions/frame\_registry.hpp**](frame__registry_8hpp.md). 


        

<hr>



### typedef PoincareMomentum 

_The units of the Poincaré momenta ξ, η, p and q, i.e. the square root of a specific angular momentum._ 
```C++
using astrea::astro::PoincareMomentum =  decltype(mp_units::sqrt(std::declval<SpecificAngularMomentum>()));
```




<hr>



### typedef RadiusVector 

_Type alias for a vector representing a radius in 3D space._ 
```C++
using astrea::astro::RadiusVector =  CartesianVector<Distance, frame>;
```




<hr>



### enum RotationSequence 

_Enum representing possible Euler angle sequences._ 
```C++
enum astrea::astro::RotationSequence {
    ZXZ,
    XYX,
    YZY,
    ZYZ,
    XZX,
    YXY,
    XYZ,
    YZX,
    ZXY,
    XZY,
    ZYX,
    YXZ
};
```




<hr>



### enum RotationType 

_Enum representing whether the rotation sequence is intrinsic or extrinsic._ 
```C++
enum astrea::astro::RotationType {
    EXTRINSIC,
    INTRINSIC
};
```




<hr>



### typedef SelectedPrimaryFrame 

```C++
using astrea::astro::SelectedPrimaryFrame =  PrimaryFrameSelection<>;
```




<hr>



### enum StepMethod 

_Enumeration for different Runge-Kutta stepper methods._ 
```C++
enum astrea::astro::StepMethod {
    RK45,
    RKF45,
    RKF78,
    DOP45,
    DOP78
};
```




<hr>



### typedef StmRateVariant 

_Variant type for the_ [_**StateTransitionMatrixRate**_](classastrea_1_1astro_1_1StateTransitionMatrixRate.md) _class._
```C++
using astrea::astro::StmRateVariant =  typename detail::tuple_to_variant<typename detail::multi_tuple_cat<
    typename detail::apply_nttp_template<CartesianStmRate, detail::AllRegisteredFrames>::type,
    typename detail::apply_nttp_template<FrameIndexedTypes, detail::AllRegisteredFrames>::type...>::type>::type;
```




<hr>



### typedef StmVariant 

_Type alias for a variant type that can hold any of the state transition matrix types._ 
```C++
using astrea::astro::StmVariant =  typename detail::tuple_to_variant<typename detail::multi_tuple_cat<
    typename astrea::astro::detail::apply_nttp_template<CartesianStm, astrea::astro::detail::AllRegisteredFrames>::type,
    typename astrea::astro::detail::apply_nttp_template<FrameIndexedTypes, astrea::astro::detail::AllRegisteredFrames>::type...>::type>::type;
```





**Template parameters:**


* `FrameIndexedTypes` Additional frame-indexed state transition matrix types to include in the variant. 




        

<hr>



### enum SystemCenter 

_System center types._ 
```C++
enum astrea::astro::SystemCenter {
    CENTRAL_BODY,
    BARYCENTER
};
```




<hr>



### typedef TerrestrialDateTime 

_A time point type for Terrestrial Time, using the_ [_**TerrestrialTimeClock**_](structastrea_1_1astro_1_1TerrestrialTimeClock.md) _._
```C++
using astrea::astro::TerrestrialDateTime =  std::chrono::time_point<TerrestrialTimeClock, Duration>;
```





**Template parameters:**


* `Duration` The duration type to use for the time point. This should be a duration type that is compatible with [**TerrestrialTimeClock**](structastrea_1_1astro_1_1TerrestrialTimeClock.md). 




        

<hr>



### typedef TerrestrialTime 

_A type alias for Terrestrial Time time points._ 
```C++
using astrea::astro::TerrestrialTime =  TerrestrialTimeClock::time_point;
```



This is a convenience type alias for TT time points using the [**TerrestrialTimeClock**](structastrea_1_1astro_1_1TerrestrialTimeClock.md). 


        

<hr>



### typedef ThrusterPlatform 

[_**Thruster**_](classastrea_1_1astro_1_1Thruster.md) _platform type definition._
```C++
using astrea::astro::ThrusterPlatform =  PayloadPlatform<Thruster>;
```




<hr>



### typedef TorqueVector 

_Type alias for a vector representing moment vectors in 3D space._ 
```C++
using astrea::astro::TorqueVector =  CartesianVector<Moment, frame>;
```



This is used for vectors that represent moments (torques) acting on a vehicle. 


        

<hr>



### typedef UniformElementArray 

_Type representing a column vector of uniform elements._ 
```C++
using astrea::astro::UniformElementArray = 
    typename uniform_element_array_impl<size, Element_T>::type;
```




<hr>



### typedef UniversalDateTime 

_A time point type for Universal Time, using the_ [_**UT1Clock**_](structastrea_1_1astro_1_1UT1Clock.md) _._
```C++
using astrea::astro::UniversalDateTime =  std::chrono::time_point<UT1Clock, Duration>;
```





**Template parameters:**


* `Duration` The duration type to use for the time point. This should be a duration type that is compatible with [**UT1Clock**](structastrea_1_1astro_1_1UT1Clock.md). 




        

<hr>



### typedef UniversalTime 

_A type alias for UT1 time points._ 
```C++
using astrea::astro::UniversalTime =  UT1Clock::time_point;
```



This is a convenience type alias for UT1 time points using the [**UT1Clock**](structastrea_1_1astro_1_1UT1Clock.md). 


        

<hr>



### typedef VelocityVector 

_Type alias for a vector representing velocity in 3D space._ 
```C++
using astrea::astro::VelocityVector =  CartesianVector<Velocity, frame>;
```




<hr>



### typedef remove\_cv\_ref 

```C++
using astrea::astro::remove_cv_ref =  std::remove_cv_t<std::remove_reference_t<T>>;
```




<hr>



### typedef tuple\_cat\_type\_t 

```C++
using astrea::astro::tuple_cat_type_t =  decltype(std::tuple_cat(std::declval<Tuples>()...));
```




<hr>
## Public Attributes Documentation




### variable always\_false 

_A helper variable template that is always false, used for static\_asserts in templates that should never be instantiated._ 
```C++
bool astrea::astro::always_false;
```




<hr>



### variable is\_cartesian\_vector\_v 

```C++
bool astrea::astro::is_cartesian_vector_v;
```




<hr>



### variable primary 

```C++
auto astrea::astro::frames::primary;
```




<hr>



### variable primary\_axes 

```C++
auto astrea::astro::primary_axes;
```




<hr>



### variable primary\_body 

```C++
auto astrea::astro::primary_body;
```




<hr>
## Public Static Attributes Documentation




### variable CENTER 

```C++
const astro::RadiusVector<astro::frames::dynamic::ric> astrea::astro::CENTER;
```




<hr>



### variable COSINE\_EXPONENT 

```C++
const int astrea::astro::COSINE_EXPONENT;
```



Default cosine exponent value. 


        

<hr>



### variable DEFAULT\_SHELL\_ID 

```C++
const size_t astrea::astro::DEFAULT_SHELL_ID;
```




<hr>



### variable DIURNAL\_LAG 

```C++
const Angle astrea::astro::DIURNAL_LAG;
```



Lag angle for diurnal bulge. 


        

<hr>



### variable HARRIS\_PRIESTER\_ATMOSPHERE 

```C++
const std::map<Altitude, std::tuple<Density, Density> > astrea::astro::HARRIS_PRIESTER_ATMOSPHERE;
```



Harris-Priester min-max density (kg/m3) vs. altitude (km) table. These data are valid for a mean solar activity. 


        

<hr>



### variable J2K 

_A constant representing the J2000 epoch in Julian_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _format, used as a reference point._
```C++
mp_units::quantity_point astrea::astro::J2K;
```



This is the same as J2000 but is defined for clarity in contexts where a reference point is needed. 


        

<hr>



### variable JACCHIA\_ROBERTS\_ATMOSPHERE 

```C++
const std::map<Altitude, std::tuple<Altitude, Density, Altitude> > astrea::astro::JACCHIA_ROBERTS_ATMOSPHERE;
```




<hr>



### variable MJDStart 

_A constant representing the start of the Modified Julian_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _epoch._
```C++
mp_units::quantity_point astrea::astro::MJDStart;
```



This is used as a reference point for Modified Julian Dates. 


        

<hr>



### variable NADIR\_RIC 

```C++
const astro::RadiusVector<astro::frames::dynamic::ric> astrea::astro::NADIR_RIC;
```




<hr>



### variable RADIAL\_RIC 

```C++
const astro::RadiusVector<astro::frames::dynamic::ric> astrea::astro::RADIAL_RIC;
```




<hr>
## Public Functions Documentation




### function all\_have\_valid\_transformation 

```C++
template<typename Tuple, typename Primary>
bool astrea::astro::all_have_valid_transformation () 
```




<hr>



### function all\_have\_valid\_transformation\_impl 

```C++
template<typename Tuple, typename Primary, std::size_t... I>
bool astrea::astro::all_have_valid_transformation_impl (
    std::index_sequence< I... >
) 
```




<hr>



### function assign\_id 

```C++
unsigned astrea::astro::assign_id () 
```




<hr>



### function calculate\_geocentric\_radius 

_Calculate the geocentric radius given latitude and Earth's radii._ 
```C++
template<IsCelestialBody auto body>
inline Distance astrea::astro::calculate_geocentric_radius (
    const Angle & lat
) 
```





**Parameters:**


* `lat` The latitude in radians. 
* `requatorial` The equatorial radius of the Earth. 
* `rPolar` The polar radius of the Earth. 



**Returns:**

The geocentric radius. 





        

<hr>



### function calculate\_local\_solar\_time 

_Calculate the local solar time for a given state._ 
```C++
Time astrea::astro::calculate_local_solar_time (
    const State & state
) 
```





**Parameters:**


* `state` The current state of the satellite. 



**Returns:**

The local solar time. 





        

<hr>



### function check\_all\_bodies\_share\_a\_parent 

_Checks if all bodies in the pack share the same parent._ 
```C++
template<IsCelestialReference auto first, IsCelestialReference auto... rest>
bool astrea::astro::check_all_bodies_share_a_parent () 
```





**Template parameters:**


* `first` The first celestial body in the pack to check. 
* `rest` The remaining celestial bodies in the pack to check. 



**Returns:**

true if all bodies share the same parent, false otherwise. 





        

<hr>



### function compose\_name 

_Helper function to compose the name of a_ [_**FixedOffsetFrame**_](structastrea_1_1astro_1_1FixedOffsetFrame.md) _based on its parent frame's name and its offset values. This generates a descriptive name that includes the parent frame and the specific offsets applied._
```C++
template<mp_units::symbol_text _parent_name_, Distance _x_, Distance _y_, Distance _z_>
inline auto astrea::astro::compose_name () 
```





**Template parameters:**


* `_parent_name_` The name of the parent frame. 
* `_x_` The fixed offset in the x direction. 
* `_y_` The fixed offset in the y direction. 
* `_z_` The fixed offset in the z direction. 



**Returns:**

A basic\_fixed\_string representing the composed name of the [**FixedOffsetFrame**](structastrea_1_1astro_1_1FixedOffsetFrame.md), including the parent frame's name and the offset values. 





        

<hr>



### function compose\_name 

_Helper function to compose the name of a_ [_**FixedOffsetFrame**_](structastrea_1_1astro_1_1FixedOffsetFrame.md) _with ONLY angular offsets based on its parent frame's name and its offset values. This generates a descriptive name that includes the parent frame and the specific angular offsets applied._
```C++
template<mp_units::symbol_text _parent_name_, Angle _phi_, Angle _theta_, Angle _psi_>
inline auto astrea::astro::compose_name () 
```





**Template parameters:**


* `_parent_name_` The name of the parent frame. 
* `_phi_` The fixed offset angle around the x-axis. 
* `_theta_` The fixed offset angle around the y-axis. 



**Returns:**

A basic\_fixed\_string representing the composed name of the [**FixedOffsetFrame**](structastrea_1_1astro_1_1FixedOffsetFrame.md), including the parent frame's name and the angular offset values. 





        

<hr>



### function compose\_name 

_Helper function to compose the name of a_ [_**FixedOffsetFrame**_](structastrea_1_1astro_1_1FixedOffsetFrame.md) _with both spatial and angular offsets based on its parent frame's name and its offset values. This generates a descriptive name that includes the parent frame and the specific spatial and angular offsets applied._
```C++
template<mp_units::symbol_text _parent_name_, Distance _x_, Distance _y_, Distance _z_, Angle _phi_, Angle _theta_, Angle _psi_>
inline auto astrea::astro::compose_name () 
```





**Template parameters:**


* `_parent_name_` The name of the parent frame. 
* `_x_` The fixed offset in the x direction. 
* `_y_` The fixed offset in the y direction. 
* `_z_` The fixed offset in the z direction. 
* `_phi_` The fixed offset angle around the x-axis. 
* `_theta_` The fixed offset angle around the y-axis. 
* `_psi_` The fixed offset angle around the z-axis. 



**Returns:**

A basic\_fixed\_string representing the composed name of the [**FixedOffsetFrame**](structastrea_1_1astro_1_1FixedOffsetFrame.md), including the parent frame's name and the spatial and angular offset values. 





        

<hr>



### function compute\_mean\_element\_set 

_Compute the mean elements of a state by averaging its trajectory over whole revolutions._ 
```C++
MeanElementSet astrea::astro::compute_mean_element_set (
    const State & state,
    Integrator & integrator,
    const Vehicle & vehicle,
    std::size_t revolutions=1,
    std::size_t samplesPerRevolution=64,
    const GravParam & mu=get_mu < frames::primary.origin >()
) 
```



Flies the state with the given integrator (its equations of motion and force model) over a window of whole revolutions centred on the state's epoch, samples it at equal time steps, and averages the osculating DSST equinoctial coordinates: a, h, k, p and q by their mean, and the mean longitude by the intercept of a straight-line fit at the epoch. A first pass sizes the window from the osculating period and a second from the fitted mean motion. The result is consistent with the dynamics actually flown, needing no short-periodic theory.




**Parameters:**


* `state` The state, at the epoch the mean elements describe 
* `integrator` The integrator (and equations of motion) to fly the state with 
* `vehicle` The vehicle to fly 
* `revolutions` The number of revolutions to average over (at least one) 
* `samplesPerRevolution` The samples per revolution (at least eight) 
* `mu` The gravitational parameter of the central body 



**Returns:**

[**MeanElementSet**](classastrea_1_1astro_1_1MeanElementSet.md) The mean elements at the state's epoch, in the primary frame 




**Exception:**


* `std::invalid_argument` If fewer than one revolution or eight samples per revolution are requested 




        

<hr>



### function convert\_eccentric\_anomaly\_to\_mean\_anomaly 

_Convert the eccentric anomaly to the mean anomaly._ 
```C++
Angle astrea::astro::convert_eccentric_anomaly_to_mean_anomaly (
    const Angle & ea,
    const Unitless ecc
) 
```





**Parameters:**


* `ea` The eccentric anomaly. 
* `ecc` The eccentricity. Must be in [0, 1). 



**Returns:**

The mean anomaly. 




**Exception:**


* `std::domain_error` If the orbit is not elliptic. 




        

<hr>



### function convert\_mean\_anomaly\_to\_eccentric\_anomaly 

_Convert the mean anomaly to the eccentric anomaly by solving Kepler's equation with Halley's method._ 
```C++
Angle astrea::astro::convert_mean_anomaly_to_eccentric_anomaly (
    const Angle & ma,
    const Unitless ecc
) 
```



Keeps the revolution count of the input.




**Parameters:**


* `ma` The mean anomaly. 
* `ecc` The eccentricity. Must be in [0, 1). 



**Returns:**

The eccentric anomaly. 




**Exception:**


* `std::domain_error` If the orbit is not elliptic. 




        

<hr>



### function convert\_mean\_anomaly\_to\_true\_anomaly 

_Convert the mean anomaly to the true anomaly._ 
```C++
Angle astrea::astro::convert_mean_anomaly_to_true_anomaly (
    const Angle & ma,
    const Unitless ecc
) 
```



Exact for elliptic orbits (Kepler's equation is solved to machine precision), and keeps the revolution count of the input, so a mean anomaly in [0, 2π) gives a true anomaly in [0, 2π) and 3π gives 3π for a circular orbit. For hyperbolic orbits (e &gt; 1), the mean anomaly is the mean hyperbolic anomaly.




**Parameters:**


* `ma` The mean anomaly. 
* `ecc` The eccentricity. Must not be negative or equal to one. 



**Returns:**

The true anomaly. 




**Exception:**


* `std::domain_error` If the eccentricity is negative or the orbit is parabolic. 




        

<hr>



### function convert\_true\_anomaly\_to\_mean\_anomaly 

_Convert the true anomaly to the mean anomaly._ 
```C++
Angle astrea::astro::convert_true_anomaly_to_mean_anomaly (
    const Angle & ta,
    const Unitless ecc
) 
```



Exact for elliptic orbits, and keeps the revolution count of the input. For hyperbolic orbits (e &gt; 1), the mean anomaly is the mean hyperbolic anomaly.




**Parameters:**


* `ta` The true anomaly. 
* `ecc` The eccentricity. Must not be negative or equal to one. 



**Returns:**

Angle The mean anomaly. 




**Exception:**


* `std::domain_error` If the eccentricity is negative, the orbit is parabolic, or the true anomaly of a hyperbolic orbit is beyond its asymptote. 




        

<hr>



### function epoch\_to\_julian\_date 

_Convert a string representation of a date to a_ [_**JulianDate**_](namespaceastrea_1_1astro.md#typedef-juliandate) _object._
```C++
JulianDate astrea::astro::epoch_to_julian_date (
    const std::string & epoch,
    const std::string format="%Y-%m-%d %H:%M:%S"
) 
```





**Parameters:**


* `epoch` The date string to convert. 
* `format` The format of the date string, default is "%Y-%m-%d %H:%M:%S". 



**Returns:**

[**JulianDate**](namespaceastrea_1_1astro.md#typedef-juliandate) The [**JulianDate**](namespaceastrea_1_1astro.md#typedef-juliandate) representation of the input date. 




**Exception:**


* `std::invalid_argument` If the epoch does not match the format or contains unparsed trailing characters. 




        

<hr>



### function equivalent 

```C++
template<IsOrigin Lhs, IsOrigin Rhs>
bool astrea::astro::equivalent (
    Lhs lhs,
    Rhs rhs
) 
```




<hr>



### function equivalent 

```C++
template<IsAxis Lhs, IsAxis Rhs>
bool astrea::astro::equivalent (
    Lhs lhs,
    Rhs rhs
) 
```




<hr>



### function equivalent 

_Checks if two frames are equivalent, considering their parent frames and any fixed offsets (spatial or angular)._ 
```C++
template<IsFrame Lhs, IsFrame Rhs>
bool astrea::astro::equivalent (
    Lhs lhs,
    Rhs rhs
) 
```





**Template parameters:**


* `Lhs` The type of the left-hand side frame. 
* `Rhs` The type of the right-hand side frame. 



**Parameters:**


* `lhs` The left-hand side frame instance. 
* `rhs` The right-hand side frame instance. 



**Returns:**

true if both frames are equivalent, false otherwise. 





        

<hr>



### function equivalent 

```C++
template<IsFrame Lhs, IsFrame Rhs>
bool astrea::astro::equivalent (
    Lhs t,
    Rhs u
) 
```





**Template parameters:**


* `Lhs` The type of the left-hand side frame. 
* `Rhs` The type of the right-hand side frame. 



**Parameters:**


* `lhs` The left-hand side frame instance. 
* `rhs` The right-hand side frame instance. 



**Returns:**

true if both frames are equivalent, false otherwise. 





        

<hr>



### function f\_to\_fixed\_string 

_Helper function to convert a double value to a fixed string at compile time. This is used for generating frame names that include the offset values._ 
```C++
template<utilities::double_wrapper _N_>
inline auto astrea::astro::f_to_fixed_string () 
```





**Template parameters:**


* `_N_` The double value to convert to a fixed string, wrapped in a double\_wrapper for constexpr processing. 



**Returns:**

A basic\_fixed\_string representing the double value as a string, suitable for use in frame names. The string will include the numerical value with a specified precision, and will be null-terminated. 





        

<hr>



### function find\_atmospheric\_density 

_Primary template for atmospheric density — returns zero by default._ 
```C++
template<auto _body_, auto..., typename... Args>
inline Density astrea::astro::find_atmospheric_density (
    const State &,
    const Args & ...
) 
```




<hr>



### function find\_atmospheric\_density&lt; moons::Titan &gt; 

_Find the atmospheric density for Titan using a tabulated model._ 
```C++
template<>
inline Density astrea::astro::find_atmospheric_density< moons::Titan > (
    const State & state
) 
```





**Parameters:**


* `state` The current [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector (position and velocity). 



**Returns:**

Density The atmospheric density at the position encoded in `state`. 





        

<hr>



### function find\_atmospheric\_density&lt; planets::Earth, EarthAtmosphereModel::HARRIS\_PRIESTER &gt; 

_Find the atmospheric density for Earth using the Harris-Priester model._ 
```C++
template<>
inline Density astrea::astro::find_atmospheric_density< planets::Earth, EarthAtmosphereModel::HARRIS_PRIESTER > (
    const State & state
) 
```





**Parameters:**


* `state` The current [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector (position and velocity). 



**Returns:**

Density The atmospheric density at the position encoded in `state`. 





        

<hr>



### function find\_atmospheric\_density&lt; planets::Earth, EarthAtmosphereModel::JACCHIA\_ROBERTS &gt; 

_Find the atmospheric density for Earth using the Jacchia-Roberts model._ 
```C++
template<>
inline Density astrea::astro::find_atmospheric_density< planets::Earth, EarthAtmosphereModel::JACCHIA_ROBERTS > (
    const State & state
) 
```





**Parameters:**


* `state` The current [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector (position and velocity). 



**Returns:**

Density The atmospheric density at the position encoded in `state`. 





        

<hr>



### function find\_atmospheric\_density&lt; planets::Earth, EarthAtmosphereModel::NRLMSISE00 &gt; 

_Find the atmospheric density for Earth using the NRLMSISE-00 model._ 
```C++
template<>
inline Density astrea::astro::find_atmospheric_density< planets::Earth, EarthAtmosphereModel::NRLMSISE00 > (
    const State & state,
    const SpaceWeatherParameters & spaceWeatherParameters
) 
```





**Parameters:**


* `state` The current [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector (position and velocity). 
* `spaceWeatherParameters` The space weather parameters (F10.7, F10.7a, Ap) required by the NRLMSISE-00 model. 



**Returns:**

Density The atmospheric density at the position encoded in `state`. 





        

<hr>



### function find\_atmospheric\_density&lt; planets::Mars &gt; 

_Find the atmospheric density for Mars using a tabulated model._ 
```C++
template<>
inline Density astrea::astro::find_atmospheric_density< planets::Mars > (
    const State & state
) 
```





**Parameters:**


* `state` The current [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector (position and velocity). 



**Returns:**

Density The atmospheric density at the position encoded in `state`. 





        

<hr>



### function find\_atmospheric\_density&lt; planets::Venus &gt; 

_Find the atmospheric density for Venus using a tabulated model._ 
```C++
template<>
inline Density astrea::astro::find_atmospheric_density< planets::Venus > (
    const State & state
) 
```





**Parameters:**


* `state` The current [**Cartesian**](classastrea_1_1astro_1_1Cartesian.md) state vector (position and velocity). 



**Returns:**

Density The atmospheric density at the position encoded in `state`. 





        

<hr>



### function find\_axis\_in\_ancestors 

```C++
template<IsAxis Axis_T, IsAxis Axis_U>
inline auto astrea::astro::find_axis_in_ancestors (
    Axis_T axis,
    Axis_U target
) 
```




<hr>



### function find\_common\_ancestor 

```C++
template<IsAxis Axis_T, IsAxis Axis_U>
inline auto astrea::astro::find_common_ancestor (
    Axis_T axis,
    Axis_U axis_u
) 
```




<hr>



### function find\_common\_ancestor 

_Finds the closest common ancestor of the given celestial bodies._ 
```C++
template<IsCelestialReference auto... bodies>
auto astrea::astro::find_common_ancestor () 
```




* 1 body → that body itself.
* ≥ 2 planets → SolarSystemBarycenter (the only common ancestor of independent planets).
* 1 planet → that planet if all other bodies are in its system, else SolarSystemBarycenter.
* 0 planets → only moons, check if they share a parent, else SolarSystemBarycenter.






**Template parameters:**


* `Bodies` The celestial bodies to consider. 



**Returns:**

The common ancestor body value. 





        

<hr>



### function get\_acceleration\_at 

[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _fallback for get\_acceleration\_at._
```C++
template<auto _body_>
inline CartesianVector < Acceleration, get_parent_frame(_body_, axes::icrf )> astrea::astro::get_acceleration_at (
    const Date & date
) 
```



See get\_position\_at for usage notes. 


        

<hr>



### function get\_acceleration\_at\_impl 

```C++
template<typename Table_T, IsFrame auto frame>
inline CartesianVector < Acceleration, frame > astrea::astro::get_acceleration_at_impl (
    Date date
) 
```




<hr>



### function get\_acceleration\_relative\_to\_ancestor 

_Get the acceleration of a celestial body relative to the root at a specific date._ 
```C++
template<IsCelestialReference auto body, IsCelestialReference auto ancestor>
auto astrea::astro::get_acceleration_relative_to_ancestor (
    const Date & date
) 
```





**Parameters:**


* `date` The date at which to get the acceleration. 
* `id` The ID of the celestial body. 



**Returns:**

[**CartesianVector&lt;Acceleration, frames::solar\_system\_barycenter::icrf&gt;**](structastrea_1_1astro_1_1CartesianVector.md) The acceleration vector of the celestial body relative to the root. 





        

<hr>



### function get\_axial\_tilt 

_Get the axial tilt of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline Angle astrea::astro::get_axial_tilt () 
```





**Returns:**

Angle Reference to the axial tilt of the celestial body. 





        

<hr>



### function get\_body\_fixed\_frame 

_Get the body-fixed rotating frame for a celestial body._ 
```C++
template<IsCelestialBody auto body>
inline auto astrea::astro::get_body_fixed_frame () 
```



Returns a Z-rotation body-fixed frame for `body`. For well-known bodies (e.g. Earth) an explicit specialization in the appropriate platform header returns the canonical named frame instance so that existing [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) specializations are reused.




**Template parameters:**


* `body` The celestial body NTTP. 



**Returns:**

A constexpr [**BodyFixedFrame**](structastrea_1_1astro_1_1BodyFixedFrame.md) value centred at body. 





        

<hr>



### function get\_body\_type 

_Get the type of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline CelestialBodyType astrea::astro::get_body_type () 
```





**Returns:**

[**CelestialBodyType**](namespaceastrea_1_1astro.md#enum-celestialbodytype) Reference to the type of the celestial body. 





        

<hr>



### function get\_celestial\_body\_parameters 

```C++
template<auto _body_>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters () = delete
```



Primary template — must be specialized for each body. Uses unconstrained auto _body_ so GCC can match explicit specializations of the form get\_celestial\_body\_parameters&lt;planets::Earth&gt;(). 


        

<hr>



### function get\_celestial\_body\_parameters&lt; moons::Callisto &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< moons::Callisto > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; moons::Deimos &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< moons::Deimos > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; moons::Europa &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< moons::Europa > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; moons::Ganymede &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< moons::Ganymede > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; moons::Iapetus &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< moons::Iapetus > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; moons::Io &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< moons::Io > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; moons::Moon &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< moons::Moon > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; moons::Oberon &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< moons::Oberon > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; moons::Phobos &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< moons::Phobos > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; moons::Rhea &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< moons::Rhea > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; moons::Titan &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< moons::Titan > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; moons::Titania &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< moons::Titania > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; moons::Triton &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< moons::Triton > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; planets::Earth &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< planets::Earth > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; planets::Jupiter &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< planets::Jupiter > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; planets::Mars &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< planets::Mars > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; planets::Mercury &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< planets::Mercury > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; planets::Neptune &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< planets::Neptune > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; planets::Saturn &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< planets::Saturn > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; planets::Uranus &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< planets::Uranus > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; planets::Venus &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< planets::Venus > () 
```




<hr>



### function get\_celestial\_body\_parameters&lt; star::Sun &gt; 

```C++
template<>
inline CelestialBodyParameters astrea::astro::get_celestial_body_parameters< star::Sun > () 
```




<hr>



### function get\_chebyshev\_table\_coefficients 

_Get the Chebyshev polynomial coefficients for the celestial body at a specific date._ 
```C++
template<typename Table_T>
inline auto astrea::astro::get_chebyshev_table_coefficients (
    Date date
) 
```





**Template parameters:**


* `Table_T` The Chebyshev table type to use for interpolation. 



**Parameters:**


* `date` The date at which to get the Chebyshev coefficients. 



**Returns:**

A tuple containing references to the x, y, and z Chebyshev coefficient vectors. 





        

<hr>



### function get\_covariance\_element\_matrix 

```C++
template<typename StateArrayType>
inline auto astrea::astro::get_covariance_element_matrix () 
```




<hr>



### function get\_covariance\_rate\_element\_matrix 

```C++
template<typename StateArrayType>
inline auto astrea::astro::get_covariance_rate_element_matrix () 
```




<hr>



### function get\_crash\_radius 

_Get the crash radius of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline Distance astrea::astro::get_crash_radius () 
```





**Returns:**

Distance Reference to the crash radius of the celestial body. 





        

<hr>



### function get\_dcm 

_Get the_ [_**Direction**_](namespaceastrea_1_1astro.md#typedef-direction) _Cosine Matrix (_[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _) for the J2000 to ICRF at a given date._
```C++
template<IsFrame auto frame, IsFrame auto frame_u>
inline DirectionCosineMatrix < frame, frame_u > astrea::astro::get_dcm (
    const Date & date
) 
```





**Parameters:**


* `date` The date for which to get the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm). 



**Returns:**

[**DirectionCosineMatrix&lt;frame, frame\_u&gt;**](structastrea_1_1astro_1_1DirectionCosineMatrix.md) The [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) from frame\_u to frame.


[https://ntrs.nasa.gov/api/citations/20220014814/downloads/NASA](https://ntrs.nasa.gov/api/citations/20220014814/downloads/NASA)%20TP%2020220014814%20final.pdf 


        

<hr>



### function get\_dcm 

_Get the_ [_**Direction**_](namespaceastrea_1_1astro.md#typedef-direction) _Cosine Matrix (_[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _) for the body-fixed frame at a given date._
```C++
template<IsFrame auto in_frame, IsFrame auto out_frame>
inline DirectionCosineMatrix < in_frame, out_frame > astrea::astro::get_dcm (
    const Date & date
) 
```



Get the [**Direction**](namespaceastrea_1_1astro.md#typedef-direction) Cosine Matrix ([**DCM**](namespaceastrea_1_1astro.md#typedef-dcm)) for the J2000 to ICRF at a given date.




**Template parameters:**


* `in_frame` The input frame type, must be ICRF and share the same origin as out\_frame. 
* `out_frame` The output frame type, must be FIXED\_ROTATING and share the same origin as in\_frame. 



**Parameters:**


* `date` The date for which to get the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm). 



**Returns:**

[**DirectionCosineMatrix&lt;in\_frame, out\_frame&gt;**](structastrea_1_1astro_1_1DirectionCosineMatrix.md) The [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) from in\_frame to out\_frame. 





        

<hr>



### function get\_dcm 

_Get the_ [_**Direction**_](namespaceastrea_1_1astro.md#typedef-direction) _Cosine Matrix (_[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _) for a synodic frame at a given date._
```C++
template<IsFrame auto in_frame, IsFrame auto out_frame>
inline DirectionCosineMatrix < in_frame, out_frame > astrea::astro::get_dcm (
    const Date & date
) 
```



Get the [**Direction**](namespaceastrea_1_1astro.md#typedef-direction) Cosine Matrix ([**DCM**](namespaceastrea_1_1astro.md#typedef-dcm)) for the J2000 to ICRF at a given date.




**Template parameters:**


* `in_frame` The input frame type, must be ICRF and share the same origin as out\_frame. 
* `out_frame` The output frame type, must be SYNODIC and share the same origin as in\_frame. 



**Parameters:**


* `date` The date for which to get the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm). 



**Returns:**

[**DirectionCosineMatrix&lt;in\_frame, out\_frame&gt;**](structastrea_1_1astro_1_1DirectionCosineMatrix.md) The [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) from in\_frame to out\_frame. 





        

<hr>



### function get\_dcm 

_Retrieves the direction cosine matrix representing the fixed angular offset from the parent frame to the given_ [_**FixedOffsetFrame**_](structastrea_1_1astro_1_1FixedOffsetFrame.md) _._
```C++
template<IsFrame auto parent, IsFrame auto frame>
inline DirectionCosineMatrix < parent, frame > astrea::astro::get_dcm (
    const Date & date
) 
```



Get the [**Direction**](namespaceastrea_1_1astro.md#typedef-direction) Cosine Matrix ([**DCM**](namespaceastrea_1_1astro.md#typedef-dcm)) for the J2000 to ICRF at a given date.




**Template parameters:**


* `frame` The [**FixedOffsetFrame**](structastrea_1_1astro_1_1FixedOffsetFrame.md) type for which to retrieve the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm). 
* `parent` The parent frame type to which the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) should be obtained. 



**Returns:**

[**DirectionCosineMatrix&lt;parent, frame&gt;**](structastrea_1_1astro_1_1DirectionCosineMatrix.md) The direction cosine matrix from the parent frame to the given [**FixedOffsetFrame**](structastrea_1_1astro_1_1FixedOffsetFrame.md). 





        

<hr>



### function get\_dcm 

[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _from any Earth-centred ICRF frame to_[_**frames::earth::cep**_](structastrea_1_1astro_1_1frames_1_1earth_1_1cep.md) _(true equator and equinox of date)._
```C++
template<IsFrame auto in_frame, IsFrame auto out_frame>
inline DirectionCosineMatrix < in_frame, out_frame > astrea::astro::get_dcm (
    const Date & date
) 
```



Get the [**Direction**](namespaceastrea_1_1astro.md#typedef-direction) Cosine Matrix ([**DCM**](namespaceastrea_1_1astro.md#typedef-dcm)) for the J2000 to ICRF at a given date.


This is a constrained template rather than an explicit specialization on [**frames::earth::icrf**](structastrea_1_1astro_1_1frames_1_1earth_1_1icrf.md) so that it is also found through frames that are merely equivalent to [**frames::earth::icrf**](structastrea_1_1astro_1_1frames_1_1earth_1_1icrf.md), such as the common-ancestor frame the frame transformation machinery builds when composing rotations between two of the Earth's frames.




**Parameters:**


* `date` The date at which to compute the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm). 



**Returns:**

[**DirectionCosineMatrix&lt;in\_frame, out\_frame&gt;**](structastrea_1_1astro_1_1DirectionCosineMatrix.md) The [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) from the ICRF frame to [**frames::earth::cep**](structastrea_1_1astro_1_1frames_1_1earth_1_1cep.md) at the given date.




**Note:**

D. Vallado, "Fundamentals of Astrodynamics and Applications," 4th ed., Section 3.7 (IAU-76/FK5). 





        

<hr>



### function get\_dcm 

[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _from_[_**frames::earth::icrf**_](structastrea_1_1astro_1_1frames_1_1earth_1_1icrf.md) _to_[_**frames::earth::teme**_](structastrea_1_1astro_1_1frames_1_1earth_1_1teme.md) _(true equator, mean equinox of date)._
```C++
template<IsFrame auto in_frame, IsFrame auto out_frame>
inline DirectionCosineMatrix < in_frame, out_frame > astrea::astro::get_dcm (
    const Date & date
) 
```



Get the [**Direction**](namespaceastrea_1_1astro.md#typedef-direction) Cosine Matrix ([**DCM**](namespaceastrea_1_1astro.md#typedef-dcm)) for the J2000 to ICRF at a given date.


The TEME frame is the true-of-date frame ([**frames::earth::cep**](structastrea_1_1astro_1_1frames_1_1earth_1_1cep.md)) rotated about the pole by the equation of the equinoxes, so that its x-axis points at the mean, rather than true, equinox of date. This is the frame in which SGP4 general perturbations data are published.




**Parameters:**


* `date` The date at which to compute the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm). 



**Returns:**

[**DirectionCosineMatrix&lt;frames::earth::icrf, frames::earth::teme&gt;**](structastrea_1_1astro_1_1DirectionCosineMatrix.md) The [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) from [**frames::earth::icrf**](structastrea_1_1astro_1_1frames_1_1earth_1_1icrf.md) to [**frames::earth::teme**](structastrea_1_1astro_1_1frames_1_1earth_1_1teme.md) at the given date.




**Note:**

D. Vallado, P. Crawford, R. Hujsak, T.S. Kelso, "Revisiting Spacetrack Report #3," AIAA 2006-6753. The equation of the equinoxes is dpsi \* cos(eps), consistent with the apparent sidereal time used for the cep to itrf rotation. 





        

<hr>



### function get\_dcm 

[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _from any Earth-centred ICRF frame (including the canonical_[_**frames::earth::icrf**_](structastrea_1_1astro_1_1frames_1_1earth_1_1icrf.md) _) to any Earth-centred body-fixed frame._
```C++
template<IsFrame auto in_frame, IsFrame auto out_frame>
inline DirectionCosineMatrix < in_frame, out_frame > astrea::astro::get_dcm (
    const Date & date
) 
```



Get the [**Direction**](namespaceastrea_1_1astro.md#typedef-direction) Cosine Matrix ([**DCM**](namespaceastrea_1_1astro.md#typedef-dcm)) for the J2000 to ICRF at a given date.


The explicit template&lt;&gt; specialization was replaced with this constrained template so that HasDcm&lt;earth::icrf, earth::earth\_fixed&gt; (and similar requires-expressions) can find this overload. GCC 15 does not locate explicit template&lt;&gt; specializations when checking concept requires-expressions with constrained-auto NTTP arguments. 


        

<hr>



### function get\_dcm 

_Get the_ [_**Direction**_](namespaceastrea_1_1astro.md#typedef-direction) _Cosine Matrix (_[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _) for the J2000 to ICRF at a given date._
```C++
template<IsFrame auto frame, IsFrame auto frame_u>
inline DCM < frame, frame_u > astrea::astro::get_dcm (
    const Date & date
) = delete
```





**Parameters:**


* `date` The date for which to get the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm). 



**Returns:**

[**DirectionCosineMatrix&lt;frame, frame\_u&gt;**](structastrea_1_1astro_1_1DirectionCosineMatrix.md) The [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) from frame\_u to frame.


[https://ntrs.nasa.gov/api/citations/20220014814/downloads/NASA](https://ntrs.nasa.gov/api/citations/20220014814/downloads/NASA)%20TP%2020220014814%20final.pdf


Get the [**Direction**](namespaceastrea_1_1astro.md#typedef-direction) Cosine Matrix ([**DCM**](namespaceastrea_1_1astro.md#typedef-dcm)) for the J2000 to ICRF at a given date.




**Template parameters:**


* `in_frame` The input frame type, must be ICRF and share the same origin as out\_frame. 
* `out_frame` The output frame type, must be FIXED\_ROTATING and share the same origin as in\_frame. 



**Parameters:**


* `date` The date for which to get the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm). 



**Returns:**

[**DirectionCosineMatrix&lt;in\_frame, out\_frame&gt;**](structastrea_1_1astro_1_1DirectionCosineMatrix.md) The [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) from in\_frame to out\_frame.


Get the [**Direction**](namespaceastrea_1_1astro.md#typedef-direction) Cosine Matrix ([**DCM**](namespaceastrea_1_1astro.md#typedef-dcm)) for the J2000 to ICRF at a given date.




**Template parameters:**


* `in_frame` The input frame type, must be ICRF and share the same origin as out\_frame. 
* `out_frame` The output frame type, must be SYNODIC and share the same origin as in\_frame. 



**Parameters:**


* `date` The date for which to get the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm). 



**Returns:**

[**DirectionCosineMatrix&lt;in\_frame, out\_frame&gt;**](structastrea_1_1astro_1_1DirectionCosineMatrix.md) The [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) from in\_frame to out\_frame.


Get the [**Direction**](namespaceastrea_1_1astro.md#typedef-direction) Cosine Matrix ([**DCM**](namespaceastrea_1_1astro.md#typedef-dcm)) for the J2000 to ICRF at a given date.




**Template parameters:**


* `frame` The [**FixedOffsetFrame**](structastrea_1_1astro_1_1FixedOffsetFrame.md) type for which to retrieve the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm). 
* `parent` The parent frame type to which the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) should be obtained. 



**Returns:**

[**DirectionCosineMatrix&lt;parent, frame&gt;**](structastrea_1_1astro_1_1DirectionCosineMatrix.md) The direction cosine matrix from the parent frame to the given [**FixedOffsetFrame**](structastrea_1_1astro_1_1FixedOffsetFrame.md).


Get the [**Direction**](namespaceastrea_1_1astro.md#typedef-direction) Cosine Matrix ([**DCM**](namespaceastrea_1_1astro.md#typedef-dcm)) for the J2000 to ICRF at a given date.


This is a constrained template rather than an explicit specialization on [**frames::earth::icrf**](structastrea_1_1astro_1_1frames_1_1earth_1_1icrf.md) so that it is also found through frames that are merely equivalent to [**frames::earth::icrf**](structastrea_1_1astro_1_1frames_1_1earth_1_1icrf.md), such as the common-ancestor frame the frame transformation machinery builds when composing rotations between two of the Earth's frames.




**Parameters:**


* `date` The date at which to compute the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm). 



**Returns:**

[**DirectionCosineMatrix&lt;in\_frame, out\_frame&gt;**](structastrea_1_1astro_1_1DirectionCosineMatrix.md) The [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) from the ICRF frame to [**frames::earth::cep**](structastrea_1_1astro_1_1frames_1_1earth_1_1cep.md) at the given date.




**Note:**

D. Vallado, "Fundamentals of Astrodynamics and Applications," 4th ed., Section 3.7 (IAU-76/FK5).


Get the [**Direction**](namespaceastrea_1_1astro.md#typedef-direction) Cosine Matrix ([**DCM**](namespaceastrea_1_1astro.md#typedef-dcm)) for the J2000 to ICRF at a given date.


The TEME frame is the true-of-date frame ([**frames::earth::cep**](structastrea_1_1astro_1_1frames_1_1earth_1_1cep.md)) rotated about the pole by the equation of the equinoxes, so that its x-axis points at the mean, rather than true, equinox of date. This is the frame in which SGP4 general perturbations data are published.




**Parameters:**


* `date` The date at which to compute the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm). 



**Returns:**

[**DirectionCosineMatrix&lt;frames::earth::icrf, frames::earth::teme&gt;**](structastrea_1_1astro_1_1DirectionCosineMatrix.md) The [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) from [**frames::earth::icrf**](structastrea_1_1astro_1_1frames_1_1earth_1_1icrf.md) to [**frames::earth::teme**](structastrea_1_1astro_1_1frames_1_1earth_1_1teme.md) at the given date.




**Note:**

D. Vallado, P. Crawford, R. Hujsak, T.S. Kelso, "Revisiting Spacetrack Report #3," AIAA 2006-6753. The equation of the equinoxes is dpsi \* cos(eps), consistent with the apparent sidereal time used for the cep to itrf rotation.


Get the [**Direction**](namespaceastrea_1_1astro.md#typedef-direction) Cosine Matrix ([**DCM**](namespaceastrea_1_1astro.md#typedef-dcm)) for the J2000 to ICRF at a given date.


The explicit template&lt;&gt; specialization was replaced with this constrained template so that HasDcm&lt;earth::icrf, earth::earth\_fixed&gt; (and similar requires-expressions) can find this overload. GCC 15 does not locate explicit template&lt;&gt; specializations when checking concept requires-expressions with constrained-auto NTTP arguments. 


        

<hr>



### function get\_dcm&lt; frames::earth::cep, frames::earth::itrf &gt; 

[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _from_[_**frames::earth::cep**_](structastrea_1_1astro_1_1frames_1_1earth_1_1cep.md) _to frames::earth::itrf._
```C++
template<>
inline DirectionCosineMatrix < frames::earth::cep , frames::earth::itrf > astrea::astro::get_dcm< frames::earth::cep, frames::earth::itrf > (
    const Date & date
) 
```





**Parameters:**


* `date` The date at which to compute the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm). 



**Returns:**

[**DirectionCosineMatrix&lt;frames::earth::cep, frames::earth::itrf&gt;**](structastrea_1_1astro_1_1DirectionCosineMatrix.md) The [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) from [**frames::earth::cep**](structastrea_1_1astro_1_1frames_1_1earth_1_1cep.md) to frames::earth::itrf at the given date.




**Note:**

D. Vallado, "Fundamentals of Astrodynamics and Applications," 4th ed., Section 3.7 (IAU-76/FK5). 





        

<hr>



### function get\_dcm\_accel 

```C++
template<IsFrame auto frame, IsFrame auto frame_u>
inline DcmAccel < frame, frame_u > astrea::astro::get_dcm_accel (
    const Date & date
) = delete
```




<hr>



### function get\_dcm\_from\_root\_frame 

_Retrieves the accumulated direction cosine matrix from the root frame to the given_ [_**FixedOffsetFrame**_](structastrea_1_1astro_1_1FixedOffsetFrame.md) _by recursively composing the DCMs along the parent chain._
```C++
template<IsFixedOffsetFrame auto frame>
inline auto astrea::astro::get_dcm_from_root_frame () 
```




<hr>



### function get\_dcm\_rate 

_Get the_ [_**Direction**_](namespaceastrea_1_1astro.md#typedef-direction) _Cosine Matrix (_[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _) rate for the body-fixed frame at a given date._
```C++
template<IsFrame auto in_frame, IsFrame auto out_frame>
inline DirectionCosineMatrixRate < in_frame, out_frame > astrea::astro::get_dcm_rate (
    const Date & date
) 
```





**Template parameters:**


* `in_frame` The input frame type, must be ICRF and share the same origin as out\_frame. 
* `out_frame` The output frame type, must be FIXED\_ROTATING and share the same origin as in\_frame. 



**Parameters:**


* `date` The date for which to get the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) rate. 



**Returns:**

[**DirectionCosineMatrixRate&lt;in\_frame, out\_frame&gt;**](structastrea_1_1astro_1_1DirectionCosineMatrixRate.md) The [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) rate from in\_frame to out\_frame. 





        

<hr>



### function get\_dcm\_rate 

_Get the_ [_**Direction**_](namespaceastrea_1_1astro.md#typedef-direction) _Cosine Matrix (_[_**DCM**_](namespaceastrea_1_1astro.md#typedef-dcm) _) rate for the body-fixed frame at a given date._
```C++
template<IsFrame auto frame, IsFrame auto frame_u>
inline DcmRate < frame, frame_u > astrea::astro::get_dcm_rate (
    const Date & date
) = delete
```





**Template parameters:**


* `in_frame` The input frame type, must be ICRF and share the same origin as out\_frame. 
* `out_frame` The output frame type, must be FIXED\_ROTATING and share the same origin as in\_frame. 



**Parameters:**


* `date` The date for which to get the [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) rate. 



**Returns:**

[**DirectionCosineMatrixRate&lt;in\_frame, out\_frame&gt;**](structastrea_1_1astro_1_1DirectionCosineMatrixRate.md) The [**DCM**](namespaceastrea_1_1astro.md#typedef-dcm) rate from in\_frame to out\_frame. 





        

<hr>



### function get\_default\_space\_weather\_data 

_Return the path to the default Astro space weather data file._ 
```C++
std::filesystem::path astrea::astro::get_default_space_weather_data () 
```




<hr>



### function get\_eccentricity 

_Get the eccentricity of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline Unitless astrea::astro::get_eccentricity (
    Date date
) 
```





**Returns:**

Unitless Reference to the eccentricity of the celestial body. 





        

<hr>



### function get\_eccentricity\_rate 

_Get the eccentricity rate of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline BodyUnitlessPerTime astrea::astro::get_eccentricity_rate () 
```





**Returns:**

BodyUnitlessPerTime Reference to the eccentricity rate of the celestial body. 





        

<hr>



### function get\_equatorial\_radius 

_Get the equatorial radius of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline Distance astrea::astro::get_equatorial_radius () 
```





**Returns:**

Distance Reference to the equatorial radius of the celestial body. 





        

<hr>



### function get\_gravity\_coefficient\_file 

_Get the full set of gravitational coefficients of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline auto astrea::astro::get_gravity_coefficient_file () 
```





**Returns:**

Unitless Reference to the full set of gravitational coefficients of the celestial body. 





        

<hr>



### function get\_inclination 

_Get the inclination of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline Angle astrea::astro::get_inclination (
    Date date
) 
```





**Returns:**

Angle Reference to the inclination of the celestial body. 





        

<hr>



### function get\_inclination\_rate 

_Get the inclination rate of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline BodyAngularVelocity astrea::astro::get_inclination_rate () 
```





**Returns:**

BodyAngularVelocity Reference to the inclination rate of the celestial body. 





        

<hr>



### function get\_j2 

_Get the J2 gravitational coefficient of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline Unitless astrea::astro::get_j2 () 
```





**Returns:**

Unitless Reference to the J2 coefficient of the celestial body. 





        

<hr>



### function get\_j3 

_Get the J3 gravitational coefficient of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline Unitless astrea::astro::get_j3 () 
```





**Returns:**

Unitless Reference to the J3 coefficient of the celestial body. 





        

<hr>



### function get\_jacobian\_partial\_matrix 

```C++
template<typename StateArrayType>
inline auto astrea::astro::get_jacobian_partial_matrix () 
```




<hr>



### function get\_keplerian\_elements\_at 

_Get the_ [_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _elements of a celestial body at a specific date using a linear approximation._
```C++
template<auto _body_>
inline Keplerian < get_parent_frame(_body_, axes::icrf )> astrea::astro::get_keplerian_elements_at (
    Date date
) 
```



This uses the JPL approximate-positions algorithm: [https://ssd.jpl.nasa.gov/celestial\_bodies/approx\_pos.html](https://ssd.jpl.nasa.gov/celestial_bodies/approx_pos.html)


Bodies that have get\_linear\_expansion\_coefficients specialized use the full perturbation-corrected mean anomaly. All other bodies fall back to the default zero-coefficient implementation (Me = L - w).




**Parameters:**


* `date` The date at which to compute the elements. 



**Returns:**

[**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) The approximate [**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) elements at the given date. 





        

<hr>



### function get\_linear\_expansion\_coefficients 

_Get the linear expansion coefficients for the celestial body's mean anomaly correction._ 
```C++
template<IsCelestialReference auto body>
inline CoefficientPack astrea::astro::get_linear_expansion_coefficients () 
```



Default implementation returns zero coefficients (no perturbation terms), which reduces to Me = L - w. Specialize for bodies that need it (e.g. outer planets).




**Returns:**

[**CoefficientPack**](namespaceastrea_1_1astro.md#typedef-coefficientpack) A tuple containing (B, C, S, F) coefficients. 





        

<hr>



### function get\_linear\_expansion\_coefficients&lt; planets::Jupiter &gt; 

_Get the linear expansion coefficients for Jupiter's orbital elements._ 
```C++
template<>
inline CoefficientPack astrea::astro::get_linear_expansion_coefficients< planets::Jupiter > () 
```



This function returns a tuple containing the coefficients for the linear expansion of Jupiter's orbital elements, which are used to compute the position and velocity of Jupiter over time.




**Returns:**

[**CoefficientPack**](namespaceastrea_1_1astro.md#typedef-coefficientpack) A tuple containing the linear expansion coefficients. 





        

<hr>



### function get\_linear\_expansion\_coefficients&lt; planets::Neptune &gt; 

_Get the coefficients for the linear expansion of Neptune's orbital elements._ 
```C++
template<>
inline CoefficientPack astrea::astro::get_linear_expansion_coefficients< planets::Neptune > () 
```



This function returns a tuple containing the coefficients for the linear expansion of Neptune's orbital elements, which are used to compute the position and velocity of Neptune over time.




**Returns:**

[**CoefficientPack**](namespaceastrea_1_1astro.md#typedef-coefficientpack) A tuple containing the coefficients for the linear expansion. 





        

<hr>



### function get\_linear\_expansion\_coefficients&lt; planets::Saturn &gt; 

_Get the coefficients for the linear expansion of Saturn's orbital elements._ 
```C++
template<>
inline CoefficientPack astrea::astro::get_linear_expansion_coefficients< planets::Saturn > () 
```



This function returns a tuple containing the coefficients used in the linear expansion of Saturn's orbital elements, which are essential for calculating its position and motion over time.




**Returns:**

[**CoefficientPack**](namespaceastrea_1_1astro.md#typedef-coefficientpack) A tuple containing the coefficients for the linear expansion. 





        

<hr>



### function get\_linear\_expansion\_coefficients&lt; planets::Uranus &gt; 

_Get the coefficients for the linear expansion of Uranus' orbital elements._ 
```C++
template<>
inline CoefficientPack astrea::astro::get_linear_expansion_coefficients< planets::Uranus > () 
```



This function returns a tuple containing the coefficients used in the linear expansion of Uranus' orbital elements, which are essential for calculating its position and motion over time.




**Returns:**

[**CoefficientPack**](namespaceastrea_1_1astro.md#typedef-coefficientpack) A tuple containing the coefficients for the linear expansion. 





        

<hr>



### function get\_longitude\_of\_perigee 

_Get the longitude of perigee of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline Angle astrea::astro::get_longitude_of_perigee (
    Date date
) 
```





**Returns:**

Angle Reference to the longitude of perigee of the celestial body. 





        

<hr>



### function get\_longitude\_of\_perigee\_rate 

_Get the longitude of perigee rate of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline BodyAngularVelocity astrea::astro::get_longitude_of_perigee_rate () 
```





**Returns:**

BodyAngularVelocity Reference to the longitude of perigee rate of the celestial body. 





        

<hr>



### function get\_mass 

_Get the mass of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline Mass astrea::astro::get_mass () 
```





**Returns:**

Mass Reference to the mass of the celestial body. 





        

<hr>



### function get\_mean\_anomaly 

_Get the mean anomaly of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline Angle astrea::astro::get_mean_anomaly (
    Date date
) 
```





**Returns:**

Angle Reference to the mean anomaly of the celestial body. 





        

<hr>



### function get\_mean\_longitude 

_Get the mean longitude of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline Angle astrea::astro::get_mean_longitude (
    Date date
) 
```





**Returns:**

Angle Reference to the mean longitude of the celestial body. 





        

<hr>



### function get\_mean\_longitude\_rate 

_Get the mean longitude rate of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline BodyAngularVelocity astrea::astro::get_mean_longitude_rate () 
```





**Returns:**

BodyAngularVelocity Reference to the mean longitude rate of the celestial body. 





        

<hr>



### function get\_mu 

_Get the gravitational parameter (mu) of the celestial body or barycenter._ 
```C++
template<IsCelestialReference auto body>
inline GravParam astrea::astro::get_mu () 
```



For a [**CelestialBody**](structastrea_1_1astro_1_1CelestialBody.md), returns its intrinsic mu from [**CelestialBodyParameters**](structastrea_1_1astro_1_1CelestialBodyParameters.md). For a [**Barycenter**](structastrea_1_1astro_1_1Barycenter.md), returns the sum of mu over all member bodies.




**Returns:**

GravParam The gravitational parameter. 





        

<hr>



### function get\_offset\_from\_frame 

_Retrieves the fixed spatial offset from the parent frame to the given_ [_**FixedOffsetFrame**_](structastrea_1_1astro_1_1FixedOffsetFrame.md) _._
```C++
template<IsFixedOffsetFrame auto frame>
inline auto astrea::astro::get_offset_from_frame () 
```




<hr>



### function get\_offset\_from\_root\_frame 

_Retrieves the displacement from the root origin to the frame origin, expressed in root axes._ 
```C++
template<IsFixedOffsetFrame auto frame>
inline auto astrea::astro::get_offset_from_root_frame () 
```




<hr>



### function get\_parent 

```C++
template<IsOrigin Origin_T>
inline auto astrea::astro::get_parent (
    Origin_T origin
) 
```




<hr>



### function get\_parent 

_Get the parent body of a celestial body._ 
```C++
template<IsCelestialReference auto body>
auto astrea::astro::get_parent () 
```





**Template parameters:**


* `body` The celestial body to get the parent of. 



**Returns:**

The parent body of the given body. 




**Exception:**


* `std::logic_error` if the body does not have a parent. 




        

<hr>



### function get\_parent\_frame 

```C++
template<IsOrigin Origin_T, IsAxis Axis_T>
inline auto astrea::astro::get_parent_frame (
    Origin_T origin,
    Axis_T axis
) 
```




<hr>



### function get\_parent\_name 

```C++
template<IsOrigin Origin_T>
inline auto astrea::astro::get_parent_name (
    Origin_T origin
) 
```




<hr>



### function get\_planet\_from\_pack 

_Returns the single PLANET in the pack (assumes exactly one exists)._ 
```C++
template<IsCelestialReference auto first, IsCelestialReference auto... rest>
auto astrea::astro::get_planet_from_pack () 
```





**Template parameters:**


* `first` The first celestial body in the pack to check. 
* `rest` The remaining celestial bodies in the pack to check. 



**Returns:**

The celestial body in the pack that is a planet. 




**Exception:**


* `std::logic_error` if no planet is found in the pack. 




        

<hr>



### function get\_polar\_radius 

_Get the polar radius of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline Distance astrea::astro::get_polar_radius () 
```





**Returns:**

Distance Reference to the polar radius of the celestial body. 





        

<hr>



### function get\_position\_at 

[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _fallback for get\_position\_at._
```C++
template<auto _body_>
inline CartesianVector < Distance, get_parent_frame(_body_, axes::icrf )> astrea::astro::get_position_at (
    const Date & date
) 
```



Primary template declarations for ephemeris position/velocity (NTTP-based). Explicit specializations are provided in planet headers (Chebyshev ephemeris). The primary template definition ([**Keplerian**](classastrea_1_1astro_1_1Keplerian.md) fallback) is provided by [**default\_celestial\_body\_orbits.hpp**](default__celestial__body__orbits_8hpp.md), which [**celestial\_bodies.hpp**](celestial__bodies_8hpp.md) includes after all planet headers.


Used for bodies that have orbital element parameters but no Chebyshev ephemeris specialization (e.g. Phobos, Deimos, small moons). The result is expressed in the parent-body ICRF frame derived from the body's parent origin.


Bodies WITH an explicit get\_position\_at specialization (e.g. Earth, Jupiter when ephemeris is enabled) use that specialization in preference to this primary template. 


        

<hr>



### function get\_position\_at\_impl 

_Get the position of the celestial body at a specific date in a specified frame using Chebyshev polynomials._ 
```C++
template<typename Table_T, IsFrame auto frame>
inline CartesianVector < Distance, frame > astrea::astro::get_position_at_impl (
    Date date
) 
```





**Template parameters:**


* `Table_T` The Chebyshev table type to use for interpolation. 
* `frame` The frame type in which to return the position. 



**Parameters:**


* `date` The date at which to get the position of the celestial body. 



**Returns:**

[**CartesianVector&lt;Distance, frame&gt;**](structastrea_1_1astro_1_1CartesianVector.md) The position of the celestial body at the specified date in the specified frame. 





        

<hr>



### function get\_position\_relative\_to\_ancestor 

_Get the position of a celestial body relative to the root at a specific date._ 
```C++
template<IsCelestialReference auto body, IsCelestialReference auto ancestor>
auto astrea::astro::get_position_relative_to_ancestor (
    const Date & date
) 
```





**Parameters:**


* `date` The date at which to get the position. 
* `id` The ID of the celestial body. 



**Returns:**

[**CartesianVector&lt;Distance, frames::solar\_system\_barycenter::icrf&gt;**](structastrea_1_1astro_1_1CartesianVector.md) The position vector of the celestial body relative to the root. 





        

<hr>



### function get\_relative\_acceleration 

_Get the relative acceleration between two celestial bodies at a specific date._ 
```C++
template<IsCelestialReference auto body1, IsCelestialReference auto body2>
auto astrea::astro::get_relative_acceleration (
    const Date & date
) 
```





**Parameters:**


* `date` The date at which to get the relative acceleration. 
* `id1` The ID of the first celestial body. 
* `id2` The ID of the second celestial body. 



**Returns:**

[**CartesianVector&lt;Acceleration, frames::solar\_system\_barycenter::icrf&gt;**](structastrea_1_1astro_1_1CartesianVector.md) The relative acceleration vector from id2 to id1. 





        

<hr>



### function get\_relative\_position 

_Get the relative position between two celestial bodies at a specific date._ 
```C++
template<IsCelestialReference auto body1, IsCelestialReference auto body2>
auto astrea::astro::get_relative_position (
    const Date & date
) 
```





**Parameters:**


* `date` The date at which to get the relative position. 
* `id1` The ID of the first celestial body. 
* `id2` The ID of the second celestial body. 



**Returns:**

[**CartesianVector&lt;Distance, frame&gt;**](structastrea_1_1astro_1_1CartesianVector.md) The relative position vector from id2 to id1. 





        

<hr>



### function get\_relative\_velocity 

_Get the relative position between two celestial bodies at a specific date._ 
```C++
template<IsCelestialReference auto body1, IsCelestialReference auto body2>
auto astrea::astro::get_relative_velocity (
    const Date & date
) 
```





**Parameters:**


* `date` The date at which to get the relative position. 
* `id1` The ID of the first celestial body. 
* `id2` The ID of the second celestial body. 



**Returns:**

[**CartesianVector&lt;Velocity, frames::solar\_system\_barycenter::icrf&gt;**](structastrea_1_1astro_1_1CartesianVector.md) The relative velocity vector from id2 to id1. 





        

<hr>



### function get\_reverse\_sequence 

_Get the reverse of a Tait-Bryan sequence (e.g., XYZ -&gt; ZYX)._ 
```C++
RotationSequence astrea::astro::get_reverse_sequence (
    RotationSequence sequence
) 
```




<hr>



### function get\_right\_ascension 

_Get the right ascension of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline Angle astrea::astro::get_right_ascension (
    Date date
) 
```





**Returns:**

Angle Reference to the right ascension of the celestial body. 





        

<hr>



### function get\_right\_ascension\_rate 

_Get the right ascension rate of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline BodyAngularVelocity astrea::astro::get_right_ascension_rate () 
```





**Returns:**

BodyAngularVelocity Reference to the right ascension rate of the celestial body. 





        

<hr>



### function get\_root\_frame 

_Retrieves the root frame of a given fixed offset frame by recursively traversing the parent chain._ 
```C++
template<IsFixedOffsetFrame auto frame>
auto astrea::astro::get_root_frame () 
```





**Template parameters:**


* `frame` The fixed offset frame. 



**Returns:**

The root frame of the given fixed offset frame. 





        

<hr>



### function get\_rotation\_rate 

_Get the rotation rate of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline AngularVelocity astrea::astro::get_rotation_rate () 
```





**Returns:**

AngularVelocity Reference to the rotation rate of the celestial body. 





        

<hr>



### function get\_semimajor 

_Get the semimajor axis of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline Distance astrea::astro::get_semimajor (
    Date date
) 
```





**Returns:**

Distance Reference to the semimajor axis of the celestial body. 





        

<hr>



### function get\_semimajor\_rate 

_Get the semimajor axis rate of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline InterplanetaryVelocity astrea::astro::get_semimajor_rate () 
```





**Returns:**

InterplanetaryVelocity Reference to the semimajor axis rate of the celestial body. 





        

<hr>



### function get\_sequence\_numbers 

```C++
std::array< int, 3 > astrea::astro::get_sequence_numbers (
    RotationSequence sequence
) 
```




<hr>



### function get\_sidereal\_period 

_Get the sidereal period of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline Time astrea::astro::get_sidereal_period () 
```





**Returns:**

Time Reference to the sidereal period of the celestial body. 





        

<hr>



### function get\_sphere\_of\_influence 

_Get the sphere of influence of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline Distance astrea::astro::get_sphere_of_influence () 
```





**Returns:**

Distance Reference to the sphere of influence of the celestial body. 





        

<hr>



### function get\_stm\_element\_matrix 

```C++
template<typename StateArrayType>
inline auto astrea::astro::get_stm_element_matrix () 
```




<hr>



### function get\_stm\_rate\_element\_matrix 

```C++
template<typename StateArrayType>
inline auto astrea::astro::get_stm_rate_element_matrix () 
```




<hr>



### function get\_time\_since\_reference\_epoch 

```C++
template<IsCelestialBody auto body>
inline auto astrea::astro::get_time_since_reference_epoch (
    Date date
) 
```




<hr>



### function get\_true\_anomaly 

_Get the true anomaly of the celestial body._ 
```C++
template<IsCelestialBody auto body>
inline Angle astrea::astro::get_true_anomaly (
    Date date
) 
```





**Returns:**

Angle Reference to the true anomaly of the celestial body. 





        

<hr>



### function get\_variant\_index 

```C++
template<typename VariantType, typename T, std::size_t index>
std::size_t astrea::astro::get_variant_index () 
```




<hr>



### function get\_velocity\_at 

[_**Keplerian**_](classastrea_1_1astro_1_1Keplerian.md) _fallback for get\_velocity\_at._
```C++
template<auto _body_>
inline CartesianVector < Velocity, get_parent_frame(_body_, axes::icrf )> astrea::astro::get_velocity_at (
    const Date & date
) 
```



See get\_position\_at for usage notes. 


        

<hr>



### function get\_velocity\_at\_impl 

_Get the velocity of the celestial body at a specific date in a specified frame using Chebyshev polynomials._ 
```C++
template<typename Table_T, IsFrame auto frame>
inline CartesianVector < Velocity, frame > astrea::astro::get_velocity_at_impl (
    Date date
) 
```





**Template parameters:**


* `Table_T` The Chebyshev table type to use for interpolation. 
* `frame` The frame type in which to return the velocity. 



**Parameters:**


* `date` The date at which to get the velocity of the celestial body. 



**Returns:**

[**CartesianVector&lt;Velocity, frame&gt;**](structastrea_1_1astro_1_1CartesianVector.md) The velocity of the celestial body at the specified date in the specified frame. 





        

<hr>



### function get\_velocity\_relative\_to\_ancestor 

_Get the velocity of a celestial body relative to the root at a specific date._ 
```C++
template<IsCelestialReference auto body, IsCelestialReference auto ancestor>
auto astrea::astro::get_velocity_relative_to_ancestor (
    const Date & date
) 
```





**Parameters:**


* `date` The date at which to get the velocity. 
* `id` The ID of the celestial body. 



**Returns:**

[**CartesianVector&lt;Velocity, frames::solar\_system\_barycenter::icrf&gt;**](structastrea_1_1astro_1_1CartesianVector.md) The velocity vector of the celestial body relative to the root. 





        

<hr>



### function get\_x\_offset\_from\_lla 

_Retrieves the X offset from the given latitude, longitude, and altitude relative to the parent body-fixed frame._ 
```C++
template<IsBodyFixedFrame auto _parent_, Angle _lat_, Angle _lon_, Distance _alt_>
inline auto astrea::astro::get_x_offset_from_lla () 
```





**Template parameters:**


* `_parent_` The parent body-fixed frame. 
* `_lat_` The latitude in the parent frame. 
* `_lon_` The longitude in the parent frame. 
* `_alt_` The altitude in the parent frame. 



**Returns:**

The X offset in the parent frame. 





        

<hr>



### function get\_y\_offset\_from\_lla 

_Retrieves the Y offset from the given latitude, longitude, and altitude relative to the parent body-fixed frame._ 
```C++
template<IsBodyFixedFrame auto _parent_, Angle _lat_, Angle _lon_, Distance _alt_>
inline auto astrea::astro::get_y_offset_from_lla () 
```





**Template parameters:**


* `_parent_` The parent body-fixed frame. 
* `_lat_` The latitude in the parent frame. 
* `_lon_` The longitude in the parent frame. 
* `_alt_` The altitude in the parent frame. 



**Returns:**

The Y offset in the parent frame. 





        

<hr>



### function get\_z\_offset\_from\_lla 

_Retrieves the Z offset from the given latitude, longitude, and altitude relative to the parent body-fixed frame._ 
```C++
template<IsBodyFixedFrame auto _parent_, Angle _lat_, Angle _lon_, Distance _alt_>
inline auto astrea::astro::get_z_offset_from_lla () 
```





**Template parameters:**


* `_parent_` The parent body-fixed frame. 
* `_lat_` The latitude in the parent frame. 
* `_lon_` The longitude in the parent frame. 
* `_alt_` The altitude in the parent frame. 



**Returns:**

The Z offset in the parent frame. 





        

<hr>



### function has\_axis 

```C++
template<IsFrame Frame_T, IsAxis Axis_T>
inline auto astrea::astro::has_axis (
    Frame_T,
    Axis_T
) 
```




<hr>



### function has\_mean\_motion\_convention 

_Whether the mean motion of a mean element theory is defined, i.e. a relation between the mean semimajor axis and the secular rate of the mean anomaly is available._ 
```C++
inline bool astrea::astro::has_mean_motion_convention (
    const MeanElementTheory theory
) 
```



The relation is the first-order J2 relation shared by the Brouwer and Kozai theories, and used by SGP4 for its "Kozai" mean motion.




**Parameters:**


* `theory` The mean element theory. 



**Returns:**

True if the mean motion is defined for the theory. 





        

<hr>



### function has\_origin 

```C++
template<IsFrame Frame_T, IsOrigin Origin_T>
inline auto astrea::astro::has_origin (
    Frame_T,
    Origin_T
) 
```




<hr>



### function has\_osculating\_conversion 

_Whether astrea implements osculating &lt;-&gt; mean element conversions for a mean element theory._ 
```C++
inline bool astrea::astro::has_osculating_conversion (
    const MeanElementTheory theory
) 
```





**Parameters:**


* `theory` The mean element theory. 



**Returns:**

True if osculating &lt;-&gt; mean conversions are available for the theory. 





        

<hr>



### function has\_parent 

_Check if a celestial body has a parent body defined._ 
```C++
template<IsCelestialReference auto body>
bool astrea::astro::has_parent () 
```





**Template parameters:**


* `body` The celestial body to check. 



**Returns:**

true if the body has a parent, false otherwise. 





        

<hr>



### function has\_same\_axis 

_Concept to determine if two frames share the same axis._ 
```C++
template<IsFrame T, IsFrame U>
bool astrea::astro::has_same_axis (
    T t,
    U u
) 
```





**Template parameters:**


* `T` The first frame type to check. 
* `U` The second frame type to check. 



**Returns:**

true if both frames share the same axis, false otherwise. 





        

<hr>



### function has\_same\_origin 

_Concept to determine if two frames share the same origin._ 
```C++
template<IsFrame T, IsFrame U>
bool astrea::astro::has_same_origin (
    T t,
    U u
) 
```





**Template parameters:**


* `T` The first frame type to check. 
* `U` The second frame type to check. 



**Returns:**

true if both frames share the same origin, false otherwise. 





        

<hr>



### function has\_same\_parent 

_Helper function to determine if two frames share the same parent frame. This is used in the get\_dcm function for FixedOffsetFrames to ensure that the input and output frames share the same parent frame._ 
```C++
template<IsFrame T, IsFrame U>
bool astrea::astro::has_same_parent (
    T t,
    U u
) 
```





**Template parameters:**


* `T` The type of the first frame. 
* `U` The type of the second frame. 



**Parameters:**


* `t` An instance of the first frame type (not used, only for type deduction). 
* `u` An instance of the second frame type (not used, only for type deduction). 



**Returns:**

true if the frames share the same parent frame, false otherwise. 





        

<hr>



### function has\_same\_parent 

_Specialization of has\_same\_parent for frames that are both derived frames. This checks if the parent types are the same._ 
```C++
template<IsFrame T, IsFrame U>
bool astrea::astro::has_same_parent (
    T t,
    U u
) 
```





**Template parameters:**


* `T` The type of the first frame, must be a derived frame. 
* `U` The type of the second frame, must be a derived frame. 



**Parameters:**


* `t` An instance of the first frame type (not used, only for type deduction). 
* `u` An instance of the second frame type (not used, only for type deduction). 



**Returns:**

true if the frames share the same parent frame, false otherwise. 





        

<hr>



### function has\_same\_parent 

_Specialization of has\_same\_parent for frames that are both root frames. Root frames are considered to share the same parent (themselves)._ 
```C++
template<IsFrame T, IsFrame U>
bool astrea::astro::has_same_parent (
    T t,
    U u
) 
```





**Template parameters:**


* `T` The type of the first frame, must be a root frame. 
* `U` The type of the second frame, must be a root frame. 



**Parameters:**


* `t` An instance of the first frame type (not used, only for type deduction). 
* `u` An instance of the second frame type (not used, only for type deduction). 



**Returns:**

true if the frames share the same parent frame, false otherwise. 





        

<hr>



### function has\_secular\_rates 

_Whether astrea implements the secular rates of the mean elements for a mean element theory._ 
```C++
inline bool astrea::astro::has_secular_rates (
    const MeanElementTheory theory
) 
```





**Parameters:**


* `theory` The mean element theory. 



**Returns:**

True if secular rates are available for the theory. 





        

<hr>



### function have\_same\_misalignment 

_Checks if two fixed offset frames have the same angular misalignment._ 
```C++
template<IsFixedOffsetFrame Lhs, IsFixedOffsetFrame Rhs>
bool astrea::astro::have_same_misalignment (
    Lhs lhs,
    Rhs rhs
) 
```





**Template parameters:**


* `Lhs` The type of the left-hand side fixed offset frame. 
* `Rhs` The type of the right-hand side fixed offset frame. 



**Parameters:**


* `lhs` The left-hand side fixed offset frame instance. 
* `rhs` The right-hand side fixed offset frame instance. 



**Returns:**

true if both frames have the same angular misalignment, false otherwise. 





        

<hr>



### function have\_same\_offsets 

_Checks if two fixed offset frames have the same spatial offsets._ 
```C++
template<IsFixedOffsetFrame Lhs, IsFixedOffsetFrame Rhs>
bool astrea::astro::have_same_offsets (
    Lhs lhs,
    Rhs rhs
) 
```





**Template parameters:**


* `Lhs` The type of the left-hand side fixed offset frame. 
* `Rhs` The type of the right-hand side fixed offset frame. 



**Parameters:**


* `lhs` The left-hand side fixed offset frame instance. 
* `rhs` The right-hand side fixed offset frame instance. 



**Returns:**

true if both frames have the same spatial offsets, false otherwise. 





        

<hr>



### function is\_aligned\_with\_parent 

_Checks if a fixed offset frame is aligned with its parent frame._ 
```C++
template<IsFixedOffsetFrame Frame_T>
bool astrea::astro::is_aligned_with_parent (
    Frame_T frame
) 
```





**Template parameters:**


* `Frame_T` The type of the fixed offset frame. 



**Parameters:**


* `frame` The fixed offset frame instance. 



**Returns:**

true if the frame is aligned with its parent, false otherwise. 





        

<hr>



### function is\_ancestor\_of 

_Returns true if Ancestor is Body itself or appears anywhere in Body's parent chain._ 
```C++
template<IsCelestialReference auto ancestor, IsCelestialReference auto body>
bool astrea::astro::is_ancestor_of () 
```





**Template parameters:**


* `ancestor` The celestial body to check as an ancestor. 
* `body` The celestial body to check as a descendant. 



**Returns:**

true if Ancestor is the same as Body or is an ancestor of Body, false otherwise. 





        

<hr>



### function is\_proper\_euler\_sequence 

```C++
bool astrea::astro::is_proper_euler_sequence (
    RotationSequence sequence
) 
```




<hr>



### function is\_same\_body 

_Check if two celestial bodies are the same._ 
```C++
template<IsCelestialReference auto ancestor, IsCelestialReference auto body>
bool astrea::astro::is_same_body () 
```





**Template parameters:**


* `ancestor` The first celestial body to compare. 
* `body` The second celestial body to compare. 



**Returns:**

true if the two bodies are the same, false otherwise. 





        

<hr>



### function julian\_date\_to\_body\_sidereal\_time 

_Compute the equivalent of Greenwich Sidereal Time for an arbitrary celestial body._ 
```C++
template<IsCelestialBody auto body>
inline Angle astrea::astro::julian_date_to_body_sidereal_time (
    JulianDate date
) 
```



Computes the accumulated rotation angle of the body's prime meridian relative to its inertial reference direction since J2000, using the body's rotation rate.




**Parameters:**


* `date` The Julian date at which to evaluate the angle. 



**Returns:**

Angle The body's prime meridian rotation angle, wrapped to [0, 2π). 





        

<hr>



### function julian\_date\_to\_sidereal\_time 

_Convert a_ [_**JulianDate**_](namespaceastrea_1_1astro.md#typedef-juliandate) _to a string representation._
```C++
Angle astrea::astro::julian_date_to_sidereal_time (
    const JulianDate & date
) 
```





**Parameters:**


* `date` The [**JulianDate**](namespaceastrea_1_1astro.md#typedef-juliandate) to convert. 
* `format` The format of the output string, default is "%Y-%m-%d %H:%M:%S". 



**Returns:**

std::string The string representation of the [**JulianDate**](namespaceastrea_1_1astro.md#typedef-juliandate).




**Note:**

: This function uses an expantion that only works for Earth-centric sideral times. 





        

<hr>



### function make\_frame 

```C++
template<IsOrigin Origin_T, IsAxis Axis_T>
inline auto astrea::astro::make_frame (
    Origin_T origin,
    Axis_T axis
) 
```




<hr>



### function mean\_theory\_to\_string 

_Human-readable name of a mean element theory._ 
```C++
inline const char * astrea::astro::mean_theory_to_string (
    const MeanElementTheory theory
) 
```





**Parameters:**


* `theory` The mean element theory. 



**Returns:**

The name of the theory. 





        

<hr>



### function misalignment\_is\_zero 

```C++
template<IsAxis Axis_T>
bool astrea::astro::misalignment_is_zero (
    Axis_T axis
) 
```




<hr>



### function offset\_is\_zero 

```C++
template<IsOrigin Origin_T>
bool astrea::astro::offset_is_zero (
    Origin_T origin
) 
```




<hr>



### function operator\* 

_Scalar multiplication operator for_ [_**CartesianVector**_](structastrea_1_1astro_1_1CartesianVector.md) _._
```C++
template<typename Value_T, typename Value_U, IsFrame auto frame>
inline CartesianVector < decltype(Value_T{} *Value_U{}), frame > astrea::astro::operator* (
    const Value_U & scalar,
    const CartesianVector < Value_T, frame > & vec
) 
```





**Template parameters:**


* `T` The type of the vector components. 
* `U` The type of the scalar to multiply with. 



**Parameters:**


* `scalar` The scalar value to multiply with. 
* `vec` The [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md) to multiply. 



**Returns:**

[**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt;decltype(Value\_T{} \* Value\_U{}), frame&gt; A new [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md) that is the product of the scalar and the vector. 





        

<hr>



### function operator\* 

_Multiply the matrix by a scalar value (element-wise multiplication)._ 
```C++
template<typename Value_T, typename Value_U, IsFrame auto in_frame, IsFrame auto out_frame>
inline DcmInterface < decltype(Value_T{} *Value_U{}), in_frame, out_frame > astrea::astro::operator* (
    const Value_T & scalar,
    const DcmInterface < Value_U, in_frame, out_frame > & matrix
) 
```





**Parameters:**


* `scalar` The scalar value to multiply the matrix by. 



**Returns:**

[**DcmInterface**](structastrea_1_1astro_1_1DcmInterface.md) The resulting matrix from the scalar multiplication. 





        

<hr>



### function operator\* 

_Scalar multiplication operator for_ [_**AngularVelocities**_](classastrea_1_1astro_1_1AngularVelocities.md) _with an_[_**InertiaTensor**_](classastrea_1_1astro_1_1InertiaTensor.md) _._
```C++
template<IsFrame auto in_frame, IsFrame auto ref_frame>
CartesianVector < decltype(MomentOfInertia{} *AngularVelocity{}), in_frame > astrea::astro::operator* (
    const InertiaTensor < in_frame > & inertiaTensor,
    const AngularVelocities < in_frame, ref_frame > & vec
) 
```





**Template parameters:**


* `sequence` The specific sequence of rotations (e.g., RotationSequence::ZXZ). 
* `type` Whether the sequence is intrinsic or extrinsic. 
* `in_frame` The input frame type (e.g., ECI, ECEF). 
* `ref_frame` The output frame type (e.g., ECI, ECEF). 



**Parameters:**


* `inertiaTensor` The [**InertiaTensor**](classastrea_1_1astro_1_1InertiaTensor.md) to multiply with. 
* `vec` The [**AngularVelocities**](classastrea_1_1astro_1_1AngularVelocities.md) to multiply. 



**Returns:**

[**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt;decltype(MomentOfInertia{} \* AngularVelocity{}), in\_frame&gt; A new [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md) that is the product of the inertia tensor and the angle sequence velocity. 





        

<hr>



### function operator\* 

_Scalar multiplication operator for a quantity multiplied by_ [_**AngularAccelerations**_](classastrea_1_1astro_1_1AngularAccelerations.md) _, resulting in a_[_**CartesianVector**_](structastrea_1_1astro_1_1CartesianVector.md) _._
```C++
template<typename Value_U, IsFrame auto in_frame, IsFrame auto ref_frame>
CartesianVector < decltype(Value_U{} *AngularAcceleration{}), in_frame > astrea::astro::operator* (
    const Value_U & scalar,
    const AngularAccelerations < in_frame, ref_frame > & accel
) 
```





**Template parameters:**


* `Value_U` The type of the scalar quantity. 
* `sequence` The specific sequence of rotations. 
* `type` Whether the sequence is intrinsic or extrinsic. 
* `in_frame` The input frame type. 
* `ref_frame` The output frame type. 



**Parameters:**


* `scalar` The quantity to multiply with. 
* `accel` The [**AngularAccelerations**](classastrea_1_1astro_1_1AngularAccelerations.md) to multiply. 



**Returns:**

[**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt;decltype(Value\_U{} \* AngularAcceleration{}), in\_frame&gt; The resulting [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md). 





        

<hr>



### function operator\* 

_Scalar multiplication operator for Time multiplied by_ [_**AngularAccelerations**_](classastrea_1_1astro_1_1AngularAccelerations.md) _, resulting in an_[_**AngularVelocities**_](classastrea_1_1astro_1_1AngularVelocities.md) _._
```C++
template<IsFrame auto in_frame, IsFrame auto ref_frame>
AngularVelocities < in_frame, ref_frame > astrea::astro::operator* (
    const Time & time,
    const AngularAccelerations < in_frame, ref_frame > & accel
) 
```





**Template parameters:**


* `sequence` The specific sequence of rotations. 
* `type` Whether the sequence is intrinsic or extrinsic. 
* `in_frame` The input frame type. 
* `ref_frame` The output frame type. 



**Parameters:**


* `time` The time value to multiply with. 
* `accel` The [**AngularAccelerations**](classastrea_1_1astro_1_1AngularAccelerations.md) to multiply. 



**Returns:**

[**AngularVelocities**](classastrea_1_1astro_1_1AngularVelocities.md) The resulting [**AngularVelocities**](classastrea_1_1astro_1_1AngularVelocities.md). 





        

<hr>



### function operator\* 

_Scalar multiplication operator for EulerAngless._ 
```C++
template<RotationSequence sequence, RotationType rotation_type, IsFrame auto _in_frame_, IsFrame auto _out_frame_>
EulerAngles < sequence, rotation_type, _in_frame_, _out_frame_ > astrea::astro::operator* (
    const Unitless & scalar,
    const EulerAngles < sequence, rotation_type, _in_frame_, _out_frame_ > & vec
) 
```





**Template parameters:**


* `T` The type of the vector components. 
* `U` The type of the scalar to multiply with. 



**Parameters:**


* `scalar` The scalar value to multiply with. 
* `vec` The [**EulerAngles**](classastrea_1_1astro_1_1EulerAngles.md) to multiply. 



**Returns:**

[**EulerAngles**](classastrea_1_1astro_1_1EulerAngles.md)&lt;sequence, rotation\_type, _in\_frame_, _out\_frame_&gt; A new [**EulerAngles**](classastrea_1_1astro_1_1EulerAngles.md) that is the product of the scalar and the vector. 





        

<hr>



### function operator\* 

```C++
StateTransitionMatrix astrea::astro::operator* (
    const Time & dt,
    const StateTransitionMatrixRate & stmRate
) 
```




<hr>



### function operator\* 

_Scalar multiplication between a scalar and an_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _._
```C++
template<typename T, std::size_t _n_row_, std::size_t _n_col_, typename... Elements_T>
inline auto astrea::astro::operator* (
    const T & scalar,
    const astrea::astro::ElementMatrix < _n_row_, _n_col_, Elements_T... > & arr
) 
```





**Template parameters:**


* `T` The type of the scalar. 
* `_n_row_` The number of rows in the [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md). 
* `_n_col_` The number of columns in the [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md). 
* `Elements_T` The types of the elements in the [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md). 



**Parameters:**


* `scalar` The scalar to multiply with. 
* `arr` The [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) to multiply. 



**Returns:**

A new [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) representing the result of the multiplication. 





        

<hr>



### function operator/ 

_Scalar division operator for_ [_**CartesianVector**_](structastrea_1_1astro_1_1CartesianVector.md) _._
```C++
template<typename Value_T, typename Value_U, IsFrame auto frame>
inline CartesianVector < decltype(Value_T{} *Value_U{}), frame > astrea::astro::operator/ (
    const Value_U & scalar,
    const CartesianVector < Value_T, frame > & vec
) 
```





**Template parameters:**


* `T` The type of the vector components. 
* `U` The type of the scalar to divide by. 



**Parameters:**


* `scalar` The scalar value to divide by. 
* `vec` The [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md) to divide. 



**Returns:**

[**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md)&lt;decltype(Value\_T{} \* Value\_U{}), frame&gt; A new [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md) that is the quotient of the scalar and the vector. 





        

<hr>



### function operator/ 

_Scalar division operator for EulerAngless._ 
```C++
template<RotationSequence sequence, RotationType rotation_type, IsFrame auto _in_frame_, IsFrame auto _out_frame_>
EulerAngles < sequence, rotation_type, _in_frame_, _out_frame_ > astrea::astro::operator/ (
    const Unitless & scalar,
    const EulerAngles < sequence, rotation_type, _in_frame_, _out_frame_ > & vec
) 
```





**Template parameters:**


* `T` The type of the vector components. 
* `U` The type of the scalar to divide by. 



**Parameters:**


* `scalar` The scalar value to divide by. 
* `vec` The [**EulerAngles**](classastrea_1_1astro_1_1EulerAngles.md) to divide. 



**Returns:**

[**EulerAngles**](classastrea_1_1astro_1_1EulerAngles.md)&lt;sequence, rotation\_type, _in\_frame_, _out\_frame_&gt; A new [**EulerAngles**](classastrea_1_1astro_1_1EulerAngles.md) that is the quotient of the scalar and the vector. 





        

<hr>



### function operator&lt;&lt; 

_Overload the output stream operator for_ [_**CartesianVector**_](structastrea_1_1astro_1_1CartesianVector.md) _._
```C++
template<class Value_T, IsFrame auto frame>
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const CartesianVector < Value_T, frame > & state
) 
```





**Template parameters:**


* `Value_T` The type of the vector components. 
* `frame` The type of the frame. 



**Parameters:**


* `os` The output stream. 
* `state` The [**CartesianVector**](structastrea_1_1astro_1_1CartesianVector.md) to output. 



**Returns:**

The output stream. 





        

<hr>



### function operator&lt;&lt; 

_Output stream operator for_ [_**AngularVelocities**_](classastrea_1_1astro_1_1AngularVelocities.md) _._
```C++
template<IsFrame auto in_frame, IsFrame auto ref_frame>
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const AngularVelocities < in_frame, ref_frame > & angleSequenceRate
) 
```





**Template parameters:**


* `sequence` The specific sequence of rotations (e.g., RotationSequence::ZXZ). 
* `type` Whether the sequence is intrinsic or extrinsic. 
* `in_frame` The input frame type (e.g., ECI, ECEF). 
* `ref_frame` The output frame type (e.g., ECI, ECEF). 



**Parameters:**


* `os` The output stream to write to. 
* `angleSequenceRate` The [**AngularVelocities**](classastrea_1_1astro_1_1AngularVelocities.md) to output. 



**Returns:**

std::ostream& The output stream after writing the [**AngularVelocities**](classastrea_1_1astro_1_1AngularVelocities.md). 





        

<hr>



### function operator&lt;&lt; 

_Output stream operator for_ [_**AngularAccelerations**_](classastrea_1_1astro_1_1AngularAccelerations.md) _._
```C++
template<IsFrame auto in_frame, IsFrame auto ref_frame>
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const AngularAccelerations < in_frame, ref_frame > & angleSequenceAccel
) 
```





**Template parameters:**


* `sequence` The specific sequence of rotations (e.g., RotationSequence::ZXZ). 
* `type` Whether the sequence is intrinsic or extrinsic. 
* `in_frame` The input frame type (e.g., ECI, ECEF). 
* `ref_frame` The output frame type (e.g., ECI, ECEF). 



**Parameters:**


* `os` The output stream to write to. 
* `angleSequenceAccel` The [**AngularAccelerations**](classastrea_1_1astro_1_1AngularAccelerations.md) to output. 



**Returns:**

std::ostream& The output stream after writing the [**AngularAccelerations**](classastrea_1_1astro_1_1AngularAccelerations.md). 





        

<hr>



### function operator&lt;&lt; 

```C++
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const Attitude & attitude
) 
```




<hr>



### function operator&lt;&lt; 

```C++
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const AttitudePartials & attitude
) 
```




<hr>



### function operator&lt;&lt; 

_Output stream operator for_ [_**EulerAngles**_](classastrea_1_1astro_1_1EulerAngles.md) _._
```C++
template<RotationSequence sequence, RotationType rotation_type, IsFrame auto _in_frame_, IsFrame auto _out_frame_>
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const EulerAngles < sequence, rotation_type, _in_frame_, _out_frame_ > & angleSequence
) 
```





**Template parameters:**


* `sequence` The specific sequence of rotations (e.g., RotationSequence::ZXZ). 
* `type` Whether the sequence is intrinsic or extrinsic. 
* `_in_frame_` The input frame type (e.g., ECI, ECEF). 
* `_out_frame_` The output frame type (e.g., ECI, ECEF). 



**Parameters:**


* `os` The output stream to write to. 
* `angleSequence` The [**EulerAngles**](classastrea_1_1astro_1_1EulerAngles.md) to output. 



**Returns:**

std::ostream& The output stream after writing the [**EulerAngles**](classastrea_1_1astro_1_1EulerAngles.md). 





        

<hr>



### function operator&lt;&lt; 

_Stream insertion operator for the_ [_**Quaternion**_](classastrea_1_1astro_1_1Quaternion.md) _class, allowing for easy printing of quaternion components._
```C++
template<IsFrame auto in_frame, IsFrame auto out_frame>
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const Quaternion < in_frame, out_frame > & quaternion
) 
```





**Template parameters:**


* `in_frame` The input frame type of the quaternion. 
* `out_frame` The output frame type of the quaternion. 



**Parameters:**


* `os` The output stream to insert the quaternion into. 
* `quaternion` The quaternion to be inserted into the stream. 



**Returns:**

A reference to the output stream after inserting the quaternion. 





        

<hr>



### function operator&lt;&lt; 

_Stream insertion operator for the_ [_**QuaternionPartial**_](classastrea_1_1astro_1_1QuaternionPartial.md) _class, allowing for easy printing of quaternion derivative components._
```C++
template<IsFrame auto in_frame, IsFrame auto out_frame>
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const QuaternionPartial < in_frame, out_frame > & quaternion
) 
```





**Template parameters:**


* `in_frame` The input frame type of the quaternion derivative. 
* `out_frame` The output frame type of the quaternion derivative. 



**Parameters:**


* `os` The output stream to insert the quaternion derivative into. 
* `quaternion` The quaternion derivative to be inserted into the stream. 



**Returns:**

A reference to the output stream after inserting the quaternion derivative. 





        

<hr>



### function operator&lt;&lt; 

```C++
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const Covariance & covariance
) 
```




<hr>



### function operator&lt;&lt; 

```C++
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const CovarianceRate & covariance
) 
```




<hr>



### function operator&lt;&lt; 

```C++
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const Jacobian & jacobian
) 
```




<hr>



### function operator&lt;&lt; 

```C++
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const StateTransitionMatrix & stm
) 
```




<hr>



### function operator&lt;&lt; 

```C++
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const StateTransitionMatrixRate & stmRate
) 
```




<hr>



### function operator&lt;&lt; 

```C++
template<typename State_T>
inline std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const CovarianceBase < State_T > & covariance
) 
```




<hr>



### function operator&lt;&lt; 

```C++
template<typename State_T>
inline std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const CovarianceRateBase < State_T > & covarianceRate
) 
```




<hr>



### function operator&lt;&lt; 

```C++
template<typename State_T>
inline std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const JacobianBase < State_T > & jacobian
) 
```




<hr>



### function operator&lt;&lt; 

```C++
template<typename State_T>
inline std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const StmBase < State_T > & stm
) 
```




<hr>



### function operator&lt;&lt; 

```C++
template<typename State_T>
inline std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const StmRateBase < State_T > & stmRate
) 
```




<hr>



### function operator&lt;&lt; 

```C++
template<IsFrame auto _frame_, MeanElementTheory _theory_>
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    MeanDelaunay < _frame_, _theory_ > const & elements
) 
```




<hr>



### function operator&lt;&lt; 

```C++
template<IsFrame auto _frame_, MeanElementTheory _theory_>
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    MeanDsstEquinoctial < _frame_, _theory_ > const & elements
) 
```




<hr>



### function operator&lt;&lt; 

```C++
template<IsFrame auto _frame_, MeanElementTheory _theory_>
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    MeanEquinoctial < _frame_, _theory_ > const & elements
) 
```




<hr>



### function operator&lt;&lt; 

```C++
template<IsFrame auto _frame_, MeanElementTheory _theory_>
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    MeanKeplerian < _frame_, _theory_ > const & elements
) 
```




<hr>



### function operator&lt;&lt; 

```C++
template<IsFrame auto _frame_, MeanElementTheory _theory_>
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    MeanMotionKeplerian < _frame_, _theory_ > const & elements
) 
```




<hr>



### function operator&lt;&lt; 

```C++
template<IsFrame auto _frame_, MeanElementTheory _theory_>
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    MeanNonsingular < _frame_, _theory_ > const & elements
) 
```




<hr>



### function operator&lt;&lt; 

```C++
template<IsFrame auto _frame_, MeanElementTheory _theory_>
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    MeanPoincare < _frame_, _theory_ > const & elements
) 
```




<hr>



### function operator&lt;&lt; 

_Print a mean element set._ 
```C++
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const MeanElementSet & set
) 
```





**Parameters:**


* `os` The stream 
* `set` The mean element set 



**Returns:**

std::ostream& The stream 





        

<hr>



### function operator&lt;&lt; 

_Overloaded output stream operator for an optional type._ 
```C++
template<typename T>
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const std::optional< T > & opt
) 
```



This function allows printing the contents of an optional type to an output stream.




**Parameters:**


* `os` The output stream to write to. 
* `opt` The optional object to print. 



**Returns:**

The output stream after writing the optional data. 





        

<hr>



### function operator&lt;&lt; 

_Overloaded output stream operator for_ [_**GeneralPerturbations**_](structastrea_1_1astro_1_1GeneralPerturbations.md) _._
```C++
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const GeneralPerturbations & gp
) 
```



This function allows printing the contents of a [**GeneralPerturbations**](structastrea_1_1astro_1_1GeneralPerturbations.md) object to an output stream.




**Parameters:**


* `os` The output stream to write to. 
* `gp` The [**GeneralPerturbations**](structastrea_1_1astro_1_1GeneralPerturbations.md) object to print. 



**Returns:**

The output stream after writing the GP data. 





        

<hr>



### function operator&lt;&lt; 

```C++
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    TwoLineElements const & elements
) 
```




<hr>



### function operator&lt;&lt; 

```C++
template<IsFrame auto _frame_>
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    Cartesian < _frame_ > const & elements
) 
```




<hr>



### function operator&lt;&lt; 

```C++
template<IsFrame auto _frame_>
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    Equinoctial < _frame_ > const & elements
) 
```




<hr>



### function operator&lt;&lt; 

```C++
template<IsFrame auto _frame_>
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    Keplerian < _frame_ > const & elements
) 
```




<hr>



### function operator&lt;&lt; 

```C++
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const OrbitalElements & elements
) 
```




<hr>



### function operator&lt;&lt; 

```C++
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const OrbitalElementPartials & elements
) 
```




<hr>



### function operator&lt;&lt; 

```C++
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const State & state
) 
```




<hr>



### function operator&lt;&lt; 

```C++
std::ostream & astrea::astro::operator<< (
    std::ostream & os,
    const Date & obj
) 
```




<hr>



### function planes\_are\_nearly\_equal 

```C++
inline bool astrea::astro::planes_are_nearly_equal (
    const State & elem1,
    const State & elem2,
    const Unitless & relTol
) 
```




<hr>



### function quantity\_list\_to\_fixed\_string 

_Helper function to convert a list of quantities to a comma-separated fixed string at compile time. This is used for generating frame names that include multiple offset values._ 
```C++
template<auto _first_, auto... _rest_>
inline auto astrea::astro::quantity_list_to_fixed_string () 
```





**Template parameters:**


* `_first_` The first quantity in the list to convert to a fixed string. 
* `_rest_` The remaining quantities in the list to convert to fixed strings. 



**Returns:**

A basic\_fixed\_string representing the list of quantities as a comma-separated string, suitable for use in frame names. The string will be null-terminated. 





        

<hr>



### function quantity\_to\_fixed\_string 

_Helper function to convert a quantity to a fixed string at compile time, including its numerical value and unit symbol. This is used for generating frame names that include the offset values._ 
```C++
template<auto _q_>
inline auto astrea::astro::quantity_to_fixed_string () 
```





**Template parameters:**


* `_q_` The quantity to convert to a fixed string. The quantity must have a unit with a defined symbol. 



**Returns:**

A basic\_fixed\_string representing the quantity as a string, including its numerical value and unit symbol, suitable for use in frame names. The string will be null-terminated. 





        

<hr>



### function read\_space\_weather\_file 

_Reads space weather data from a file and returns it as a_ [_**SpaceWeatherData**_](classastrea_1_1astro_1_1SpaceWeatherData.md) _object._
```C++
std::vector< SpaceWeatherParameters > astrea::astro::read_space_weather_file (
    const std::filesystem::path & filePath,
    std::optional< Date > startDate=std::nullopt,
    std::optional< Date > endDate=std::nullopt
) 
```





**Parameters:**


* `filePath` The path to the space weather data file. 
* `startDate` Optional start date for filtering the data. If provided, only data on or after this date will be included. 
* `endDate` Optional end date for filtering the data. If provided, only data on or before this date will be included. 



**Returns:**

A vector of [**SpaceWeatherParameters**](structastrea_1_1astro_1_1SpaceWeatherParameters.md) containing the parsed space weather data. 





        

<hr>



### function throw\_mismatched\_types 

_Throws an exception for mismatched types in orbital elements._ 
```C++
void astrea::astro::throw_mismatched_types () 
```



This function is used to throw an exception when the types of two orbital elements do not match. 

**Exception:**


* `std::runtime_error` with a message indicating the mismatch. 




        

<hr>



### function uniform\_dot\_products\_impl 

_Helper function to check if the dot products of two_ [_**ElementMatrix**_](structastrea_1_1astro_1_1ElementMatrix.md) _types are uniform._
```C++
template<class T, class U, std::size_t... idx>
bool astrea::astro::uniform_dot_products_impl (
    std::index_sequence< idx... >
) 
```





**Template parameters:**


* `T` The first [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) type. 
* `U` The second [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) type. 
* `idx` The indices of the elements in the [**ElementMatrix**](structastrea_1_1astro_1_1ElementMatrix.md) types. 



**Returns:**

true if the dot products are uniform, false otherwise. 





        

<hr>



### function variant\_contains 

_Checks whether type T is one of the alternatives in VariantType._ 
```C++
template<typename VariantType, typename T, std::size_t index>
bool astrea::astro::variant_contains () 
```




<hr>



### function wrap\_angle 

_Sanitize an angle to ensure it is within the range [0, 2π)._ 
```C++
inline Angle astrea::astro::wrap_angle (
    const Angle & angle
) noexcept
```





**Parameters:**


* `ang` The angle to sanitize. 



**Returns:**

The sanitized angle. 





        

<hr>



### function wrap\_angle\_to\_pi 

_Sanitize an angle to ensure it is within the range [0, π)._ 
```C++
inline Angle astrea::astro::wrap_angle_to_pi (
    const Angle & angle
) noexcept
```





**Parameters:**


* `ang` The angle to sanitize. 



**Returns:**

The sanitized angle. 





        

<hr>



### function wrap\_to\_pm\_pi 

```C++
inline Angle astrea::astro::wrap_to_pm_pi (
    const Angle & angle
) noexcept
```




<hr>
## Public Static Functions Documentation




### function J2000 

_A constant representing the J2000 epoch in Julian_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _format._
```C++
static JulianDate astrea::astro::J2000 (
    JulianDateClock::duration { 2451545.0 }
) 
```



This is a commonly used epoch in astronomy, representing January 1, 2000, at 12:00 TT. 


        

<hr>



### function MJD0 

_A constant representing the Modified Julian_ [_**Date**_](classastrea_1_1astro_1_1Date.md) _epoch in Julian_[_**Date**_](classastrea_1_1astro_1_1Date.md) _format._
```C++
static JulianDate astrea::astro::MJD0 (
    JulianDateClock::duration { 2400000.5 }
) 
```



This is used as a reference point for Modified Julian Dates. 


        

<hr>

------------------------------
The documentation for this class was generated from the following file `astrea/astro/astro/astro.fwd.hpp`


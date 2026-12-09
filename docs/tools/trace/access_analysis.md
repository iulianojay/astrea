# Access Analysis

Trace finds access windows with `AccessAnalyzer`. This page describes how windows are found, how precise they are, and how large a time step can be while still capturing the accesses you care about.

## How windows are found

Every visibility constraint reports a signed angular margin that is zero or positive when the target is visible:

- **Field of view**: the angle by which the target is inside the sensor's field of view. For a circular field of view, this is the half-angle minus the target's angle from the boresight. For a rectangular one, it is the smaller of the along-track and cross-track clearances.
- **Line of sight**: ground points and ground stations can see down to their horizon, so their margin is the satellite's elevation. Links between satellites are blocked if they pass through the atmosphere, modelled as a sphere at the Earth's crash radius (about 100 km altitude).

The margins of a sensor and its line of sight are combined by taking the smaller, so a target is visible only when every constraint holds.

The analyzer samples the geometry once per time step $h$, which in Trace is the configuration's `resolution_min`. It then locates each change in visibility between samples by root finding on the margin, to within an edge tolerance $\epsilon$ (1 ms by default). Between samples, it interpolates the sampled positions and sensor pointings with cubic polynomials rather than querying the ephemeris again. Accesses, or losses of access, that fall entirely between two samples are searched for when the margins at the surrounding samples show the target coming close to the boundary.

When using `AccessAnalyzer` directly, the edge tolerance is its optional last constructor argument:

```cpp
AccessAnalyzer analyzer(resolution, startDate, endDate, printProgress, 10.0 * ms);
```

## What can be missed

- **An access lasting at least one step is never missed**, since it always contains a sample.
- **A shorter access between two samples is found whenever the margin is convex around it** over the surrounding four samples, as for a single pass across a field of view. The straight lines through the neighbouring samples then bound the margin from below, so the search always runs; it stops once it has narrowed the access's peak to within about $0.76\,\epsilon$. Under convexity, the longest access that can be missed is therefore about $1.5\,\epsilon$.
- **Where the margin is not convex over those samples**, because it changes curvature within three steps (for example, a target grazing the corner of a rectangular field of view), an access shorter than the step can be missed. The worst case is an access just under one step long.

The same applies to brief losses of access. The bounds hold up to $\epsilon$ from the start and end of the analysis window.

## Choosing the resolution

Whether the margin stays convex over three steps depends on how quickly the geometry changes compared with the step. A useful measure of that is the footprint crossing time

$$
T_c = \frac{R_E\,\rho}{v_g}, \qquad \rho = \arcsin\!\left(\frac{r}{R_E}\sin\theta\right) - \theta,
$$

the time the ground track takes to cross the sensor footprint's radius, where $\theta$ is the sensor half-angle, $r$ the orbit radius, $R_E$ the Earth's radius and $v_g$ the ground-track speed. For sensors that are not nadir-pointing circles, use the narrowest footprint dimension you care about.

| Step | What to expect |
| --- | --- |
| Up to $2\,T_c$ | Essentially every access is found. The only misses seen were sub-second grazes of the footprint edge. |
| $2$ to $4\,T_c$ | Short accesses start to be lost (70&ndash;98% of all windows found in the runs below). |
| Beyond $4\,T_c$ | Most accesses shorter than the step are lost. Only accesses longer than the step are guaranteed. |

### Measurements

These were measured for 12 satellites at 7000 km and 53&deg; inclination over a 3&deg; grid between &plusmn;60&deg; latitude for 6 hours, with nadir cones of three sizes. The reference windows come from a 1 s run, with every edge checked by bisecting an independent brute-force visibility test (`Sensor::contains` plus the horizon, evaluated directly from the ephemeris) to 10 &micro;s. The table gives the share of reference windows found, with the step as a multiple of $T_c$ in brackets:

| Cone half-angle ($T_c$) | 10 s | 30 s | 60 s | 120 s | 300 s |
| --- | --- | --- | --- | --- | --- |
| 10&deg; (16 s) | 99.98% (0.6) | 99.98% (1.9) | 97.8% (3.8) | 22.2% (7.5) | 10.1% (19) |
| 30&deg; (53 s) | 100% (0.2) | 100% (0.6) | 100% (1.1) | 95.7% (2.3) | 31.7% (5.6) |
| 50&deg; (117 s) | 100% (0.1) | 100% (0.3) | 100% (0.5) | 99.997% (1.0) | 70.5% (2.6) |

Edges are located to the edge tolerance on an interpolation of the sampled geometry, so their accuracy is limited by how well that interpolation matches the ephemeris. For steps up to $2\,T_c$, the median edge differed from the brute-force edge by 0.5&ndash;3.7 ms and the 99th percentile by 4&ndash;34 ms, which is at the level of the ephemeris' own interpolation between propagated states. The largest differences, up to several hundred milliseconds, were on grazing passes where the target barely enters the field of view and the edge time is very sensitive to the geometry. Beyond $2\,T_c$ the edge error grows quickly, to a 74&ndash;290 ms median at a 300 s step for the 30&deg; and 50&deg; cones.

Coarser steps are faster, but the edge refinement means runtime does not fall in proportion: for the 50&deg; cone, a 1 s step took 0.76 s and a 60 s step 0.085 s.

!!! note
    In Trace, `resolution_min` is also the propagation step, and the [results database](outputs.md#results-database) stores times to 0.1 s.

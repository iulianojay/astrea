# Trace

Trace is a coverage and revisit analysis tool built on Astrea. Given a Walker constellation, a set of sensors and a grid of ground points, it propagates the satellites, finds every window in which a sensor can see a ground point, and reports coverage statistics such as revisit gaps, mean time to access, average daily visibility and folds of coverage.

Trace lives alongside the core libraries rather than inside them. It is both a practical analysis tool and a worked example of building larger applications on Astrea's strongly typed units and frames.

<center>
  <img src="../../assets/images/avg-daily-visibility.png" alt="Average Daily Visibility" width="45%"/>
  <img src="../../assets/images/mean-time-to-access.png" alt="Mean Time to Access" width="45%"/>
  <img src="../../assets/images/avg-folds-of-coverage.png" alt="Average Folds of Coverage" width="45%"/>
</center>

## How a run works

A run is described by a single JSON configuration file. For each run, Trace:

1. Builds a Walker constellation from the constellation settings and attaches every configured sensor to every satellite.
2. Builds the ground grid, either over a latitude/longitude box or over named countries and oceans.
3. Propagates every satellite over the analysis window with a 20&times;20 Earth gravity field, using a fixed step equal to the analysis resolution.
4. Finds access windows between the satellites' sensors and every grid point, and between the satellites themselves.
5. Computes coverage statistics from the access windows.
6. Optionally saves everything to an SQLite database and plots maps of the results.

A configuration can also describe a Monte Carlo sweep, in which Trace runs every combination of a set of parameter values and plots summary metrics across the runs.

## Pages

- **[Running Trace](running.md)**: building the tool, running a configuration, and running parameter sweeps.
- **[Configuration](configuration.md)**: every input in the configuration file.
- **[Outputs](outputs.md)**: the results database and the plots.
- **[Access Analysis](access_analysis.md)**: how access windows are found, how precise they are, and how to choose the resolution.

## Using Trace as a library

The building blocks behind the tool are available directly from C++. For example, to find accesses between a constellation and a ground station:

```cpp
  // Setup
  const Time accessResolution = minutes(5.0);
  const Date startDate        = Date::now();
  const Date endDate          = startDate + days(1.0);

  // Build a Walker constellation and propagate it over the analysis window
  const Distance semimajor = 7000.0 * km;
  const Angle inclination  = 98.0 * deg;
  const std::size_t T      = 30;
  const std::size_t P      = 6;
  const Unitless F         = 1.0 * one;
  Constellation<Viewer> constellation(startDate, semimajor, inclination, T, P, F);
  Integrator integrator;
  constellation.propagate(endDate, integrator);

  // Give every satellite a nadir-pointing sensor
  CircularFieldOfView fov(45.0 * deg);
  for (auto& shell : constellation.get_shells()) {
      for (auto& plane : shell.get_planes()) {
          for (auto& sat : plane.get_all_spacecraft()) {
              sat.attach_payload(SensorParameters(&fov));
          }
      }
  }

  // Ground station definition
  GroundStation<planets::Earth> station(39.7392 * deg, -104.9903 * deg, 1655.0 * m, "Denver");
  GroundArchitecture<planets::Earth> grounds(std::vector{ station });

  // Access analysis
  AccessAnalyzer analyzer(accessResolution, startDate, endDate);
  const AccessArray accesses = analyzer.find_accesses(constellation, grounds);

  // Revisit statistics
  const AccessStats stats(accesses);
```

`AccessAnalyzer` also accepts a `Grid` of ground points in place of ground stations, and `find_internal_accesses` finds accesses between the satellites of a constellation. See [Access Analysis](access_analysis.md) for its precision and the optional edge tolerance argument.

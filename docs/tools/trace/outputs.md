# Outputs

With `save_results` enabled, Trace writes to the output directory:

```text
<outdir>/
├── <db_name>        SQLite database of access windows and statistics
├── <config>.json    Copy of the configuration file
└── plots/           Maps, when run_plotter is enabled
```

Every run of a [Monte Carlo sweep](running.md#monte-carlo-sweeps) writes to the same database, and the plots summarise the sweep instead:

```text
<outdir>/
├── <db_name>                    SQLite database holding every run
├── <config>.json                Copy of the configuration file, including the monte_carlo block
└── plots/
    ├── monte_carlo_summary.csv  One row of summary metrics per run
    ├── <metric>_<stat>.png      Each metric plotted against the swept parameters, e.g. gap_p95_max.png
    └── <parameters>/            Maps of one run drawn by hand, e.g. constellation-altitude_km=550/
```

## Results database

Every results table has a `run` column identifying the run that wrote it: 0 for an analysis without a sweep, and the run number within a sweep, in the order described in [Monte Carlo sweeps](running.md#monte-carlo-sweeps). Ground points are named by their coordinates, and satellites by their names or, when unnamed, `SAT-<id>`. Times are in seconds from the epoch, stored at full precision.

| Table | Contents |
| --- | --- |
| `runs` | One row per run: its number, the swept parameter values as a JSON object (empty without a sweep), and the complete configuration the run used, as JSON. |
| `rise_sets` | Access windows of each sender/receiver pair, as a `;`-separated list of alternating rise and set times. |
| `rise_set_metrics` | For each pair, the minimum, mean and maximum of the gaps between accesses (`GAP`) and of the access durations (`ACCESS_TIME`), with percentiles. |
| `receiver_rise_set_metrics` | The same gap and duration statistics for each ground point over all of its accesses (`BASIC`), and statistics of those across the ground points. |
| `access_metrics` | Mean time to access (`MTTA`) and average daily visibility (`AVG_DAILY_VIS`) of each ground point. |
| `folds` | Folds of coverage of each ground point: the number of satellites seeing it at once. The minimum and maximum held for any length of time, the time-averaged mean, and percentiles weighted by time, all computed exactly from the access windows. |
| `ground_locations` | Latitude, longitude (degrees) and altitude (km) of each ground point. |
| `ground_track` | Latitude and longitude of each satellite at every time step. |

## Plots

With `run_plotter` enabled, an analysis without a sweep draws maps of the grid in `<outdir>/plots`:

- **Folds of coverage**: one map for each statistic, from the minimum to the 99th percentile, such as `avg_folds_of_coverage.png`.
- **Average daily visibility**: `average_daily_visibility.png`.
- **Mean time to access**: `mean_time_to_access.png`.
- **Revisit gap percentiles**: the 50th, 90th, 95th and 99th percentiles of the revisit gap, such as `95th_percentile_revisit_gap.png`.
- **Ground track**: `ground_track.png`.

The revisit gap maps show nearest-rank percentiles of the complete gaps between consecutive constellation accesses at each grid point, in hours; partial gaps at the beginning and end of the simulation are excluded. Points without a measured gap are shown as missing, not zero. The maps are smoothed for display, so interpolated colours are not exact grid-point values.

The mean time to access map uses the same display smoothing and preserves missing-data regions. Smoothing does not change the stored results.

For a sweep, every run is reduced to scalar metrics over its grid: the fraction of points with any access, the fraction visited at least twice, and, for folds of coverage, mean time to access, the 95th percentile revisit gap and average daily visibility, the minimum, mean, median, 95th percentile and maximum across the grid points. Each metric is plotted against the swept parameters: as a line for one parameter, a heatmap for two, and a grid of heatmaps for three or more. The statistics can be changed by running the [sweep plotter](running.md#plotting) by hand with `--stats`, and `--markers` marks each run on the line plots. Maps of any one run of a sweep can be drawn by running the map plotter by hand with `--run`. They go in a subfolder of `plots` named after the run's swept parameters, as `chain=value` pairs separated by commas.

See [Running Trace](running.md#plotting) for the plotters' requirements.

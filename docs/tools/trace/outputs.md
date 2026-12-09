# Outputs

With `save_results` enabled, each run writes to its output directory:

```text
<outdir>/
├── <db_name>        SQLite database of access windows and statistics
└── plots/           Maps, when run_plotter is enabled
```

A [Monte Carlo sweep](running.md#monte-carlo-sweeps) writes one such directory per run, plus a manifest and summary plots:

```text
<outdir>/
├── monte_carlo_manifest.json    Swept parameter values of each run
├── run_0000/ ...                One output directory per run
└── plots/
    ├── monte_carlo_summary.csv  One row of summary metrics per run
    └── monte_carlo_*.png        Each metric plotted against the swept parameters
```

## Results database

Ground points are named by their coordinates and satellites by their names. Times are in seconds from the epoch, stored at full precision.

| Table | Contents |
| --- | --- |
| `rise_sets` | Access windows of each sender/receiver pair, as a `;`-separated list of alternating rise and set times. |
| `rise_set_metrics` | For each pair, the minimum, mean and maximum of the gaps between accesses (`GAP`) and of the access durations (`ACCESS_TIME`), with percentiles. |
| `receiver_rise_set_metrics` | The same gap and duration statistics for each ground point over all of its accesses (`BASIC`), and statistics of those across the ground points. |
| `access_metrics` | Mean time to access (`MTTA`) and average daily visibility (`AVG_DAILY_VIS`) of each ground point. |
| `folds` | Folds of coverage of each ground point: the number of satellites seeing it at once. The minimum and maximum held for any length of time, the time-averaged mean, and percentiles weighted by time, all computed exactly from the access windows. |
| `ground_locations` | Latitude, longitude (degrees) and altitude (km) of each ground point. |
| `ground_track` | Latitude and longitude of each satellite at every time step. |

## Plots

With `run_plotter` enabled, Trace draws maps of the grid in `<outdir>/plots`:

- **Folds of coverage**: one map for each statistic, from the minimum to the 99th percentile, such as `avg_folds_of_coverage.png`.
- **Average daily visibility**: `average_daily_visibility.png`.
- **Mean time to access**: `mean_time_to_access.png`.
- **Revisit gap percentiles**: the 50th, 90th, 95th and 99th percentiles of the revisit gap, such as `95th_percentile_revisit_gap.png`.
- **Ground track**: `ground_track.png`.

The revisit gap maps show nearest-rank percentiles of the complete gaps between consecutive constellation accesses at each grid point, in hours; partial gaps at the beginning and end of the simulation are excluded. Points without a measured gap are shown as missing, not zero. The maps are smoothed for display, so interpolated colours are not exact grid-point values.

The mean time to access map uses the same display smoothing and preserves missing-data regions. Smoothing does not change the stored results.

For a sweep, every run is reduced to scalar metrics over its grid: the fraction of points with any access, the fraction visited at least twice, and, for folds of coverage, mean time to access, the 95th percentile revisit gap and average daily visibility, the minimum, mean, median, 95th percentile and maximum across the grid points. Each metric is plotted against the swept parameters: as a line for one parameter, a heatmap for two, and a grid of heatmaps for three or more. The statistics can be changed by running the [sweep plotter](running.md#plotting) by hand with `--stats`.

See [Running Trace](running.md#plotting) for the plotters' requirements.

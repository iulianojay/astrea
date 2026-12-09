# Running Trace

## Installing

Trace is built and installed with the rest of Astrea; see [Installation and Usage](../../getting_started/installation_and_usage.md). `make install` installs the executable to `install/<compiler>/<configuration>/<build type>/bin/trace/trace`, then links it into `~/.local/bin` so it can be run by name from anywhere:

```bash
make install
trace --help
```

`~/.local/bin` is on the `PATH` by default on most Linux distributions. If it is not on yours, `make install` prints the line to add to your shell profile. The link points at the most recently installed build, so installing another configuration (for example `make debug install`) switches `trace` to it. To link somewhere else, pass `link_dir`, e.g. `make install link_dir=/usr/local/bin`, or pass `link_dir=` to skip linking. An existing file with the same name that is not a link is never replaced.

The executable can also be run directly from the build tree, as `build/<compiler>/<configuration>/<build type>/astrea/trace/trace`.

## Running a configuration

Trace takes a single argument, the path to a [configuration file](configuration.md):

```bash
trace astrea/trace/examples/brazil_revisit.json
```

`trace --help` summarises the configuration and shows where the examples are.

Relative paths in the configuration, such as the output directory, are resolved against the working directory. With `save_results` enabled, the configuration file is copied into the output directory alongside the results, and a previous results database with the same name is replaced. The example configurations in `astrea/trace/examples` use paths relative to the repository root, so run them from there.

The whole configuration is checked before anything runs, so a typo or an invalid value fails immediately rather than partway through. With `print_progress` enabled, Trace reports the time taken by each stage (propagation, access analysis, saving and plotting).

The exit code is 0 when every run succeeds and 1 otherwise.

## Monte Carlo sweeps

Adding a `monte_carlo` block to a configuration turns it into a parameter sweep. The block maps a parameter, written as a chain of keys, to the values to try:

```json
"monte_carlo": {
    "constellation-altitude_km": [550, 555, 560],
    "sensors-fov-half_cross_track_deg": [10, 11, 12]
}
```

Trace runs every combination of the values, here 9 runs. The rules are:

- **Chains** are the keys of the configuration joined by `-`, following the nesting of the file. Through an array, a numeric key selects one element (`sensors-0-name`); any other key applies to every element that contains the rest of the chain, so `sensors-fov-half_cross_track_deg` changes every rectangular sensor and leaves circular ones alone.
- **Ranges** can replace a list of evenly spaced values: `{ "start": 500, "end": 600, "spacing": 10 }` gives 500, 510, ..., 600. The end is included when it falls on a step, and the values are integers when the start, end and spacing all are.
- **Every chain must match** something in the configuration, so a mistyped key is an error rather than a sweep that silently does nothing.
- **Order**: runs are ordered by chain, alphabetically, with the last chain varying fastest.

Runs execute one after another, since each already uses every core. A failed run is reported and the sweep carries on with the rest.

Every run writes to the same results database, recorded as one row of its `runs` table with the run's swept parameter values and complete configuration, and identified in every results table by its `run` column (see [Outputs](outputs.md#results-database)). Output directories written by earlier versions of Trace, with a `run_NNNN` directory per run and a `monte_carlo_manifest.json`, are cleaned up when a sweep is rerun into them.

`astrea/trace/examples/brazil_revisit_monte_carlo.json` is an example that sweeps the epoch across a year.

## Plotting

When both `save_results` and `run_plotter` are enabled, Trace plots maps of the results of a single run, or summary metrics across the runs of a sweep (see [Outputs](outputs.md)). Maps of one run of a sweep can be drawn by hand with the map plotter's `--run` option. The plotters are Python scripts in `astrea/trace/pytrace`, run with [`uv`](https://docs.astral.sh/uv/) using Python 3.13 and the plotting dependencies in an isolated environment. Install `uv` and make sure it is on your `PATH`; the first run may need to download Python and the packages. Trace creates the results and plots directories if they do not exist.

The plotters can also be run by hand on existing results:

```bash
# Maps of one run, written to a plots directory beside the database by default, in a subfolder named after the
# run's swept parameters for a run of a sweep
uv run --no-project --python 3.13 --with basemap --with basemap-data-hires --with pandas --with scipy --with matplotlib \
    python astrea/trace/pytrace/tracer.py <database or its directory> [--run <run>] [--outdir <dir>]

# Summary of a sweep, written to a plots directory beside the database by default
uv run --no-project --python 3.13 --with pandas --with matplotlib \
    python astrea/trace/pytrace/monte_carlo.py <database or its directory> [--outdir <dir>] [--stats min,mean,median,p95,max] [--markers]
```

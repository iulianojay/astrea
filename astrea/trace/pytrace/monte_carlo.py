"""Summarise and plot a Monte Carlo sweep written by the trace driver.

Each run is reduced to scalar metrics over its ground grid. A metric defined per ground point (folds, time to access,
revisit gap, visibility) is aggregated across the points with several statistics (min, mean, median, p95, max by
default), and every metric/statistic pair is plotted against the swept parameters: a line for one parameter, a heatmap
for two, and a grid of heatmaps for three or more.

Usage: python monte_carlo.py <sweep_dir> [--outdir <dir>] [--stats min,mean,median,p95,max]
where <sweep_dir> contains monte_carlo_manifest.json and the run_NNNN directories.
"""

import argparse
import glob
import itertools
import json
import math
import os
import sqlite3
from collections.abc import Callable, Sequence
from contextlib import closing

import matplotlib

matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np
import pandas as pd

MANIFEST_NAME = "monte_carlo_manifest.json"
GAP_PERCENTILES = (1, 5, 10, 25, 50, 75, 90, 95, 99)
DEFAULT_STATS = ("min", "mean", "median", "p95", "max")

TIME_LABEL = "Time"  # completed with the display unit chosen per figure

COVERAGE = "coverage_fraction"
COVERAGE_TITLE = ("Coverage Fraction", "Fraction of ground points with access")
REVISIT = "revisit_fraction"
REVISIT_TITLE = ("Revisit Fraction", "Fraction of ground points visited at least twice")

# Metrics with one value per ground point: column prefix -> (plot title, axis label)
POINT_METRICS = {
    "folds": ("Folds of Coverage", "Folds"),
    "mtta_hours": ("Mean Time To Access", TIME_LABEL),
    "gap_p95_hours": ("95th Percentile Revisit Gap", TIME_LABEL),
    "daily_vis_hours": ("Average Daily Visibility", TIME_LABEL),
}

# Display units for time metrics (stored in hours), smallest to largest: (name, hours per unit)
TIME_UNITS = (
    ("seconds", 1.0 / 3600.0),
    ("minutes", 1.0 / 60.0),
    ("hours", 1.0),
    ("days", 24.0),
    ("weeks", 168.0),
)


def choose_time_unit(values_hours) -> tuple[str, float]:
    """Pick the largest unit (seconds to weeks) in which a typical value is at least 1.

    The median of the finite, nonzero magnitudes is used so one outlier cannot push the whole figure into weeks.
    Returns (unit name, hours per unit); hours when there is nothing to judge by.
    """
    values = np.abs(np.asarray(values_hours, dtype=float))
    values = values[np.isfinite(values) & (values > 0)]
    if values.size == 0:
        return "hours", 1.0
    typical = float(np.median(values))
    chosen = TIME_UNITS[0]
    for unit in TIME_UNITS:
        if typical >= unit[1]:
            chosen = unit
    return chosen


def parse_stat(name: str) -> tuple[str, str, Callable[[np.ndarray], float]]:
    """Turn a statistic name into (column suffix, plot label, function over the per-point values).

    Accepts min, max, mean, std, median and pN for any percentile N in (0, 100]. Percentiles use the nearest-rank
    definition, as the revisit-gap percentiles do.
    """
    key = name.strip().lower()
    if key == "median":
        key = "p50"
    simple = {
        "min": ("Min", np.min),
        "max": ("Max", np.max),
        "mean": ("Mean", np.mean),
        "std": ("Std Dev", np.std),
    }
    if key in simple:
        label, function = simple[key]
        return key, label, lambda values: float(function(values))
    if key.startswith("p"):
        try:
            percentile = float(key[1:])
        except ValueError:
            percentile = math.nan
        if 0.0 < percentile <= 100.0:
            label = "Median" if percentile == 50.0 else f"{percentile:g}th Percentile"
            return (
                key,
                label,
                lambda values: float(
                    np.percentile(values, percentile, method="inverted_cdf")
                ),
            )
    raise ValueError(
        f"Unknown statistic '{name}': use min, max, mean, std, median or pN (e.g. p95)"
    )


def metric_columns(stats: Sequence[str]) -> list[str]:
    """Summary columns in plotting order: coverage, revisit, then each per-point metric under each statistic."""
    return [COVERAGE, REVISIT] + [
        f"{metric}_{parse_stat(stat)[0]}" for metric in POINT_METRICS for stat in stats
    ]


def plot_specs(stats: Sequence[str]) -> list[tuple[str, str, str]]:
    """(column, title, axis label) for every figure."""
    specs = [(COVERAGE, *COVERAGE_TITLE), (REVISIT, *REVISIT_TITLE)]
    for metric, (title, ylabel) in POINT_METRICS.items():
        for stat in stats:
            suffix, label, _ = parse_stat(stat)
            specs.append(
                (
                    f"{metric}_{suffix}",
                    f"{title}\n({label} across ground points)",
                    ylabel,
                )
            )
    return specs


def _read(conn: sqlite3.Connection, query: str) -> pd.DataFrame:
    try:
        return pd.read_sql_query(query, conn)
    except (pd.errors.DatabaseError, sqlite3.DatabaseError):
        return pd.DataFrame()


def _gap_p95_hours(raw) -> float:
    """Read the nearest-rank 95th percentile gap (seconds in the database) as hours."""
    if raw is None or pd.isna(raw) or not str(raw).strip():
        return np.nan
    values = [float(value) for value in str(raw).split(",")]
    if len(values) != len(GAP_PERCENTILES):
        raise ValueError(
            f"Expected {len(GAP_PERCENTILES)} gap percentiles, got {len(values)}"
        )
    value = values[GAP_PERCENTILES.index(95)]
    return value / 3600.0 if np.isfinite(value) else np.nan


def _aggregate(values: np.ndarray, function: Callable[[np.ndarray], float]) -> float:
    finite = values[np.isfinite(values)]
    return function(finite) if finite.size else np.nan


def summarize_run(db_path: str, stats: Sequence[str] = DEFAULT_STATS) -> dict:
    """Reduce one run's database to the scalar columns of metric_columns(stats).

    Points with no access are absent from the metric tables, so they count as zero for folds and visibility, and are
    left out of the time-to-access and gap statistics, which are undefined for them.
    """
    parsed = [parse_stat(stat) for stat in stats]
    with closing(sqlite3.connect(db_path)) as conn:
        ground = _read(conn, "SELECT name FROM ground_locations")
        names = sorted(set(ground["name"])) if "name" in ground else []
        folds = _read(conn, "SELECT object, max_folds, avg_folds FROM folds")
        access = _read(
            conn, "SELECT object, metric_type, time_value FROM access_metrics"
        )
        gaps = _read(
            conn,
            "SELECT object, percentiles FROM receiver_rise_set_metrics WHERE metric_type = 'GAP' AND stat_type = 'BASIC'",
        )

    summary = {column: np.nan for column in metric_columns(stats)}
    if not names:
        return summary
    known = set(names)

    if not folds.empty:
        # Objects may carry a " [sensor]" suffix; the ground point is the part before it.
        folds["point"] = folds["object"].str.split(" [", regex=False).str[0]
        folds = folds[folds["point"].isin(known)].drop_duplicates(subset=["point"])
    avg_folds = dict(zip(folds["point"], folds["avg_folds"])) if not folds.empty else {}
    summary[COVERAGE] = (
        float((folds["max_folds"] > 0).sum() / len(names)) if not folds.empty else 0.0
    )

    if not access.empty:
        access = access[access["object"].isin(known)].drop_duplicates(
            subset=["object", "metric_type"]
        )
    vis = (
        access[access["metric_type"] == "AVG_DAILY_VIS"] if not access.empty else access
    )
    mtta = access[access["metric_type"] == "MTTA"] if not access.empty else access
    vis_hours = (
        dict(zip(vis["object"], vis["time_value"] / 3600.0)) if not vis.empty else {}
    )

    if not gaps.empty:
        gaps = gaps[gaps["object"].isin(known)].drop_duplicates(subset=["object"])
    gap_hours = (
        gaps["percentiles"].map(_gap_p95_hours).to_numpy(dtype=float)
        if not gaps.empty
        else np.array([])
    )
    # A point needs at least two separate accesses to have a gap, so this is also the share of points that the gap
    # statistics describe
    summary[REVISIT] = float(np.isfinite(gap_hours).sum() / len(names))

    per_point = {
        "folds": np.array([avg_folds.get(name, 0.0) for name in names], dtype=float),
        "daily_vis_hours": np.array(
            [vis_hours.get(name, 0.0) for name in names], dtype=float
        ),
        "mtta_hours": (mtta["time_value"] / 3600.0).to_numpy(dtype=float)
        if not mtta.empty
        else np.array([]),
        "gap_p95_hours": gap_hours,
    }
    for metric, values in per_point.items():
        for suffix, _, function in parsed:
            summary[f"{metric}_{suffix}"] = _aggregate(values, function)
    return summary


def load_manifest(sweep_dir: str) -> dict:
    path = os.path.join(sweep_dir, MANIFEST_NAME)
    if not os.path.isfile(path):
        raise FileNotFoundError(f"No {MANIFEST_NAME} found in {sweep_dir}")
    with open(path) as handle:
        return json.load(handle)


def build_summary(
    sweep_dir: str, stats: Sequence[str] = DEFAULT_STATS
) -> tuple[pd.DataFrame, list[str]]:
    """One row per run: the swept parameter values followed by the metrics. Also returns the parameter names."""
    manifest = load_manifest(sweep_dir)
    params: list[str] = []
    rows = []
    for run in manifest["runs"]:
        for chain in run["parameters"]:
            if chain not in params:
                params.append(chain)

        # The manifest holds the path the run was written to, which may be relative to a different working
        # directory, so locate each run by name inside the sweep directory instead.
        run_dir = os.path.join(
            sweep_dir, os.path.basename(os.path.normpath(run["outdir"]))
        )
        row = {
            "run": run["run"],
            **run["parameters"],
            **{column: np.nan for column in metric_columns(stats)},
        }
        databases = sorted(glob.glob(os.path.join(run_dir, "*.db")))
        if databases:
            row.update(summarize_run(databases[0], stats))
        else:
            print(f"Warning: no database found for run {run['run']} in {run_dir}")
        rows.append(row)
    return pd.DataFrame(rows), params


def _key(value) -> str:
    return json.dumps(value, sort_keys=True)


def _is_numeric(values) -> bool:
    return all(isinstance(v, (int, float)) and not isinstance(v, bool) for v in values)


def _axis_values(summary: pd.DataFrame, param: str) -> list:
    """Distinct values of a parameter: ascending when numeric, otherwise in the order they were run."""
    distinct: dict[str, object] = {}
    for value in summary[param]:
        distinct.setdefault(_key(value), value)
    values = list(distinct.values())
    return sorted(values) if _is_numeric(values) else values


def _label(value) -> str:
    if isinstance(value, float):
        return f"{value:g}"
    return value if isinstance(value, str) else _key(value)


def swept_parameters(summary: pd.DataFrame, params: list[str]) -> list[str]:
    """Parameters that actually vary; single-valued ones are constants and make no axis."""
    return [param for param in params if len({_key(v) for v in summary[param]}) > 1]


def _lookup(summary: pd.DataFrame, params: list[str], metric: str) -> dict:
    # Iterate columns rather than rows: iterrows upcasts ints to floats, which would change the keys.
    keys = zip(*[[_key(v) for v in summary[p]] for p in params])
    return dict(zip(keys, summary[metric]))


def _plot_line(summary, param, metric, title, ylabel, outdir) -> str:
    values = _axis_values(summary, param)
    y = [_lookup(summary, [param], metric).get((_key(v),), np.nan) for v in values]
    numeric = _is_numeric(values)
    x = values if numeric else list(range(len(values)))

    fig, ax = plt.subplots(figsize=(8, 5))
    ax.plot(x, y, marker="o", markersize=3, linewidth=0.8)
    if not numeric:
        ax.set_xticks(x)
        ax.set_xticklabels([_label(v) for v in values], rotation=30, ha="right")
    ax.set_xlabel(param)
    ax.set_ylabel(ylabel)
    ax.ticklabel_format(axis="y", style="plain", useOffset=False)
    ax.set_title(title, fontsize=11, fontweight="bold")
    ax.grid(True, alpha=0.3)
    return _save(fig, outdir, metric)


def _plot_heatmaps(summary, swept, metric, title, ylabel, outdir) -> str:
    """Heatmap of the two most finely sampled parameters, repeated as panels over the remaining ones."""
    axes_values = {p: _axis_values(summary, p) for p in swept}
    # Spend the two axes on the parameters with the most values; stable for ties.
    by_size = sorted(swept, key=lambda p: -len(axes_values[p]))
    x_param, y_param = by_size[0], by_size[1]
    panel_params = [p for p in swept if p not in (x_param, y_param)]
    lookup = _lookup(summary, swept, metric)

    panels = list(itertools.product(*[axes_values[p] for p in panel_params])) or [()]
    grids = []
    for panel in panels:
        fixed = dict(zip(panel_params, panel))
        grid = np.full((len(axes_values[y_param]), len(axes_values[x_param])), np.nan)
        for iy, y_value in enumerate(axes_values[y_param]):
            for ix, x_value in enumerate(axes_values[x_param]):
                point = {**fixed, x_param: x_value, y_param: y_value}
                grid[iy, ix] = lookup.get(tuple(_key(point[p]) for p in swept), np.nan)
        grids.append(grid)

    finite = (
        np.concatenate([g[np.isfinite(g)] for g in grids]) if grids else np.array([])
    )
    vmin, vmax = (finite.min(), finite.max()) if finite.size else (0.0, 1.0)
    if vmin == vmax:
        vmax = vmin + 1.0
    cmap = plt.get_cmap("viridis").copy()
    cmap.set_bad("lightgray")

    n_cols = min(4, len(panels))
    n_rows = math.ceil(len(panels) / n_cols)
    nx, ny = len(axes_values[x_param]), len(axes_values[y_param])
    fig, axes = plt.subplots(
        n_rows,
        n_cols,
        figsize=(
            max(5.0, 0.55 * nx + 3.0) * n_cols,
            max(4.0, 0.45 * ny + 2.5) * n_rows,
        ),
        squeeze=False,
    )
    annotate = nx * ny <= 100
    image = None
    for ax, panel, grid in zip(axes.flat, panels, grids):
        image = ax.imshow(
            np.ma.masked_invalid(grid),
            origin="lower",
            aspect="auto",
            cmap=cmap,
            vmin=vmin,
            vmax=vmax,
        )
        ax.set_xticks(range(nx))
        ax.set_xticklabels(
            [_label(v) for v in axes_values[x_param]],
            rotation=45,
            ha="right",
            fontsize=8,
        )
        ax.set_yticks(range(ny))
        ax.set_yticklabels([_label(v) for v in axes_values[y_param]], fontsize=8)
        ax.set_xlabel(x_param)
        ax.set_ylabel(y_param)
        if panel_params:
            ax.set_title(
                ", ".join(f"{p}={_label(v)}" for p, v in zip(panel_params, panel)),
                fontsize=9,
            )
        if annotate:
            for iy, ix in itertools.product(range(ny), range(nx)):
                if np.isfinite(grid[iy, ix]):
                    colour = (
                        "white"
                        if (grid[iy, ix] - vmin) / (vmax - vmin) < 0.5
                        else "black"
                    )
                    ax.text(
                        ix,
                        iy,
                        f"{grid[iy, ix]:.3g}",
                        ha="center",
                        va="center",
                        fontsize=7,
                        color=colour,
                    )
    for ax in list(axes.flat)[len(panels) :]:
        ax.set_visible(False)

    fig.suptitle(title, fontsize=12, fontweight="bold", y=1.08)
    fig.colorbar(image, ax=axes.ravel().tolist(), label=ylabel, shrink=0.9)
    return _save(fig, outdir, metric)


def _save(fig, outdir: str, metric: str) -> str:
    path = os.path.join(outdir, f"monte_carlo_{metric}.png")
    fig.savefig(path, format="png", dpi=200, bbox_inches="tight")
    plt.close(fig)
    return path


def clear_previous_plots(outdir: str) -> int:
    """Remove monte_carlo_*.png figures left by an earlier run, e.g. one that used different statistics."""
    removed = 0
    for path in glob.glob(os.path.join(outdir, "monte_carlo_*.png")):
        os.remove(path)
        removed += 1
    return removed


def plot_monte_carlo(
    summary: pd.DataFrame,
    params: list[str],
    outdir: str,
    stats: Sequence[str] = DEFAULT_STATS,
) -> list[str]:
    """Write one figure per metric and statistic and return their paths."""
    os.makedirs(outdir, exist_ok=True)
    swept = swept_parameters(summary, params)
    if not swept:
        print("No parameter varies across the runs; nothing to plot.")
        return []

    written = []
    for column, title, ylabel in plot_specs(stats):
        if summary[column].notna().sum() == 0:
            print(f"Skipping {column}: no run produced a value.")
            continue
        figure_data = summary
        if ylabel == TIME_LABEL:
            # One unit per figure so every point, cell and panel shares a scale
            unit, hours_per_unit = choose_time_unit(summary[column])
            figure_data = summary.copy()
            figure_data[column] = summary[column] / hours_per_unit
            ylabel = f"{TIME_LABEL} ({unit})"
        if len(swept) == 1:
            written.append(
                _plot_line(figure_data, swept[0], column, title, ylabel, outdir)
            )
        else:
            written.append(
                _plot_heatmaps(figure_data, swept, column, title, ylabel, outdir)
            )
    return written


def main() -> None:
    parser = argparse.ArgumentParser(
        description="Summarise and plot a trace Monte Carlo sweep."
    )
    parser.add_argument(
        "sweepdir",
        type=str,
        help="The directory containing the manifest and run directories.",
    )
    parser.add_argument(
        "--outdir",
        type=str,
        default=None,
        help="Where to write plots (default: <sweepdir>/plots).",
    )
    parser.add_argument(
        "--stats",
        type=str,
        default=",".join(DEFAULT_STATS),
        help="Comma-separated statistics across ground points: min, max, mean, std, median or pN (default: %(default)s).",
    )
    args = parser.parse_args()

    stats = [stat for stat in args.stats.split(",") if stat.strip()]
    for stat in stats:
        parse_stat(stat)  # fail on a bad name before any work is done

    outdir = args.outdir or os.path.join(args.sweepdir, "plots")
    summary, params = build_summary(args.sweepdir, stats)
    os.makedirs(outdir, exist_ok=True)
    clear_previous_plots(outdir)
    summary.to_csv(os.path.join(outdir, "monte_carlo_summary.csv"), index=False)
    print(
        f"\t Summarised {len(summary)} runs; plotting {', '.join(swept_parameters(summary, params)) or 'nothing'}..."
    )
    for path in plot_monte_carlo(summary, params, outdir, stats):
        print(f"\t Wrote {path}")


if __name__ == "__main__":
    main()

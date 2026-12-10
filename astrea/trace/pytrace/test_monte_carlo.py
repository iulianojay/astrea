import json
import math
import os
import sqlite3
import tempfile
import unittest
from contextlib import closing
from unittest.mock import patch

import monte_carlo
import numpy as np
import pandas as pd
from monte_carlo import (
    DEFAULT_STATS,
    _axis_values,
    _gap_p95_hours,
    _lookup,
    build_summary,
    choose_time_unit,
    clear_previous_plots,
    metric_columns,
    parse_stat,
    plot_monte_carlo,
    plot_specs,
    summarize_run,
    swept_parameters,
)

POINTS = ["[0°, 0°] (Earth)", "[0°, 1°] (Earth)", "[0°, 2°] (Earth)", "[0°, 3°] (Earth)"]


def write_run_tables(conn: sqlite3.Connection, scale: float = 1.0, run: int | None = None) -> None:
    """Four ground points: the first two have access, the third has none, the fourth is absent from every table.

    With a run, every table gets a run column, as Trace writes it; without one, the tables are in the older layout.
    """
    column = "run INTEGER, " if run is not None else ""
    prefix = (run,) if run is not None else ()
    slots = lambda n: ", ".join(["?"] * (len(prefix) + n))

    conn.execute(f"CREATE TABLE IF NOT EXISTS ground_locations ({column}name TEXT, latitude REAL, longitude REAL)")
    conn.executemany(f"INSERT INTO ground_locations VALUES ({slots(1)}, 0, 0)", [prefix + (name,) for name in POINTS])
    conn.execute(f"CREATE TABLE IF NOT EXISTS folds ({column}object TEXT, min_folds REAL, avg_folds REAL, max_folds REAL)")
    conn.executemany(
        f"INSERT INTO folds VALUES ({slots(1)}, 0, ?, ?)",
        [
            prefix + (POINTS[0] + " [sensor]", 0.5 * scale, 1.0),
            prefix + (POINTS[1], 0.25 * scale, 1.0),
            prefix + (POINTS[2], 0.0, 0.0),
        ],
    )
    conn.execute(f"CREATE TABLE IF NOT EXISTS access_metrics ({column}object TEXT, metric_type TEXT, time_value REAL)")
    conn.executemany(
        f"INSERT INTO access_metrics VALUES ({slots(3)})",
        [
            prefix + (POINTS[0], "AVG_DAILY_VIS", 3600.0 * scale),
            prefix + (POINTS[1], "AVG_DAILY_VIS", 7200.0 * scale),
            prefix + (POINTS[0], "MTTA", 3600.0 * scale),
            prefix + (POINTS[1], "MTTA", 10800.0 * scale),
            prefix + (POINTS[2], "MTTA", float("inf")),
        ],
    )
    conn.execute(
        f"CREATE TABLE IF NOT EXISTS receiver_rise_set_metrics ({column}object TEXT, metric_type TEXT, stat_type TEXT, percentiles TEXT)"
    )
    gap = lambda seconds: ",".join(["1"] * 7 + [str(seconds), "9"])
    conn.executemany(
        f"INSERT INTO receiver_rise_set_metrics VALUES ({slots(1)}, 'GAP', 'BASIC', ?)",
        [prefix + (POINTS[0], gap(3600.0 * scale)), prefix + (POINTS[1], gap(7200.0 * scale)), prefix + (POINTS[2], "")],
    )
    conn.execute(f"INSERT INTO receiver_rise_set_metrics VALUES ({slots(1)}, 'GAP', 'HYPER', '999')", prefix + (POINTS[0],))


def write_run_db(path: str, scale: float = 1.0) -> None:
    """A single run in the layout written before runs were recorded."""
    with closing(sqlite3.connect(path)) as conn:
        write_run_tables(conn, scale)
        conn.commit()


def write_sweep(root: str, runs: list[dict], missing: tuple[int, ...] = ()) -> str:
    """Write every run of a sweep to one database, as Trace does, and return its path. Runs in missing have no results."""
    path = os.path.join(root, "results.db")
    with closing(sqlite3.connect(path)) as conn:
        conn.execute("CREATE TABLE runs (run INTEGER PRIMARY KEY, parameters TEXT, config TEXT)")
        for index, parameters in enumerate(runs):
            conn.execute("INSERT INTO runs VALUES (?, ?, '{}')", (index, json.dumps(parameters)))
            if index not in missing:
                write_run_tables(conn, scale=1.0 + index, run=index)
        conn.commit()
    return path


class SummarizeRunTest(unittest.TestCase):
    def test_statistics_across_points_treat_missing_points_as_zero_and_skip_undefined_values(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = os.path.join(tmp, "results.db")
            write_run_db(path)
            summary = summarize_run(path, stats=("min", "mean", "median", "p95", "max"))

        self.assertAlmostEqual(summary["coverage_fraction"], 2 / 4)
        # Only the first two points have gaps: the third has an empty gap row and the fourth has no row at all
        self.assertAlmostEqual(summary["revisit_fraction"], 2 / 4)
        # Per point: folds [0.5, 0.25, 0, 0] (the unlisted fourth point counts as zero)
        self.assertAlmostEqual(summary["folds_min"], 0.0)
        self.assertAlmostEqual(summary["folds_mean"], 0.75 / 4)
        self.assertAlmostEqual(summary["folds_p50"], 0.0)
        self.assertAlmostEqual(summary["folds_p95"], 0.5)
        self.assertAlmostEqual(summary["folds_max"], 0.5)
        # Visibility hours [1, 2, 0, 0]
        self.assertAlmostEqual(summary["daily_vis_hours_mean"], 3 / 4)
        self.assertAlmostEqual(summary["daily_vis_hours_max"], 2.0)
        # MTTA hours [1, 3]: the infinite MTTA is not a value
        self.assertAlmostEqual(summary["mtta_hours_min"], 1.0)
        self.assertAlmostEqual(summary["mtta_hours_mean"], 2.0)
        self.assertAlmostEqual(summary["mtta_hours_max"], 3.0)
        # 95th percentile gap hours [1, 2]: the empty percentile string is not a value. The p95 of the p95 gaps:
        self.assertAlmostEqual(summary["gap_p95_hours_p95"], 2.0)
        self.assertAlmostEqual(summary["gap_p95_hours_min"], 1.0)

    def test_columns_match_the_requested_statistics(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = os.path.join(tmp, "results.db")
            write_run_db(path)
            summary = summarize_run(path, stats=("max", "p99"))
        self.assertEqual(list(summary), metric_columns(("max", "p99")))
        self.assertIn("gap_p95_hours_p99", summary)
        self.assertNotIn("gap_p95_hours_mean", summary)

    def test_database_without_tables_gives_nan(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = os.path.join(tmp, "empty.db")
            sqlite3.connect(path).close()
            summary = summarize_run(path)
        self.assertEqual(set(summary), set(metric_columns(DEFAULT_STATS)))
        self.assertTrue(all(math.isnan(value) for value in summary.values()))

    def test_gap_percentile_validation(self):
        self.assertTrue(np.isnan(_gap_p95_hours("")))
        with self.assertRaises(ValueError):
            _gap_p95_hours("1,2,3")


class ParseStatTest(unittest.TestCase):
    def test_names_labels_and_values(self):
        values = np.arange(1.0, 101.0)
        for name, suffix, label, expected in [
            ("min", "min", "Min", 1.0),
            ("max", "max", "Max", 100.0),
            ("mean", "mean", "Mean", 50.5),
            ("median", "p50", "Median", 50.0),
            ("p95", "p95", "95th Percentile", 95.0),
            ("P97.5", "p97.5", "97.5th Percentile", 98.0),
        ]:
            got_suffix, got_label, function = parse_stat(name)
            self.assertEqual((got_suffix, got_label), (suffix, label), name)
            self.assertAlmostEqual(function(values), expected, msg=name)

    def test_rejects_unknown_statistics(self):
        for bad in ["p0", "p101", "pabc", "mode", ""]:
            with self.assertRaises(ValueError, msg=bad):
                parse_stat(bad)


class BuildSummaryTest(unittest.TestCase):
    def test_each_run_is_read_from_the_shared_database(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = write_sweep(tmp, [{"a": 1}, {"a": 2}])
            summary, params = build_summary(path)
        self.assertEqual(params, ["a"])
        self.assertEqual(list(summary["run"]), [0, 1])
        self.assertEqual(list(summary["a"]), [1, 2])
        self.assertAlmostEqual(summary["folds_mean"][1], 2 * summary["folds_mean"][0])

    def test_run_without_results_is_kept_with_nan_metrics(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = write_sweep(tmp, [{"a": 1}, {"a": 2}], missing=(1,))
            summary, _ = build_summary(path)
        self.assertEqual(len(summary), 2)
        self.assertTrue(np.isnan(summary["folds_mean"][1]))
        self.assertFalse(np.isnan(summary["folds_mean"][0]))

    def test_database_without_runs_is_a_single_unswept_run(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = os.path.join(tmp, "results.db")
            write_run_db(path)
            summary, params = build_summary(path)
        self.assertEqual(params, [])
        self.assertEqual(len(summary), 1)
        self.assertAlmostEqual(summary["coverage_fraction"][0], 2 / 4)


class PlotMonteCarloTest(unittest.TestCase):
    FIGURES = len(metric_columns(DEFAULT_STATS))

    def plot(self, runs, stats=DEFAULT_STATS):
        with tempfile.TemporaryDirectory() as tmp:
            path = write_sweep(tmp, runs)
            summary, params = build_summary(path, stats)
            outdir = os.path.join(tmp, "plots")
            files = plot_monte_carlo(summary, params, outdir, stats)
            self.assertTrue(all(os.path.getsize(path) > 0 for path in files))
            return summary, params, [os.path.basename(path) for path in files]

    def test_one_swept_parameter_makes_a_line_plot_per_metric_and_statistic(self):
        _, _, files = self.plot([{"alt": 500}, {"alt": 510}, {"alt": 520}])
        self.assertEqual(len(files), self.FIGURES)
        self.assertIn("gap_p95_p95.png", files)
        self.assertIn("mtta_mean.png", files)
        self.assertIn("coverage_fraction.png", files)
        self.assertIn("revisit_fraction.png", files)

    def test_line_plots_mark_runs_only_when_asked(self):
        markers = []
        original = monte_carlo.plt.Axes.plot

        def record(ax, *args, **kwargs):
            markers.append(kwargs.get("marker"))
            return original(ax, *args, **kwargs)

        with patch.object(monte_carlo.plt.Axes, "plot", record), tempfile.TemporaryDirectory() as tmp:
            summary, params = build_summary(write_sweep(tmp, [{"alt": 500}, {"alt": 510}]), ("max",))
            plot_monte_carlo(summary, params, os.path.join(tmp, "plain"), ("max",))
            plot_monte_carlo(summary, params, os.path.join(tmp, "marked"), ("max",), markers=True)
        figures = 2 + 4
        self.assertEqual(markers, [None] * figures + ["o"] * figures)

    def test_custom_statistics_choose_the_figures(self):
        _, _, files = self.plot([{"alt": 500}, {"alt": 510}], stats=("max",))
        self.assertEqual(len(files), 2 + 4)
        self.assertIn("folds_max.png", files)
        self.assertNotIn("folds_mean.png", files)

    def test_two_and_three_swept_parameters_make_heatmaps(self):
        two = [{"alt": a, "n": n} for a in (500, 510, 520) for n in (2, 4)]
        self.assertEqual(len(self.plot(two)[2]), self.FIGURES)
        three = [{"alt": a, "n": n, "fov": f} for a in (500, 510) for n in (2, 4) for f in (10.0, 12.5)]
        self.assertEqual(len(self.plot(three)[2]), self.FIGURES)

    def test_categorical_parameter_values_are_supported(self):
        runs = [{"type": t, "n": n} for t in ("circular", "rectangular") for n in (1, 2)]
        self.assertEqual(len(self.plot(runs)[2]), self.FIGURES)

    def test_constant_parameters_are_not_axes_and_a_fully_constant_sweep_plots_nothing(self):
        runs = [{"alt": a, "n": 2} for a in (500, 510)]
        summary, params, files = self.plot(runs)
        self.assertEqual(swept_parameters(summary, params), ["alt"])
        self.assertEqual(len(files), self.FIGURES)
        self.assertEqual(self.plot([{"alt": 500}])[2], [])

    def test_lookup_keeps_integer_parameter_keys(self):
        # iterrows would turn the integer 400 into 400.0 and no cell would ever match.
        summary = pd.DataFrame({"alt": [400, 410], "n": [2, 4], "mean_folds": [0.5, 1.5]})
        lookup = _lookup(summary, ["alt", "n"], "mean_folds")
        self.assertEqual(lookup[("400", "2")], 0.5)
        self.assertEqual(lookup[("410", "4")], 1.5)

    def test_axis_values_sort_numbers_but_keep_run_order_for_strings(self):
        self.assertEqual(_axis_values(pd.DataFrame({"p": [3, 1, 2, 1]}), "p"), [1, 2, 3])
        self.assertEqual(_axis_values(pd.DataFrame({"p": ["b", "a", "b"]}), "p"), ["b", "a"])


class PlotSpecsTest(unittest.TestCase):
    def test_titles_name_the_metric_and_the_statistic_across_points(self):
        titles = {column: title for column, title, _ in plot_specs(("max",))}
        self.assertEqual(titles["mtta_hours_max"], "Mean Time To Access\n(Max across ground points)")
        self.assertEqual(titles["gap_p95_hours_max"], "95th Percentile Revisit Gap\n(Max across ground points)")


class ChooseTimeUnitTest(unittest.TestCase):
    def test_picks_the_largest_unit_a_typical_value_fills(self):
        self.assertEqual(choose_time_unit([0.0005, 0.0008])[0], "seconds")  # ~2-3 s
        self.assertEqual(choose_time_unit([0.05, 0.2])[0], "minutes")
        self.assertEqual(choose_time_unit([5.0, 12.0])[0], "hours")
        self.assertEqual(choose_time_unit([80.0, 150.0, 120.0])[0], "days")
        self.assertEqual(choose_time_unit([400.0, 900.0])[0], "weeks")
        self.assertEqual(choose_time_unit([20000.0])[0], "weeks")  # never larger than weeks
        self.assertEqual(choose_time_unit([1e-7])[0], "seconds")  # never smaller than seconds

    def test_outliers_and_missing_values_do_not_decide_the_unit(self):
        self.assertEqual(choose_time_unit([30.0, 40.0, 50.0, 5000.0, np.nan, np.inf, 0.0])[0], "days")
        self.assertEqual(choose_time_unit([np.nan, 0.0]), ("hours", 1.0))

    def test_returns_the_conversion_factor(self):
        unit, hours_per_unit = choose_time_unit([48.0])
        self.assertEqual(unit, "days")
        self.assertAlmostEqual(48.0 / hours_per_unit, 2.0)


class ClearPreviousPlotsTest(unittest.TestCase):
    def test_removes_only_summary_figures(self):
        with tempfile.TemporaryDirectory() as tmp:
            ours = ["folds_max.png", "gap_p95_p99.png", "coverage_fraction.png", "monte_carlo_old_stat.png"]
            theirs = ["monte_carlo_summary.csv", "ground_track.png", "avg_folds_of_coverage.png", "mean_time_to_access.png"]
            for name in ours + theirs:
                open(os.path.join(tmp, name), "w").close()
            self.assertEqual(clear_previous_plots(tmp), len(ours))
            self.assertEqual(sorted(os.listdir(tmp)), sorted(theirs))


if __name__ == "__main__":
    unittest.main()

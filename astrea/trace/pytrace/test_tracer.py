import os
import sqlite3
import tempfile
import unittest
from contextlib import closing
from unittest.mock import patch

import numpy as np
import pandas as pd
from scipy.interpolate import griddata
from tracer import Tracer, _gap_percentile_hours, _smooth_metric_grid


class RevisitGapPlotsTest(unittest.TestCase):
    def test_creates_missing_plot_directory(self):
        with tempfile.TemporaryDirectory() as tmp:
            with closing(sqlite3.connect(os.path.join(tmp, "results.db"))):
                pass
            outdir = os.path.join(tmp, "new", "plots")
            Tracer(tmp, outdir)
            self.assertTrue(os.path.isdir(outdir))
            Tracer(tmp, outdir)

    def test_reads_receiver_gap_percentiles_and_preserves_missing_points(self):
        with tempfile.TemporaryDirectory() as tmp:
            with closing(sqlite3.connect(os.path.join(tmp, "results.db"))) as conn:
                conn.execute(
                    "CREATE TABLE ground_locations (name TEXT, latitude REAL, longitude REAL)"
                )
                conn.executemany(
                    "INSERT INTO ground_locations VALUES (?, ?, ?)",
                    [("a", 0, 0), ("b", 0, 1), ("missing", 0, 2)],
                )
                conn.execute(
                    "CREATE TABLE receiver_rise_set_metrics "
                    "(object TEXT, metric_type TEXT, stat_type TEXT, percentiles TEXT)"
                )
                conn.executemany(
                    "INSERT INTO receiver_rise_set_metrics VALUES (?, ?, ?, ?)",
                    [
                        ("b", "GAP", "BASIC", "1,2,3,4,7200,6,10800,8,9"),
                        ("a", "GAP", "BASIC", "1,2,3,4,3600,6,7200,8,9"),
                        ("a", "GAP", "BASIC", "1,2,3,4,3600,6,7200,8,9"),
                        ("a", "GAP", "HYPER", "999"),
                    ],
                )
                conn.commit()
            tracer = Tracer(tmp, tmp)
            grid = (
                np.array([0.0, 1.0, 2.0]),
                np.array([0.0, 0.0, 0.0]),
                np.array([[0.0, 1.0, 2.0]]),
                np.array([[0.0, 0.0, 0.0]]),
            )
            with (
                patch.object(tracer, "build_grid", return_value=grid),
                patch.object(tracer, "plot_basemap"),
                patch.object(tracer, "plot_contourf") as contour,
                patch("tracer.plt.savefig") as save,
            ):
                tracer.plot_revisit_gap_percentiles((50, 90))
            self.assertEqual(contour.call_count, 2)
            self.assertEqual(contour.call_args_list[0].args[4], "50th Percentile Gap")
            self.assertEqual(contour.call_args_list[1].args[4], "90th Percentile Gap")
            np.testing.assert_equal(contour.call_args_list[0].args[2], [1, 2, np.nan])
            np.testing.assert_equal(contour.call_args_list[1].args[2], [2, 3, np.nan])
            np.testing.assert_equal(
                contour.call_args_list[0].kwargs["zi"], [[1, 2, np.nan]]
            )
            self.assertEqual(save.call_count, 2)

    def test_invalid_or_missing_gap_statistics(self):
        self.assertTrue(np.isnan(_gap_percentile_hours("", 50)))
        self.assertTrue(np.isnan(_gap_percentile_hours(None, 50)))
        with self.assertRaises(ValueError):
            _gap_percentile_hours("1,2", 50)

    def test_smoothing_preserves_mask_and_value_bounds(self):
        x, y = np.meshgrid(np.arange(3.0), np.arange(3.0))
        values = np.array([10, 10, 10, 10, np.nan, 40, 10, 40, 40])
        xi, yi = np.meshgrid(np.linspace(0, 2, 81), np.linspace(0, 2, 81))
        nearest = griddata((x.ravel(), y.ravel()), values, (xi, yi), method="nearest")
        smoothed = _smooth_metric_grid(x.ravel(), y.ravel(), values, xi, yi)

        np.testing.assert_array_equal(np.isnan(smoothed), np.isnan(nearest))
        self.assertGreaterEqual(np.nanmin(smoothed), 10.0 - 1e-10)
        self.assertLessEqual(np.nanmax(smoothed), 40.0 + 1e-10)
        self.assertTrue(np.any((smoothed > 10.1) & (smoothed < 39.9)))

    def test_mtta_plot_smooths_values_and_preserves_missing_points(self):
        with tempfile.TemporaryDirectory() as tmp:
            with closing(sqlite3.connect(os.path.join(tmp, "results.db"))):
                pass
            tracer = Tracer(tmp, tmp)
            x, y = np.meshgrid(np.arange(3.0), np.arange(3.0))
            xi, yi = np.meshgrid(np.linspace(0, 2, 81), np.linspace(0, 2, 81))
            grid = (x.ravel(), y.ravel(), xi, yi)
            names = [f"Earth {i}" for i in range(9)]
            ground = pd.DataFrame({"name": names})
            metrics = pd.DataFrame(
                {
                    "object": names[:-1],
                    "metric_type": ["MTTA"] * 8,
                    "time_value": [3600] * 4 + [14400] * 4,
                }
            )
            with (
                patch.object(tracer, "read_access_metrics_data", return_value=metrics),
                patch.object(tracer, "read_ground_locations_data", return_value=ground),
                patch.object(tracer, "build_grid", return_value=grid),
                patch.object(tracer, "plot_basemap"),
                patch.object(tracer, "plot_contourf") as contour,
                patch("tracer.plt.savefig"),
            ):
                tracer.plot_mtta()

            values = contour.call_args.args[2]
            smoothed = contour.call_args.kwargs["zi"]
            nearest = griddata((grid[0], grid[1]), values, (xi, yi), method="nearest")
            np.testing.assert_array_equal(np.isnan(smoothed), np.isnan(nearest))
            self.assertTrue(np.any((smoothed > 1.01) & (smoothed < 3.99)))
            self.assertGreaterEqual(np.nanmin(smoothed), 1.0 - 1e-10)
            self.assertLessEqual(np.nanmax(smoothed), 4.0 + 1e-10)


if __name__ == "__main__":
    unittest.main()

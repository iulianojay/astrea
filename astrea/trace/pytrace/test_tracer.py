import os
import sqlite3
import tempfile
import unittest
from contextlib import closing
from unittest.mock import patch

import numpy as np
import pandas as pd
from scipy.interpolate import griddata
from results_db import default_plot_dir
from tracer import Tracer, _gap_percentile_hours, _region_mask, _smooth_metric_grid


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


class RunSelectionTest(unittest.TestCase):
    def test_reads_only_the_requested_run_of_a_shared_database(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = os.path.join(tmp, "results.db")
            with closing(sqlite3.connect(path)) as conn:
                conn.execute("CREATE TABLE access_metrics (run INTEGER, object TEXT, metric_type TEXT, time_value REAL)")
                conn.executemany(
                    "INSERT INTO access_metrics VALUES (?, 'a', 'MTTA', ?)", [(0, 10.0), (1, 20.0), (1, 30.0)]
                )
                conn.commit()
            outdir = os.path.join(tmp, "plots")
            self.assertEqual(list(Tracer(path, outdir).read_access_metrics_data()["time_value"]), [10.0])
            self.assertEqual(list(Tracer(tmp, outdir, run=1).read_access_metrics_data()["time_value"]), [20.0, 30.0])


class RunPlotDirTest(unittest.TestCase):
    def test_run_of_a_sweep_plots_into_a_folder_named_after_its_parameters(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = os.path.join(tmp, "results.db")
            with closing(sqlite3.connect(path)) as conn:
                conn.execute("CREATE TABLE runs (run INTEGER PRIMARY KEY, parameters TEXT, config TEXT)")
                conn.executemany(
                    "INSERT INTO runs VALUES (?, ?, '{}')",
                    [
                        (0, '{"constellation-altitude_km": 550.5, "sensors-0-name": "left"}'),
                        (1, '{"sensors-0-fov": {"type": "circular", "half_cone_angle_deg": 10}}'),
                    ],
                )
                conn.commit()
            plots = os.path.join(tmp, "plots")
            self.assertEqual(
                default_plot_dir(path, 0), os.path.join(plots, "constellation-altitude_km=550.5,sensors-0-name=left")
            )
            self.assertEqual(
                default_plot_dir(path, 1),
                os.path.join(plots, "sensors-0-fov=__type___circular_,_half_cone_angle_deg__10_"),
            )

    def test_single_run_plots_into_the_plots_directory(self):
        with tempfile.TemporaryDirectory() as tmp:
            path = os.path.join(tmp, "results.db")
            sqlite3.connect(path).close()
            self.assertEqual(default_plot_dir(path, 0), os.path.join(tmp, "plots"))


class RegionMaskTest(unittest.TestCase):
    def test_full_rectangular_grid_is_not_masked(self):
        lons, lats = np.meshgrid(np.arange(-70.0, -49.0, 2.0), np.arange(-30.0, -9.0, 2.0))
        lon_grid, lat_grid = np.meshgrid(np.linspace(-70.0, -50.0, 101), np.linspace(-30.0, -10.0, 101))
        mask = _region_mask(lons.ravel(), lats.ravel(), lon_grid, lat_grid)
        self.assertTrue(mask.all())

    def test_area_without_points_is_masked(self):
        # An L-shaped region: the north-east quadrant of the box has no points
        lons, lats = np.meshgrid(np.arange(0.0, 21.0, 1.0), np.arange(0.0, 21.0, 1.0))
        keep = (lons <= 10.0) | (lats <= 10.0)
        lon_grid, lat_grid = np.meshgrid(np.linspace(0.0, 20.0, 81), np.linspace(0.0, 20.0, 81))
        mask = _region_mask(lons[keep], lats[keep], lon_grid, lat_grid)
        self.assertTrue(mask[(lon_grid <= 10.5) | (lat_grid <= 10.5)].all())
        self.assertFalse(mask[(lon_grid >= 12.0) & (lat_grid >= 12.0)].any())

    def test_cells_outside_the_projection_are_masked(self):
        mask = _region_mask(np.array([0.0, 1.0]), np.array([0.0, 0.0]), np.array([[0.5, 1e30]]), np.array([[0.0, 1e30]]))
        np.testing.assert_array_equal(mask, [[True, False]])


if __name__ == "__main__":
    unittest.main()

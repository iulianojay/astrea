# Configuration

A Trace configuration is a JSON file with five required blocks, `analysis`, `constellation`, `sensors`, `grounds` and `output`, and an optional `monte_carlo` block for [parameter sweeps](running.md#monte-carlo-sweeps). Every key below is required unless marked optional.

This is `astrea/trace/examples/brazil_revisit.json`, which covers Brazil with two side-looking imagers on a pair of sun-synchronous satellites for 30 days:

```json
{
    "analysis": {
        "sim_time_days": 30,
        "resolution_min": 0.16667,
        "epoch": "2026-06-01 00:00:00"
    },
    "constellation": {
        "altitude_km": 570,
        "inclination_deg": 97.77,
        "n_sats": 2,
        "n_planes": 1,
        "phasing": 1,
        "anchor_raan_deg": 98.167,
        "anchor_true_anomaly_deg": 0
    },
    "sensors": [
        {
            "name": "imager_left",
            "fov": { "type": "rectangular", "half_cross_track_deg": 10, "half_along_track_deg": 7.5 },
            "off_nadir_cross_track_deg": -25
        },
        {
            "name": "imager_right",
            "fov": { "type": "rectangular", "half_cross_track_deg": 10, "half_along_track_deg": 7.5 },
            "off_nadir_cross_track_deg": 25
        }
    ],
    "grounds": {
        "grids": [
            {
                "type": "uniform",
                "country": "Brazil",
                "spacing_deg": 0.1,
                "lat_range_deg": [-34, 6],
                "lon_range_deg": [-74, -34]
            }
        ]
    },
    "output": {
        "outdir": "astrea/trace/examples/output/brazil_revisit_570",
        "db_name": "brazil_revisit.db",
        "print_progress": true,
        "run_plotter": true,
        "save_results": true
    }
}
```

## `analysis`

| Key | Description |
| --- | --- |
| `sim_time_days` | Length of the analysis window, in days. |
| `resolution_min` | Time step, in minutes. Satellites are propagated with this fixed step and the access geometry is sampled at it; access windows are then refined between samples. See [choosing the resolution](access_analysis.md#choosing-the-resolution) for how large it can be. |
| `epoch` | Start of the analysis window, as `"YYYY-MM-DD HH:MM:SS"`. The seconds may include a fraction. |

## `constellation`

A single Walker constellation of circular orbits.

| Key | Description |
| --- | --- |
| `altitude_km` | Orbit altitude above the Earth's equatorial radius, in km. |
| `inclination_deg` | Orbit inclination, in degrees. |
| `n_sats` | Total number of satellites (Walker _T_). Must be a multiple of `n_planes`. |
| `n_planes` | Number of equally spaced orbital planes (Walker _P_). |
| `phasing` | Walker phasing parameter _F_. |
| `anchor_raan_deg` | Right ascension of the ascending node of the first plane, in degrees. |
| `anchor_true_anomaly_deg` | True anomaly of the first satellite, in degrees. |

## `sensors`

A list of sensors. Every satellite carries every sensor in the list.

| Key | Description |
| --- | --- |
| `name` | Sensor name. |
| `fov` | Field of view; see below. |
| `boresight` | Optional. Boresight direction as `[r, i, c]` in the satellite's radial, in-track, cross-track frame. Defaults to nadir, `[-1, 0, 0]`. |
| `off_nadir_cross_track_deg` | Optional, instead of `boresight`. Boresight angle from nadir towards +cross-track, in degrees; negative values point towards -cross-track. |

The field of view is one of:

| `type` | Keys | Shape |
| --- | --- | --- |
| `"circular"` | `half_cone_angle_deg` | A cone of the given half-angle about the boresight. |
| `"rectangular"` | `half_cross_track_deg`, `half_along_track_deg` | A rectangle of the given half-angles about the boresight, each between 0 and 90 degrees. The along-track sides are aligned with the satellite's direction of travel. |

## `grounds`

| Key | Description |
| --- | --- |
| `grids` | A list of ground grids. Currently only the first grid is used. |

Each grid is either a latitude/longitude box or a named region:

| Key | Description |
| --- | --- |
| `type` | Grid layout: `"uniform"`, `"equal_area"`, `"weighted_ns"` or `"weighted_ew"`. |
| `spacing_deg` | Spacing between grid points, in degrees. |
| `weight` | Optional. Weighting factor for the weighted layouts; defaults to 0. |
| `lat_range_deg` | `[min, max]` latitude, in degrees. Required for a box; for a region, optional and limits the grid to part of it. |
| `lon_range_deg` | `[min, max]` longitude, in degrees. Required for a box; for a region, optional and limits the grid to part of it. |
| `country` | Optional. A country name, or a list of names, to cover. |
| `ocean` | Optional. An ocean name, or a list of names, to cover. |

A grid needs either both ranges, or a `country` or `ocean`. Names are looked up, ignoring case, in the Natural Earth data bundled with Trace, for example `"Brazil"`, `"North Atlantic Ocean"` or `"Mediterranean Sea"`, and are checked when the configuration is read. With a region, only the points inside it are kept, so a spacing that is coarse for a small country can leave no points at all, which is reported as an error.

## `output`

| Key | Description |
| --- | --- |
| `outdir` | Directory for the results database, plots and a copy of the configuration file, created if needed. Every run of a sweep writes to the same directory and database. |
| `db_name` | File name of the SQLite results database, written in `outdir`. An existing database of that name is replaced. |
| `print_progress` | Print progress and the time taken by each stage. |
| `save_results` | Save the results database. |
| `run_plotter` | Plot the results after saving them. Has no effect unless `save_results` is enabled. |

See [Outputs](outputs.md) for what is written.

## `monte_carlo`

Optional. Maps parameter chains, such as `"constellation-altitude_km"`, to lists or ranges of values to sweep. See [Monte Carlo sweeps](running.md#monte-carlo-sweeps).

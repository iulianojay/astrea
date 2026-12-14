# Natural Earth boundaries

Region boundaries used to build ground grids over a named country or ocean (`"country"` / `"ocean"` in a grid
config). Both files are the unmodified 1:110m GeoJSON exports of [Natural Earth](https://www.naturalearthdata.com/)
(version 5.2.0-pre of <https://github.com/nvkelso/natural-earth-vector>). Natural Earth data is in the public domain.

| File | Contents | Names matched |
|---|---|---|
| `ne_110m_admin_0_countries.geojson` | 177 countries | `NAME`, `NAME_LONG`, `ADMIN`, `ISO_A3` |
| `ne_110m_geography_marine_polys.geojson` | 29 oceans and seas | `name`, `name_en` |

Name matching ignores case. At 1:110m, small countries and islands are simplified or absent, and coastlines are
accurate to roughly 10 km. The marine polygons do not tile the globe: seas such as the Caribbean are cut out of the
surrounding ocean, and there is no separate polygon for some coastal waters.

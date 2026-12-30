# Selecting a GRAIL lunar gravity field

Choose the coefficients for the lunar principal axes (PA) frame used by your
ephemeris. Both initializers provide a static, fully normalized field through
degree and order 150. Each uses the reference radius and GM of its own solution.

| Lunar PA frame | PDS solution | Trick module under `lib/jeod/JEOD_S_modules` |
| --- | --- | --- |
| DE421 | [GRGM660PRIM](https://pds-geosciences.wustl.edu/grail/grail-l-lgrs-5-rdr-v1/grail_1001/shadr/gggrx_0660pm_sha.lbl) | `moon_grail150.sm` |
| DE440 | [GL1800F](https://pds-geosciences.wustl.edu/grail/grail-l-lgrs-5-rdr-v1/grail_1001/shadr/jggrx_1800f_sha.lbl) | `moon_grail150_de440.sm` |

For DE440, include `moon_grail150_de440.sm` as the only Moon module in
`S_define`. The module creates a gravity source. The simulation selects
the ephemeris and activates the vehicle's harmonic gravity control.
For example, in `docs/Training/Exercises/Solutions/SIM_14`, replace
`moon_basic.sm` and add the following after loading
`Modified_data/vehicle_grav_controls.py` in the input file.

```python
env.de4xx.set_model_number(440)
vehicle.moon_grav_control.active = True
vehicle.moon_grav_control.spherical = False
vehicle.moon_grav_control.degree = 150
vehicle.moon_grav_control.order = 150
```

For a short check with the exercise's original initial state, replace the
final stop time with `trick.sim_services.exec_set_terminate_time(60.0)`.
The example's 1,500 m/s starting speed at a radius of 2,000 km leads to a
periapsis inside the model's 1,738 km reference sphere on a longer run.

With spherical gravity enabled or degree set to zero, the vehicle uses only
the monopole. When using C++ directly, select
`jeod::SphericalHarmonicsGravitySource_moon_GRAIL150_DE440_default_data`.

## Reproducing the DE440 coefficients

The build uses the checked-in table. To verify it from this directory, fetch
the first 11,477 fixed-length PDS records, including both header records.
The generator also accepts the complete file. Keep the original line endings.

```sh
curl -fL --range 0-1400193 -o jggrx_1800f_sha.tab \
  https://pds-geosciences.wustl.edu/grail/grail-l-lgrs-5-rdr-v1/grail_1001/shadr/jggrx_1800f_sha.tab
python3 scripts/generate_grail150_de440.py jggrx_1800f_sha.tab --check
```

Omit `--check` to regenerate the include file. The script verifies the PDS
prefix digest before writing. The initializer uses GM for degree zero and
omits the zero degree-one terms. The remaining 11,473 pairs run from
(2, 0) to (150, 150) in degree-major order.

## Modification history

2026-12-30 — [Seohyeon Chang](https://github.com/0oooh) added the DE440 GL1800F
initializer, coefficient generator, and CMake and Trick registrations,
and documented the DE421 frame of the existing GRAIL150 model.
This Modification is derived from the original JEOD software provided by NASA.

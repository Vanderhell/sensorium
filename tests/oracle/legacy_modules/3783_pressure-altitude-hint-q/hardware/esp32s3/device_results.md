# ESP32-S3 device validation — rm_pressure_altitude_hint_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10.

The isolated 636-byte table implementation was compiled and uploaded. Arduino reports 279,291 bytes program storage and 21,436 bytes global/static RAM. A Python Decimal oracle independently evaluates the ISA pressure-altitude formula at 50-digit precision and rounds to millimeters using nearest-even; it does not use the table. Each valid device result was required to be within 310 mm of the reference. Invalid pressure/null-pointer cases had to fail without changing the output sentinel.

## Differential test

| Run | Cases | Mismatches | Maximum absolute error | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|---:|
| Full integer pressure domain, 22,633..101,325 Pa | 78,693 | 0 | 307 mm | 348.16 | 7,180 |
| Seed 0x3783c0df, boundaries + random uint32/null cases | 25,009 | 0 | 5 mm | 36.04 | 4,340 |
| Seed 0x3783c0e0, boundaries + random uint32/null cases | 25,009 | 0 | 5 mm | 37.52 | 3,913 |
| Total | 128,711 | 0 | 307 mm | — | 7,180 |

The exhaustive supported-domain run confirms the stated <0.31 m error bound on the ESP32-S3: worst observed absolute error was 307 mm, with monotonic outputs throughout the full integer-Pa domain. Full-domain mean execution was 1.451 microseconds at 240 MHz. Maximum observed cycle count is not a WCET guarantee; interrupts can add outliers. Random-run means include rejected values and are not directly comparable to valid interpolation calls.

## Embedded use

Useful for bounded pressure-altitude hints in embedded environmental or aviation instrumentation when the fixed ISA datum and supported pressure range match the application. The lookup avoids runtime `pow` and is O(1), but costs 636 bytes of table ROM and gives pressure altitude, not terrain/geometric height. Use a sensor-specific calibration or another atmosphere model when conditions differ; use a libm formula if code size is less important than supporting a configurable model. Do not extrapolate outside the validated pressure range.

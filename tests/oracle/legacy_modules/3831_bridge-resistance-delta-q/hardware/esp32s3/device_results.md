# ESP32-S3 device validation — rm_bridge_resistance_delta_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10. The isolated candidate implementation compiled and uploaded successfully. Arduino reported 278,611 bytes program storage and 21,436 bytes global/static RAM; no table or heap is used.

The verifier uses an independent Python arbitrary-precision integer oracle for `Rnom * GF_Q16.16 * strain_microstrain / 65,536,000`, with signed nearest-even rounding. It checks exact status and milliohm output, including preservation of sentinel `0x12345678` for invalid/null inputs and signed output overflow.

## Differential test

| Run | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| Every nominal resistance 1..32 ohm × 8 selected gauge-factor codes × every strain -100..100 microstrain | 51,456 | 0 | 304.74 | 4,906 |
| Seed 0x3831b12d, directed ties/extremes/invalids + 100,000 seeded full-width tuples | 100,011 | 0 | 396.79 | 7,292 |
| Total | 151,467 | 0 | — | 7,292 |

All outputs and statuses matched the exact oracle. The reduced grid covers positive/negative strain, coefficient and nominal-resistance scales; the seeded campaign spans the full uint32 gauge-factor and int16 strain domains, with output overflow cases. At 240 MHz the mean timings were 1.270 and 1.653 microseconds. Maximum observed cycles are not a WCET guarantee.

## Embedded use

Useful as one bounded arithmetic step in strain-gauge/load-cell calibration when the datasheet supplies nominal resistance and gauge factor and firmware needs the individual element's milliohm delta. This does not compute quarter/half/full bridge voltage or force, and omits temperature drift, Poisson response, lead resistance, hysteresis, and gauge nonlinearity. Use topology-specific bridge equations and calibration for measured force/voltage conversion.

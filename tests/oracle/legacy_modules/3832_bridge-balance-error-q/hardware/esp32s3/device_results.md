# ESP32-S3 device validation — rm_bridge_balance_error_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10. The production implementation compiled and uploaded successfully. Arduino reported 278,631 bytes program storage and 21,436 bytes global/static RAM; no heap or lookup table is used.

The independent Python oracle computes both divider fractions with `fractions.Fraction`, subtracts them exactly, then rounds the combined result once to Q16.16 using signed nearest-even rounding. It verifies status, output and preservation of sentinel `0x12345678` for zero arms and null output.

## Differential test

| Run | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| Exhaustive four-arm tuples, each arm 1..12 ohms | 20,736 | 0 | 363.84 | 4,615 |
| Seed 0x3832bada, directed balanced/polarity/zero-arm cases + 50,000 seeded uint16 tuples + null | 50,010 | 0 | 373.80 | 4,962 |
| Total | 70,746 | 0 | — | 4,962 |

All values matched the exact rational oracle, including the one-rounding contract. Cases cover balanced bridges, swapped polarity, maximum uint16 values through seeded inputs, every zero-arm failure position, and null-output preservation. At 240 MHz, means were 1.516 and 1.558 microseconds. Maximum observed cycles are not a WCET guarantee.

## Embedded use

Useful for load-cell, strain, pressure, and force firmware that needs excitation-normalized Wheatstone imbalance with one well-defined rounding step. The result is electrical imbalance only; it does not infer force or strain and assumes the physical arms are mapped to the documented orientation. Use topology-specific calibration and ADC correction for real sensor conversion. This API rejects zero arms and uint16 is the maximum input width.

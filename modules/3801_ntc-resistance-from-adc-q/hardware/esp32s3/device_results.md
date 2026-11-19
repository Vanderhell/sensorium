# ESP32-S3 device validation — rm_ntc_resistance_from_adc_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10. The production C source was compiled and uploaded as an isolated device harness. Arduino reported 278,619 bytes program storage and 21,436 bytes global/static RAM; the harness adds no table or heap use.

The verifier uses an independent Python arbitrary-precision integer oracle for the exact rational divider equation and implements nearest-even rounding from quotient/remainder. It checks all three outputs (success, resistance, and failure sentinel `0x12345678`) against the mathematical contract.

## Differential test

| Run | Cases | Mismatches | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|
| Every ADC code for full scales {1, 2, 3, 15, 255, 1023, 4095, 4096, 65535}, each with fixed resistors {1, 10,000, UINT32_MAX} | 225,102 | 0 | 291.98 | 4,841 |
| Seed 0x3801c0df, directed limits + 50,000 seeded full-width triples + invalid/null | 50,014 | 0 | 179.63 | 4,563 |
| Seed 0x3801c0e0, directed limits + 50,000 seeded full-width triples + invalid/null | 50,014 | 0 | 179.66 | 4,715 |
| Total | 325,130 | 0 | — | 4,841 |

The exhaustive reduced-width sweeps include zero, every interior code, the full-scale open endpoint, exact ties, and overflow behavior for small and extreme resistor values. Seeded runs cover arbitrary 32-bit ADC, full-scale, and resistor inputs, including invalid combinations and null output. All 325,130 cases matched exactly. At 240 MHz, means were 1.217 microseconds on the exhaustive suite and 0.748 microseconds on each seeded suite. Maximum observed cycle counts are not a WCET guarantee.

## Embedded use

Useful in battery, appliance, motor, and environmental firmware using the documented ratiometric divider topology, where a checked resistance in whole ohms is needed before a separate thermistor temperature conversion. The operation is deterministic, stateless, uses wide integer arithmetic, and preserves output on failure. The measurement's actual accuracy still depends on ADC calibration, resistor tolerance, divider orientation, and self-heating. Use a different equation for reversed/non-ratiometric circuits, or direct ADC-to-temperature lookup when resistance is not otherwise required.

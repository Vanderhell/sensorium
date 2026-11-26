# ESP32-S3 device validation — rm_humidity_abs_hint_q

Board: ESP32-S3 v0.2 at 240 MHz, USB Serial/JTAG (COM36); Arduino ESP32 core 3.3.10. Firmware compiled and uploaded successfully. Arduino reported 279,263 bytes program storage and 21,436 bytes global/static RAM. The candidate's read-only saturation-pressure table is 404 bytes.

An independent Python Decimal oracle evaluated Buck saturation pressure and the ideal-gas density equation at 50-digit precision. Each valid output was checked against nearest-even integer mg/m^3 and the documented 10 mg/m^3 error bound. Invalid and null-output calls had to return failure and preserve sentinel `0x12345678`.

## Differential test

| Run | Cases | Mismatches | Maximum absolute error | Mean cycles/call | Maximum observed cycles |
|---|---:|---:|---:|---:|---:|
| Every centi-degree 0..50 C × RH {0, 0.01, 50, 99.99, 100}% × pressure {80,000, 101,325, 110,000} Pa | 75,015 | 0 | 5.945512 mg/m³ | 985.41 | 7,728 |
| Seed 0x3786c0df, directed boundaries + 15,000 seeded full-width tuples + invalid/null | 15,010 | 0 | 0.316035 mg/m³ | 36.62 | 3,606 |
| Seed 0x3786c0e0, directed boundaries + 15,000 seeded full-width tuples + invalid/null | 15,010 | 0 | 0.316035 mg/m³ | 38.12 | 4,311 |
| Total | 105,035 | 0 | 5.945512 mg/m³ | — | 7,728 |

No mismatch occurred; all measured errors were within the 10 mg/m³ contract. The device timing measures the function body with the ESP32 cycle counter at 240 MHz; full-grid mean was 4.106 microseconds and seeded-run means were 0.153 and 0.159 microseconds. Maximum observed cycles are samples, not a WCET guarantee. The large full-grid mean reflects its test distribution (including its five RH levels and three pressures); cycle timing is not presented as a universal constant.

## Embedded use

Suitable for a bounded integer humidity-density estimate on MCU firmware lacking a convenient floating-point `exp`, especially in environmental logging, greenhouse or storage monitoring, and condensation-risk logic. Runtime avoids transcendental math, with a 404-byte table and no dynamic allocation. This remains specialized: sensor error can exceed arithmetic error, the model covers liquid water only over 0..50 C and 80..110 kPa, and an FPU/libm target may prefer the direct formula. The observed maximum error in this device campaign was below the documented 10 mg/m³ tolerance.

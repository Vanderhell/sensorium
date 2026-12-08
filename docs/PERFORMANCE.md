# Performance measurements

## ESP32-S3 validation build (2026-12-08)

- Target: ESP32-S3 at 240 MHz.
- Toolchain: ESP-IDF 5.5.1, Xtensa GCC 14.2.0.
- Optimization: `-O3`; test checks retained.
- Hardware test programs: 37/37 passed.
- Validation application image: 240,624 bytes, including ESP-IDF runtime and validation harness; this is not isolated Sensorium library size.
- Per-operation cycle counts: NOT MEASURED.
- Isolated library flash, static RAM and stack usage: NOT MEASURED.
- Main-task stack configured at 24,576 bytes; this is not measured consumption or a proven bound.

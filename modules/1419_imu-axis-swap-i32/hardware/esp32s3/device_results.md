# ESP32-S3 device validation

- Primitive/category: `rm_imu_axis_swap_i32`, signed 3D vector transform for configurable IMU mounting-axis remap. Swaps selected elements in a three-axis sensor vector; useful when a board's sensor axes differ from application coordinates.
- Device/build: ESP32-S3 at 240 MHz, COM36, Arduino ESP32 core 3.3.10; compile, upload, and flash verification succeeded. Firmware: 278,643 bytes flash, 21,436 bytes reported globals.
- Test: three deterministic sessions, 10,051 calls each (30,153 total); zero mismatches. Each session exercised all nine axis pairs, identity swaps, signed extrema, aliased input/output, null-pointer/invalid-index failures, output preservation, and 10,000 seeded random vectors.
- Oracle: Python tuple model independent of the C implementation.
- Measured function time at 240 MHz: per-session mean 0.10980–0.11086 µs; highest observed call 1,101 cycles (4.59 µs). Serial transfer excluded.
- Stability: all runs completed without reset, timeout, or mismatch.
- Reproduce with `verify_device.py COM36`.

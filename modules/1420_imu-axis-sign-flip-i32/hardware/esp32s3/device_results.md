# ESP32-S3 device validation

- Primitive/category: `rm_imu_axis_sign_flip_i32`, signed 3D vector transform for IMU mounting orientation. It negates one selected sensor axis, useful when the physical sensor orientation reverses a coordinate direction.
- Device/build: ESP32-S3 at 240 MHz, COM36, Arduino ESP32 core 3.3.10; compilation, upload, and flash verification succeeded. Firmware: 278,643 bytes flash and 21,436 bytes reported globals.
- Test: three deterministic sessions × 10,024 calls (30,072 total), zero mismatches against a Python tuple model. Covered all axes, ordinary and signed-extreme values, `INT32_MIN` selected and unselected, aliasing, invalid indices/null pointers, failure atomicity, and 10,000 seeded random vectors per run.
- Timing: session means 0.11985–0.12097 µs/call; highest observed 1,104 cycles (4.60 µs) at 240 MHz. Serial transfer excluded.
- Stability: no reset, timeout, or mismatch across all sessions.
- Reproduce with `verify_device.py COM36`.

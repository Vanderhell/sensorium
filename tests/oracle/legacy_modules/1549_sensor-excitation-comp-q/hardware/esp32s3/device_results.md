# ESP32-S3 device validation

- Primitive/category: `rm_sensor_excitation_comp_q`, ratiometric sensor calibration. Scales a signed Q16.16 sensor reading by nominal/actual positive excitation; useful for bridge sensors and analog measurement chains whose output tracks excitation voltage.
- Device/build: ESP32-S3 at 240 MHz, COM36, Arduino ESP32 core 3.3.10; compiled, uploaded and flash-verified. Firmware 278,611 bytes flash and 21,436 bytes reported globals.
- Test: three deterministic runs × 30,054 cases (90,162 calls), zero mismatches against Python `Fraction` nearest-even oracle. Covered positive/negative ties, all signed extrema, ratios causing output overflow, nonpositive excitation, null output and atomic failure, plus 30,000 seeded full-width triples per run.
- Timing: means 0.41130–0.41233 µs/call; maximum 1,787 cycles (7.45 µs) at 240 MHz. Serial transfer excluded.
- Stability: no reset, timeout, or mismatch over all sessions.
- Reproduce with `verify_device.py COM36`.

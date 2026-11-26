# ESP32-S3 device results

- Target: ESP32-S3 revision v0.2, USB Serial/JTAG, CPU configured to 240 MHz.
- Build: Arduino ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc`; compile PASS. Sketch image 279,248 bytes (Arduino reports 279,099 bytes / 21% flash); globals 23,476 bytes, including a 255-point calibration buffer.
- Upload: PASS on COM36; esptool verified the image.
- Device run: 110,470 valid calls: exhaustive reduced two-knot tables/temperatures, full-width and nearest-even tie boundaries, and 10,000 seeded monotone full-width tables with endpoint, knot and random probes.
- Oracle: independent Python exact `Fraction` interpolation and nearest-even unsigned rounding. Both order-sensitive device digests matched: `0xcbcfd9e24db0dcc0` and `0x4b5fb72b08166005`.
- Timing: mean 224.869 cycles/call, max observed 1,850 cycles at 240 MHz. Each call validates its complete table, O(n), then binary-searches a segment.
- Existing host test directory rerun: 3 passed (4.78 s), including invalid-table/output preservation and full-width seeded monotonicity tests.
- Device stream used valid tables/non-null outputs. Invalid tables and null output remain host-tested; no physical ADC sampling was performed, so this validates lookup arithmetic, not sensor calibration accuracy.

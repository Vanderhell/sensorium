# ESP32-S3 device results

- Target: ESP32-S3 revision v0.2, USB Serial/JTAG at 240 MHz.
- Build: Arduino ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc`; compile/upload PASS. Sketch image 279,232 bytes (Arduino reports 279,087 bytes / 21%); globals 23,476 bytes, including a 255-knot table buffer.
- Device run: 190,485 queries. Coverage includes exhaustive small tables/query values, exact resistance ties, repeated-temperature plateaus, endpoint clamps, invalid knot ordering, and 10,000 seeded full-width monotone tables with endpoint, exact-knot, and random queries.
- Oracle: independent Python exact `Fraction` interpolation, first-resistance plateau rule, and nearest-even rounding. Both device digests matched: `0xc1bbd018ab9c4ba1` and `0x43c5f8efe84521e3`.
- Timing: mean 259.774 cycles/query, maximum observed 1,727 cycles at 240 MHz. Seeded tables contained at most 20 knots; host suite covers endpoint and invalid cases, but no device random table exceeded 20 knots.
- Host suite rerun: 3 passed (7.27 s), including null/invalid inputs, full-width boundaries, plateaus, monotonicity and determinism.

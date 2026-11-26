# ESP32-S3 device results

- Target: ESP32-S3 revision v0.2, USB Serial/JTAG at 240 MHz.
- Build: Arduino ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc`; compile/upload PASS. Sketch image 279,216 bytes (Arduino reports 279,067 bytes / 21%); globals 21,436 bytes. It exercises the integrated production `rm_parallel_resistance_u32`; include path was localized for the standalone sketch.
- Device run: 165,542 input pairs / 331,084 function calls, with both argument orders checked: exhaustive 8-bit resistor pairs, zero and uint32 boundaries, and 100,000 seeded full-width pairs.
- Oracle: independent Python `Fraction(a*b, a+b)` nearest-even result; digest matched in order-sensitive checksums `0x089303edcaf8dd17b` and `0x53afe3e76b25c218`. Symmetry was checked by evaluating both input orders.
- Timing: mean 247.696 cycles per call; maximum observed 3,756 cycles at 240 MHz.
- Host differential/property suite rerun: 2 passed (2.54 s), including seeded symmetry/bounds and monotonicity sweeps.

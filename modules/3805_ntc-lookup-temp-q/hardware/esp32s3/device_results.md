# ESP32-S3 device results

- Target: ESP32-S3 revision v0.2, USB Serial/JTAG, CPU configured to 240 MHz.
- Build: Arduino ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc`; compile PASS. Sketch image 279,264 bytes (Arduino reports 279,119 bytes / 21% flash); globals 23,476 bytes, including 255 calibration points.
- Upload: PASS on COM36; esptool verified application image.
- Device run: 111,406 calls: exhaustive two-knot small value/resistance domain, full-width span/clamp points, 255-point table endpoints and 10,000 seeded monotone 5-point full-width tables with all selected probes.
- Oracle: independent Python exact `Fraction` interpolation and signed ties-to-even rounding; both order-sensitive device digests matched: `0x73f08884bd1b5292` and `0x63ef0e4a23177cfd`.
- Timing: mean 227.972 cycles/call, max observed 3,932 cycles at 240 MHz. Timings include per-call O(n) table validation; max here covers tables up to 255 points.
- Existing host differential suite rerun: 4 passed (4.96 s), including 110,000 generated full-width probes.
- Invalid table and null-output behavior remain exercised by host C/Python tests; device stream used valid tables and non-null result storage.

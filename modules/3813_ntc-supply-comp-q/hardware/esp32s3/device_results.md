# ESP32-S3 device results

- Target: ESP32-S3 revision v0.2, USB Serial/JTAG at 240 MHz.
- Build: Arduino ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc`; compile and upload PASS. Sketch image 279,088 bytes (Arduino reports 278,939 bytes / 21% flash); globals 21,436 bytes.
- Device run: 114,501 calls spanning the reduced exhaustive ADC domains, exact half ties, invalid and over-unity ratio cases, a 4,096-code monotonic sweep, and 100,000 seeded full-width uint16 tuples.
- Oracle: Python exact Fraction formula with the Q16.16 unity boundary correctly set to 65,536 output units. Both device digests matched: `0xe9e4cbbbc2029a48` and `0x41590240cc907060`.
- Timing: mean 193.023 cycles/call, maximum observed 3,597 cycles at 240 MHz.
- Host suite rerun: 3 passed (4.83 s), including exact tie and invalid-output-preservation cases.
- Validation note: an initial temporary device-check script incorrectly compared a Q16.16 value to the unscaled integer 1 and reported a digest mismatch. A case-by-case check isolated the oracle unit error; the threshold was corrected to 65,536, then the full device run and host suite passed. No production source change was needed.

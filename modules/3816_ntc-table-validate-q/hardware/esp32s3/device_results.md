# ESP32-S3 device results

- Target: ESP32-S3 revision v0.2, USB Serial/JTAG at 240 MHz.
- Build: Arduino ESP32 core 3.3.10, FQBN `esp32:esp32:esp32s3:USBMode=hwcdc`; compile/upload PASS. Sketch image 278,896 bytes (Arduino reports 278,743 bytes / 21%); globals 23,476 bytes, including 255-point scratch storage.
- Device run: 269,895 tables. Coverage includes exhaustive point sequences of lengths 2..4 over all 16 combinations of two small fields, null/short/edge and ordering cases, plus 100,000 seeded valid monotone full-width tables and each table with one adjacent pair swapped.
- Oracle: independent Python adjacent-pair inequalities; both order-sensitive device digests matched: `0x51e58b430dee239a` and `0xfd9ad06e04d9cacd`.
- Timing: mean 104.907 cycles/table; maximum observed 1,368 cycles at 240 MHz. Random device tables had at most 20 points; existing host boundary suite separately tests maximum 255 points.
- Host suite rerun: 2 passed (6.98 s), including the maximum-count boundary, 100,000 valid and 100,000 swapped-invalid cases.

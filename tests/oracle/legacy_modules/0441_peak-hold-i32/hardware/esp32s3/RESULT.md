# ESP32-S3 device result: rm_peak_hold_i32

## Disposition and purpose

`SPECIALIZED`. Retains the largest absolute magnitude of signed int32 waveform samples until the caller resets its state. Category: ADC, vibration, motor-current, and captured-signal diagnostics. It handles `INT32_MIN` exactly, without invoking undefined `abs(INT32_MIN)` behavior.

## Device and build

- ESP32-S3 dongle, revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; standalone sketch and isolated candidate C source.
- esptool verified the flashed image.
- Firmware image: 310,160 bytes flash; 22,184 bytes global/static data. Candidate state is 8 bytes on this target; no heap or globals.

## Tests and outcome

PASS marker: `RMDEVICE|PASS|checks=1065540|longrun=1000000|replay=100000x2`.

The device checked every int16 sample from reset against an oracle that widens to int64 before negation; explicit tests covered `INT32_MIN`, `INT32_MAX`, zero, negative one, decreasing samples, null state, malformed state and state preservation on error. A one-million-sample seeded int32 stream was checked at every update against a separately maintained maximum-absolute-value reference. A 100,000-sample stream was repeated twice and produced the same final peak.

## Runtime and embedded fit

A varied-input update loop averaged 54.27 cycles/sample (0.226 us at 240 MHz), with a 54.23–54.34 cycle observed batch range. The benchmark accumulated a volatile checksum. The operation is constant-time and uses caller-owned state.

Useful for one held full-wave peak during an ADC or sensor capture interval. A signed min/max accumulator is preferable when both signed extrema are needed; a local widened absolute-value/max expression may be smaller for a one-off use. This test confirms the bounded MCU cost and exact endpoint handling; it does not establish interrupt/thread safety. Serialize access or protect shared state.

## Reproduction

Compile and upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. The included sketch prints the PASS marker and benchmark over USB serial at 115200 baud.

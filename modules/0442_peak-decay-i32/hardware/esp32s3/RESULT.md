# ESP32-S3 device result: rm_peak_decay_i32

## Disposition and purpose

`SPECIALIZED`. Tracks the full-wave absolute peak of signed samples, reducing the retained magnitude by a fixed count on every update before comparing the current sample. Category: ADC, vibration, motor-current and telemetry-meter envelope indication. The decay is per call, so applications must scale it to their update rate.

## Device and build

- ESP32-S3 dongle revision v0.2, 240 MHz, USB-Serial/JTAG, COM36.
- Arduino CLI 1.4.1 and ESP32 core 3.3.10; standalone harness with isolated C implementation.
- esptool verified the flash image. Sketch used 310,376 bytes flash and 22,184 bytes global/static data. Candidate state is caller-owned; no heap or global data.

## Device tests

PASS marker: `RMDEVICE|PASS|checks=1235940|longrun=1000000|random=200000|replay=100000x2`.

- 35,937 exhaustive state/sample/decay transitions: prior magnitude 0..32, sample -16..16, decay 0..32.
- Explicit `INT32_MIN`, `INT32_MAX`, zero, `UINT32_MAX` decay, initialization, null state, invalid-state rejection and failure atomicity.
- One million stateful full-width sample/decay updates checked after every transition against a direct independent recurrence using int64 magnitude conversion.
- 200,000 full-width random state/input/decay transitions and repeatability of a seeded 100,000-update sequence.

## Speed and embedded fit

A varied sample and decay loop averaged 60.29 cycles/update (0.251 us at 240 MHz), observed batch range 60.24–60.35 cycles. A volatile rolling checksum kept the work observable.

Useful for a low-cost peak meter whose release is defined as a fixed magnitude decrement per processed update. A time-constant or update-rate-independent decay needs timer-aware/exponential smoothing; #441 is preferable for no decay; a local saturating subtract-and-max is a smaller alternative for a one-off recurrence. The state is not thread-safe without caller synchronization.

## Reproduction

Compile/upload using FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`. USB serial output at 115200 baud includes the PASS marker and timing.

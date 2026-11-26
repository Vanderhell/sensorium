# ESP32-S3 hardware validation

## Target and build

- ESP32-S3 dongle rev v0.2, 240 MHz, USB-Serial/JTAG on COM36; 8 MiB PSRAM detected.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Build and flash passed; esptool verified the application image hash.
- Full test sketch: 310,600 bytes flash (23% of 1,310,720) and 22,184 bytes globals (6% of 327,680), including runtime and harness.

## On-device checks

- PASS 16,320 exhaustive cases: widths 1..8, full scales 1..32 mV, and every valid ADC code.
- PASS 1,000,000 seeded random cases over 1..32 bits, valid code ranges, and full scales through INT32_MAX, compared with an exact uint64 quotient/remainder oracle. Existing host `Fraction` tests provide an independent arbitrary-precision cross-check.
- PASS zero/full-scale endpoints including 32-bit max code and INT32_MAX millivolts; invalid full scale, overrange code, invalid bit widths, null output and failure atomicity.
- A half-way rounding tie is mathematically impossible here: the divisor `2^N-1` is odd, whereas a rational quotient can be exactly `k+1/2` only when its reduced denominator is even. Nearest-integer behavior is instead exercised through exhaustive and randomized remainder cases.
- PASS 500,000 constant-memory deterministic replay cases twice with matching result hashes.
- Final serial marker: `RMDEVICE|PASS|checks=1016320|million_random=1000000|stable_replay=500000`.

## Speed

- 12-bit code to 3300 mV full scale: average 286.43 cycles/call; batch averages ranged 286.41..286.45.
- Ten batches of 100,000 calls at 240 MHz; includes input generation, 64-bit divide/remainder, loop and sink overhead. About 1.19 microseconds per conversion in this harness. Actual ISR/application latency depends on integration and should be measured in context.

## Use and category

Category: ADC engineering units conversion. Useful when firmware needs an integer millivolt estimate from an unsigned unipolar ADC code and a known positive reference. It does not correct reference error, ADC INL/DNL, bipolar coding, or sensor transfer curves. A calibrated sensor lookup such as #283 is more appropriate when the physical sensor is nonlinear.

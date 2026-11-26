# ESP32-S3 device result: rm_ntc_beta_temperature_q

## Disposition and purpose

`SPECIALIZED`; kept isolated from the public API. Category: NTC thermistor temperature conversion. It applies the single-Beta model at a fixed 25 °C reference and returns Celsius in signed Q16.16. This is a resistance-to-temperature model, not a generic or guaranteed-accurate battery/sensor estimate.

## Device and build

ESP32-S3 dongle v0.2 at 240 MHz, COM36. Arduino CLI 1.4.1 / ESP32 core 3.3.10 built the isolated C implementation with target `libm`; esptool verified the uploaded image. Firmware: 312,468 bytes flash, 22,184 bytes global/static data.

## Device tests

PASS: firmware marker `RMDEVICE|DONE|checks=7104|sweep=4096|decimal_vectors=3000|replay_seed=0x771b37a`; host independently compared all 3,000 emitted full-width deterministic vectors against the existing 70-digit Python `Decimal` oracle. Status matched in every case and every valid result was within 2 Q16.16 LSB, consistent with the implementation's documented cross-libm limitation. Device also checked known nominal/subzero/high-temperature points within 2 LSB, invalid zero inputs, invalid reciprocal-temperature domain, null output and output preservation. A 4,096-resistance sweep at `R25=10000`, `Beta=3950` remained monotonically nonincreasing.

## Runtime and embedded fit

100-call groups across five runs averaged 5,075.87 cycles/call (21.15 us) at 240 MHz; range 5,047.35–5,122.84 cycles. Runtime is dominated by double-precision `log` and division. No dynamic allocation or persistent state. Firmware footprint includes the linked math support: 312,468 bytes flash and 22,184 bytes globals/static. This is a meaningful cost for low-rate telemetry and unsuitable for tight loops or small-ROM MCUs without an acceptable math library.

Useful for low-rate temperature reads when a thermistor datasheet specifies Beta and R25 and the application tolerates the Beta model's calibrated range. Not useful when precision is needed across broad temperature/load ranges, or when the target lacks affordable `log`; use Steinhart–Hart parameters or a characterized lookup/interpolation table. Q16.16 output resolution does not imply sensor accuracy.

## Reproduction

Build/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; open COM36 at 115200 baud and compare emitted `NTC|` rows with `oracle/reference.py`.

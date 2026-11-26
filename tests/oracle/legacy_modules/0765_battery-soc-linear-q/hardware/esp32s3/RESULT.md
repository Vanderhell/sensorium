# ESP32-S3 device result: rm_battery_soc_linear_q

## Disposition and purpose

`SPECIALIZED`; retained outside the public API. Category: calibrated battery-voltage telemetry. It maps voltage between caller-provided empty/full millivolt endpoints to a clamped Q16.16 linear fraction, with nearest-even rounding. This is only a linear indicator for a characterized operating condition, not a universal state-of-charge estimator.

## Device and build

ESP32-S3 dongle v0.2 at 240 MHz, COM36. Arduino CLI 1.4.1 / ESP32 core 3.3.10 built the isolated C implementation and sketch; esptool verified the image. Firmware: 310,708 bytes flash and 22,184 bytes global/static data.

## Device tests

PASS: `RMDEVICE|PASS|checks=607504|reduced=8192|random=500000|monotone=98800|replay=50000x2`.

The independent integer-rational oracle performed ties-to-even by comparing twice the remainder with the denominator. Tests covered all 8,192 reduced combinations, endpoint ordering and uint32 boundary combinations, clamping below/above endpoints, invalid endpoint/null-output preservation, 500,000 seeded full-width cases, 98,800 monotonicity probes, and a deterministic 50,000-case replay twice. All outputs remained within `[0,65536]`.

## Runtime and embedded fit

Variable-endpoint full-width calls averaged 167.20 cycles (0.697 us) across five 10,000-call runs, with observed range 165.81–168.16 cycles. It uses 64-bit multiply/divide and remainder for exact rounding. No allocation or state. Firmware used 310,708 bytes flash and 22,184 bytes globals/static.

Useful for a coarse display or telemetry percentage after chemistry-, load-, and temperature-specific calibration. Not useful as a precise/general SOC estimate across chemistries, temperatures, aging, hysteresis, and load; use a characterized OCV curve or coulomb-counting/fuel-gauge method for that. A generic ratio primitive composes the arithmetic, but neither arithmetic method validates the physical model.

## Reproduction

Build/upload with FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`; read USB serial at 115200 baud.

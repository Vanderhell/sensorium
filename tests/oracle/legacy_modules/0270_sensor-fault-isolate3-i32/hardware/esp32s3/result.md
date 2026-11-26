# ESP32-S3 device test: rm_sensor_fault_isolate3_i32

## Target and build

- ESP32-S3 dongle revision v0.2, CPU 240 MHz, USB-Serial/JTAG CDC, COM36
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0; Arduino CLI 1.4.1
- Build and flash: PASS; image 311,032 bytes (23% of 1,310,720 bytes); global RAM 22,192 bytes (6% of 327,680 bytes)
- Whole-image totals include runtime and harness; helper has no retained state.

## Test results

- Eight fixed cases: each of three unique agreeing pairs and omitted index; no pair; overlapping tolerance ambiguity; endpoint readings; zero tolerance; null output.
- 28,561 exhaustive tuples with readings in [-6,6] and tolerance [0,12].
- 2,401 edge-grid tuples from signed endpoint/near-endpoint values and tolerances 0, 1, 2, INT32_MAX-1, INT32_MAX, 2^31, UINT32_MAX.
- 1,000,000 seeded full-width triples matched an independent widened-distance oracle. Cyclic sensor rotation was checked for all cases; invalid/no-unique outcomes preserved the output sentinel.
- Serial result: `RMDEVICE|rm_sensor_fault_isolate3_i32|PASS|known=8|exhaustive=28561|edge=2401|random=1000000|cycles_x100=8249|min_x100=8248|max_x100=8250|cpu_mhz=240|idx=2|sink=495260`

## Timing

Ten batches of 100,000 calls measured 82.48–82.50 cycles per decision (about 344 ns at 240 MHz), including loop and input generation.

## Purpose and category

For three numeric sensor readings, isolate one channel only when exactly one pair's absolute distance is at or below the inclusive tolerance. Category: redundant sensor diagnostics / 3-channel fault isolation. Requires calibrated common units. Ambiguous or no-agreement cases fail closed; this is not proof of physical sensor failure.

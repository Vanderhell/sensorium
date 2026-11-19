# ESP32-S3 device test: rm_sensor_vote_majority_i32

## Target and build

- ESP32-S3 dongle revision v0.2, CPU 240 MHz, USB-Serial/JTAG CDC, COM36
- Arduino-ESP32 core 3.3.10; Xtensa GCC 14.2.0; Arduino CLI 1.4.1
- Build and flash: PASS; image 310,660 bytes (23% of 1,310,720 bytes); global RAM 22,192 bytes (6% of 327,680 bytes)
- Whole-image cost includes framework and harness; voter is stateless.

## Test results

- Eight fixed checks: agreement in each input-pair position, unanimity, `INT32_MIN`/`INT32_MAX`, all-distinct fail-closed behavior without output mutation, null output.
- Exhaustively checked 729 triples over nine category values.
- Checked all 343 triples over `{INT32_MIN, INT32_MIN+1, -1, 0, 1, INT32_MAX-1, INT32_MAX}`.
- 1,000,000 seeded full-width triples matched an independent equality-count oracle.
- Serial result: `RMDEVICE|rm_sensor_vote_majority_i32|PASS|known=8|exhaustive=729|edge=343|random=1000000|cycles_x100=6994|min_x100=6994|max_x100=6995|cpu_mhz=240|out=0|sink=0`

## Timing

Ten 100,000-vote batches measured 69.94–69.95 cycles per vote (about 292 ns at 240 MHz), including loop and input generation.

## Purpose and category

Stateless exact 2-of-3 majority for categorical signed 32-bit codes. Category: redundant discrete sensor voting and diagnostics. Use when channel disagreement should reject the vote. It is not suitable for continuous analog readings, where numeric median/tolerance voting is needed.

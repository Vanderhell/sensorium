# ESP32-S3 device results

- Primitive: `rm_halfbridge_deadtime_u32` (SPECIALIZED), convert requested deadtime ns and timer frequency to timer ticks using ceiling.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,567 bytes flash and 21,436 bytes globals.
- Three runs each checked 30,309 input pairs (90,927 total) against exact Python integer ceiling `ceil(ns*Hz/1e9)`. All values and failure sentinels matched. Each run correctly rejected 8,510 cases whose mathematical result exceeded uint32 range.
- Corpus includes zero/exact/fractional boundaries, values immediately around integral-tick thresholds across timer frequencies, nanosecond and frequency endpoints, common timer frequencies, 20,000 seeded full-width pairs, and 10,000 realistic deadtime/frequency pairs.
- Mean call latency was 1.2547, 1.2568, and 1.2653 us; maximum observed 4,845, 4,742, and 4,705 cycles.
- Arduino/Xtensa compile/upload passed. Existing host evidence: GCC strict+analyzer and Clang with 50,005 exact Fraction cases and boundary/atomic-failure tests. MSVC and ASan/UBSan unavailable.
- Use only for timer configuration where rounding upward is the required safety rule and the resulting tick count is representable. This test does not verify switching waveforms, deadtime safety margins, driver propagation delay, or the power hardware itself. Platform PWM APIs may already provide a better timer-specific conversion.

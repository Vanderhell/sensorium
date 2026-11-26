# ESP32-S3 device results

- Primitive: `rm_sensor_hold_last_valid_i32` (SPECIALIZED), caller-owned state that updates on valid samples and holds the latest value through invalid samples, while distinguishing no initial value.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 278,671 bytes flash and 21,436 bytes globals; state is 8 bytes on this target ABI.
- Three runs each checked 30,008 sequential transitions (90,024 total) against an independent Python state model. Result enum, `has_value`, held state and output sentinel/value matched after every transition. Directed tests covered invalid-before-first-valid, first sample, repeated invalids, replacements, and INT32 endpoints, followed by 30,000 seeded transitions per run.
- Each run also executed 100,000 on-device transitions, with a new valid sample every 97 steps and invalid samples otherwise. All three ended with `has_value=true`, `last_value=-963711898`, matching Python exactly.
- Mean latency was 0.0586–0.0638 us for streamed transitions; max observed 3,573–4,292 cycles (interrupt/scheduling outliers). Long-run mean was 0.0253–0.0254 us/step.
- Arduino/Xtensa compile/upload passed. Existing host evidence records a strict GCC C99 harness with a 1,000,000-step seeded state sequence and an independent reference; four Python model tests passed. MSVC and sanitizers unavailable as documented in the research result.
- Useful for diagnostics or control using the most recent valid scalar sensor reading when freshness is separately enforced. Not useful as a safety-grade stale-data policy by itself: it never expires held data and exposes no age/timeout. Caller must initialize state and avoid state/output overlap.

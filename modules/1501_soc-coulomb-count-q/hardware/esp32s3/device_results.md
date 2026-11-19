# ESP32-S3 device results

- Primitive: `rm_soc_coulomb_count_q` (SPECIALIZED), caller-owned battery state-of-charge coulomb counter with exact residual carry and endpoint saturation.
- Target: ESP32-S3 at 240 MHz, Arduino-ESP32 3.3.10, USB Serial/JTAG. Harness footprint: 279,131 bytes flash and 21,436 bytes globals; candidate state is 16 bytes on this ABI.
- Three runs each checked 30,009 sequential current/duration transitions (90,027 total) against an independent Python integer-rational state oracle. All SOC and residual values matched after every transition. Each run correctly rejected 1,773 invalid current/duration inputs and preserved state atomically.
- Sequences begin at 50% SOC and 50,000 mAh, combining boundaries, realistic signed currents, all permitted dt endpoints, and seeded transitions. The same deterministic sequence is replayed in each run.
- Long-run validation on device: 100,000 steps of +1 mA for 1 ms at 1,000 mAh. Final SOC raw was 3,276,982 (increase of 182 from 3,276,800) with exact residual 160,000,000. Mean long-run step time was 1.0563–1.0566 us.
- Differential-sequence mean latency was 1.6689–1.6867 us; max observed 4,952–7,248 cycles (interrupt/scheduling outliers). Arduino/Xtensa compile/upload passed.
- Existing host evidence: GCC strict C11 and Clang strict, 112,004 exact-rational transitions including 100,000 tiny updates, reversals, clamps, malformed-state and atomicity checks. MSVC and ASan/UBSan unavailable.
- Useful for deterministic low-cost battery charge bookkeeping when nominal capacity and measured current are adequate. It does not estimate capacity fade, voltage/temperature effects, sensor bias, charge efficiency, or battery health. Production use needs calibrated current and a capacity policy; changing capacity requires reinitialization because the residual denominator is capacity-dependent.

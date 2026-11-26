# Performance and memory

No current-revision per-API ESP32-S3 cycles, latency distribution, isolated flash, static RAM or stack measurement is available. These metrics are **NOT MEASURED**. Historical whole-firmware sizes and project-suite markers are not library-only measurements.

Production functions operate on caller-provided values, fixed-size state and tables. Calibration lookup cost depends on table length; table interpolation uses bounded binary search. Hold/filter operations have constant work. No performance guarantee is made without target measurements.

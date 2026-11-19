# ESP32-S3 device validation

## Setup

ESP32-S3 dongle, chip revision v0.2, 240 MHz, USB-Serial/JTAG, Arduino-ESP32 core 3.3.10. Test firmware image: 278,427 B program storage and 21,436 B global RAM.

## Results

Three independent runs of 165,544 calls each (496,632 total) matched the exact integer maximum oracle with zero mismatches. Each run exhaustively covered all 65,536 signed int8 state/sample pairs, eight directed int32 endpoint/null cases, and a 100,000-step seeded full-width state stream. The output of each valid call became the next expected state; it remained nondecreasing and matched the highest sample in the sequence. Null-state calls returned false and preserved state.

| Run seed | Calls | Mismatches | Mean call time | Maximum call cycles |
| --- | ---: | ---: | ---: | ---: |
| 205393 | 165,544 | 0 | 0.114848 us | 4,440 |
| 205394 | 165,544 | 0 | 0.111946 us | 4,335 |
| 205395 | 165,544 | 0 | 0.113178 us | 4,337 |

Timing uses target cycle counts at 240 MHz and excludes batched serial transport. Calibration and the caller's measurement-window reset policy remain external.

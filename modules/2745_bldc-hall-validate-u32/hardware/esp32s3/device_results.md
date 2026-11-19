# ESP32-S3 device results: `rm_bldc_hall_validate_u32`

## Device and method

- ESP32-S3 revision v0.2, Arduino ESP32 core 3.3.10, CPU 240 MHz; USB Serial/JTAG on COM36.
- The isolated predicate is compared with an independent explicit membership oracle for exactly the six codes `{1,2,3,4,5,6}`.
- Each run tests all 256 byte values, directed boundaries including `0`, `7`, `8`, bit 31 and `UINT32_MAX`, plus 100,000 seeded full-width uint32 values.

## Results

| Run | Cases | Mismatches | Mean call time | Maximum observed cycles |
|---:|---:|---:|---:|---:|
| 1 | 100,266 | 0 | 0.00636 µs | 3,347 |
| 2 | 100,266 | 0 | 0.00641 µs | 3,345 |
| 3 | 100,266 | 0 | 0.00574 µs | 3,346 |
| Total | 300,798 | 0 | — | — |

Only six valid codes returned true; all malformed upper-bit encodings and `000`/`111` returned false. Maximum observations include interrupts and are not WCET guarantees.

## Footprint

Complete Arduino serial harness: 278,339 bytes flash and 21,436 bytes global RAM, including runtime and USB serial support. Candidate host object text was measured at 112 bytes; harness flash is not candidate-only cost.

## Purpose and category

Category: BLDC Hall sensor input validation. Rejects illegal three-bit combinations and upper-bit contamination before lookup/control code consumes a conventional Hall code.

## Limitations

It does not validate legal sector transitions, debounce/noise, wiring order, direction, or stuck sensors that produce a valid code. Custom Hall mappings need a custom validator. Device trials exhaust the byte projection but sample full uint32 values; timing is not WCET.

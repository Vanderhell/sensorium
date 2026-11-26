# ESP32-S3 hardware validation

## Target and build

- ESP32-S3 dongle rev v0.2, 240 MHz, USB-Serial/JTAG on COM36; 8 MiB PSRAM detected.
- Arduino CLI 1.4.1, ESP32 core 3.3.10; FQBN `esp32:esp32:esp32s3:USBMode=hwcdc,CDCOnBoot=cdc,UploadSpeed=921600`.
- Compile and flash passed; esptool verified the application hash.
- Full sketch footprint: 310,240 bytes flash (23% of 1,310,720), globals 22,184 bytes (6% of 327,680), including runtime and harness.

## On-device checks

- PASS exhaustive all 256×256×256 combinations of 8-bit current, target and max-step values: 16,777,216 cases against a widened-distance oracle.
- PASS full-width boundary witnesses around zero, UINT32_MAX, exact endpoint reach, one-short reach, equal target and zero step.
- PASS 1,000,000 seeded full-width random triples; checks output equals oracle and remains between current and target without overshoot.
- PASS a 1,000,000-update ramp toward UINT32_MAX with variable steps 1..65,536; the result remained monotone and bounded and reached the target.
- PASS 500,000 constant-memory deterministic replay updates, matching rolling hashes.
- Final serial marker: `RMDEVICE|PASS|checks=17777223|million_random=1000000|million_longrun=1000000|stable_replay=500000`.

## Speed

- Average 89.11 cycles/call; batch averages 89.09..89.12.
- Ten 100,000-call batches at 240 MHz; timing includes xorshift argument generation, loop and volatile sink. About 0.371 microseconds/call in this harness. The primitive itself performs only bounded integer comparisons/subtractions/additions; actual DAC scheduling and peripheral write time are not included.

## Use and category

Category: actuator/DAC slew limiting. Useful when a caller-scheduled control loop must limit each unsigned DAC code change and guarantee no target overshoot. It does not schedule updates, write hardware, or set a physical slew rate; the caller must supply a meaningful step per update. A DAC with hardware ramping or a signed control output needs its corresponding peripheral/contract instead.

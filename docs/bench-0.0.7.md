# Bench prototype · firmware 0.0.7

[Electrical drawing](../hardware/schematics/Nely-0.0.2.svg) · [Resistor connections](../hardware/wiring/Nely-0.0.2.csv) · [CN1](pinout.md)

The 30-pin ESP32 DevKit V1 uses USB power. The LCD uses the external 5 V rail. Join grounds including CN1.2 and CN1.18. Keep the two 3.3 V sources separate. Do not drive an unpowered module.

![Parallel bus, reset and LCD bias](../hardware/schematics/Nely-0.0.2.svg)

## Changes from the first drawing

- Replace the old V0-to-ground network. Connect PR1 A to ground, W to CN1.4 and B through R2 (10 kΩ) to CN1.20. PR1 is a 100 kΩ W104. Remove the old wiper strap. Start at the ground end.
- CN1.20 measured −14.2 V unloaded. Never connect VEE directly to V0 or to a GPIO. Readable output was reported near −12.4 V at V0. At an earlier VDD of 4.86 V that would give 17.26 V differential. The two readings were taken at different times. The base drawing lists 18 V absolute maximum. Check VDD minus V0 directly across pins 3 and 4 and constrain the full adjustment range before PCB release.
- Remove the direct +5 V tie on /RD. D4 drives CN1.6 via 1 kΩ. The 10 kΩ pull-up goes from CN1.6 to ESP 3V3. /WR, /CE and C/D each use two 2 kΩ resistors in parallel.
- D22 drives the external NPN through 1 kΩ with 100 kΩ from base to ground. HIGH asserts reset. The LCD module has a separate onboard Q1.
- Each DB line has 5.07 kΩ series resistance and a 10 kΩ pull-down at the ESP end. A measured value is recorded here, not a component tolerance specification.

## Bench evidence

| Check | Observation |
|---|---|
| DB0–DB7 static writes at CN1 | 3.2 V HIGH, 0 V LOW |
| /RD HIGH, LOW, idle | 3.25 V, 0.30 V, 3.25 V |
| STA0, STA1 and STA5 at ESP | 3.04 V each during static read |
| Status after reset | 20/20 ready, 0x23 and 0xA3 |
| RAM 0x0300–0x030F | 16/16 matched, final status 0x2B |
| Visual checks | User confirmed graphics and text after contrast adjustment |

Test bytes in address order: `00 FF AA 55 01 02 04 08 10 20 40 80 0F F0 33 CC`. This checks a small address range. It does not validate the full SRAM or timing margins.

## Before PCB layout

Confirm the actual LED feed and current limit, the connector orientation, board spacing and polarity of Q1. Verify the reset pull-up, startup sequencing and contrast extremes. The module drawing specifies VIH ≥ 0.7 VDD. At 5 V the measured 3.2 V write level falls below 3.5 V. Qualify a bidirectional translator or equivalent circuit before production. Verify the correct stride with a geometry test and check stability over repeated cold starts.

[Base module drawing](https://www.actron.de/wp-content/uploads/G2401281A.pdf) · [Toshiba T6963C](https://crystage.com/pdf2/Toshiba/T6963C.pdf)

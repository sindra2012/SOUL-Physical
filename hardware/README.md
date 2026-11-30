# Hardware Register

This is the source of truth for SOUL Physical wiring and physical revisions. No pin map is approved yet.

| Component | Candidate identification | Status |
|---|---|---|
| MCU | ESP32-S3-N8R2 | Exact board revision/pin labels to inspect |
| Display | 2.4-inch SPI ST7789 landscape | Variant, resolution, pinout, voltage, color order TBD |
| Touch | TTP223 | Supply and output logic level TBD |
| RTC | DS3231 | Interface, supply, bus sharing TBD |
| Storage | microSD / display SD slot | Confirm whether integrated or separate |
| Audio | DFPlayer-compatible module | Exact model, supply, serial interface TBD |
| Speaker | Existing small speaker | Impedance and power rating TBD |
| Buzzer | Existing buzzer | Active/passive and drive requirements TBD |
| Amplifier | Existing module | **Unidentified; do not connect until inspected** |
| Temporary audio | Phone/headset | Platform, permissions, bridge TBD |

## Wiring approval checklist
For every connection record module/model/revision, pin label and direction, supply/current, logic voltage/tolerance, pull-ups, bus/address/CS constraints, grounding, and evidence (datasheet, schematic, or measurement).

Do not infer signals from wire colors. Do not connect an unknown amplifier or audio output to the ESP32 before confirming its topology.

## Required records
- `pin-map.md`: verified GPIO map with direction, voltage, and evidence.
- `power-budget.md`: rails, peak current, regulator capacity, brownout margin.
- `modules/`: module photographs and identification notes.
- `schematics/`: reviewed wiring diagrams.

Until verified records exist, firmware must not hard-code assumed GPIO assignments.
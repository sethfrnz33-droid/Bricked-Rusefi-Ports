# N54 R24 — wideband IC candidate and photographed logic devices

**R28 provenance correction:** the cover of the referenced Dimsport MSD81 PDF explicitly identifies MSD81.2, N43, 5WK93727 / 7595179 Index 04; the internal photographs are therefore comparator evidence only, not confirmed N54 MSD81 photographs. The MSD80 document cover identifies 5WK93614 / 7573863 Index 01, not the selected 5WK93642 Index 02 donor. Within-document association is plausible but not independently proven. See [R28 source audit](N54-PHOTO-PROVENANCE-R28.md).

2026-12-10 local. Parallel firmware research head remains 8a342de27f9fa16f0485af7113d3ef5126874c43; no new static-analysis revision since R25. This pass focuses on independent component evidence.

## Wideband candidate

[Bimmerprofs, Tests of chemical efficiency](https://bimmerprofs.com/tests-chemical-efficiency/) explicitly names Bosch CJ120 in the MSV/MSD family, in the context of N43/N53. Its [related technical article](https://bimmerprofs.com/greetings-chip-tuners-part-2/) discusses CJ120/CJ125 and TC1796. These are not independent sources and neither provides a labeled N54 PCB or revision-specific BOM. CJ120 is therefore a family-supported N54 candidate, not an identified N54 component. CJ125 remains an alternative reference only.

Bosch [2011 semiconductor catalogue](https://datasheet.octopart.com/0273142006-Bosch-datasheet-12529686.pdf#page=24), printed page 24, and [2005 product overview](https://tvsat.com.pl/PDF/B/BOSCH_2.pdf#page=8), printed page 8, were visually inspected. CJ120 is a wideband interface in SOIC24 (wide body in 2011 catalogue), with SPI, analog measurement and diagnostic functions. CJ125 is a related SPI interface offered in multiple packages. Package and interface evidence does not identify any fitted device or CS assignment.

## Photographic component observations

[MSD81 board reference, page 5](https://ecu.design/files/ecu_pinout/siemens_msd81_irom_tc1796_ssm_bmw.pdf#page=5), visually inspected:
- Two adjacent 20-lead packages immediately left of TC1796 appear marked AHCT244. [Nexperia documentation](https://www.nexperia.com/products/analog-logic-ics/logic/buffers-inverters-transceivers/buffers/serie/74ahc244-74ahct244) independently establishes the 74AHCT244 device family as an octal three-state buffer/line driver. Fitted suffix and exact signal roles unknown.
- Two packages along the right edge of the cropped board appear marked ATIC71 B1; the lower one is partially cropped. [Repair component supplier](https://www.autoecupart.net/products/atic71b1-atic71-b1-tsop24-chip-original-new-engine-computer-ignition-driver-ic-component) labels this an ignition driver, but no primary datasheet or PCB trace was located. Function is a supplier-reported candidate, not verified.
- No reliably legible CJ120 or CJ125 marking on this image or the [MSD80 page 5 image](https://ecu.design/files/ecu_pinout/siemens_msd80_irom_tc1796_ssm_bmw.pdf#page=5), also inspected. Images do not cover all board surfaces. Absence of a readable marking is not evidence of absence.

## Status

New component candidate ledger is separate from the verified electrical net ledger. The wideband logical endpoint and candidate CS4/CS5 relationship remain unassigned; neither buffer nor ATIC71 device is tied to a specific MCU pin. Existing 31 unique MCU candidate balls and zero verified physical nets unchanged. No new full schematic, firmware build, or physical test. No proprietary drawing or firmware bytes copied.
# N54 R14 — communication and motor-driver component inspection

**R28 provenance correction:** the cover of the referenced Dimsport MSD81 PDF explicitly identifies MSD81.2, N43, 5WK93727 / 7595179 Index 04; the internal photographs are therefore comparator evidence only, not confirmed N54 MSD81 photographs. The MSD80 document cover identifies 5WK93614 / 7573863 Index 01, not the selected 5WK93642 Index 02 donor. Within-document association is plausible but not independently proven. See [R28 source audit](N54-PHOTO-PROVENANCE-R28.md).

Date: 2026-12-10 local. Re-examined the enlarged component photographs on pages 3 and 5 of both previously located Dimsport documents, rather than assuming parts from related ECU models. No matching external donor label or complete PCB schematic obtained.

## Photographic observations

- [MSD81 reference, page 5](https://ecu.design/files/ecu_pinout/siemens_msd81_irom_tc1796_ssm_bmw.pdf#page=5): two distinct NXP SO8 packages below the CPU appear to read TJA1050 (one lower-left and one lower-center, viewed in the document's orientation). Treat as photo-based identifications pending macro photography or physical confirmation. The photograph does not establish which external bus, CAN node or intermediate logic connects to either.
- [MSD81 reference, page 3](https://ecu.design/files/ecu_pinout/siemens_msd81_irom_tc1796_ssm_bmw.pdf#page=3): two left-edge Infineon packages read TLE7209-2R. This strengthens R4's tentative identification.
- [MSD80 reference, pages 3 and 5](https://ecu.design/files/ecu_pinout/siemens_msd80_irom_tc1796_ssm_bmw.pdf#page=5): two left-edge packages appear to carry TLE7209-family markings, including the more legible lower device. Exact suffix for both needs a better image. No reliable secondary MCU marking obtained.

These are separate reference boards, not a verified matching N54 donor pair. No device assignments transferred between boards.

## Manufacturer pin definitions and passive verification ledger

[NXP TJA1050 datasheet](https://www.nxp.com/docs/en/data-sheet/TJA1050.pdf), page 3, figure 2, visually inspected: TXD 1, RXD 4, CANL 6, CANH 7, mode-select 8. The manufacturer's product page confirms this is a high-speed CAN transceiver. These are component pin definitions, not physical ECU connections.

[Infineon TLE7209-2R datasheet](https://www.infineon.com/assets/row/public/documents/10/49/infineon-tle7209-2r-ds-en.pdf), pages 2–3 visually inspected, establishes that the device has direct logic control inputs and selectable SPI or status-flag diagnostics. It does not establish that SPI is enabled in either photographed ECU. The actuator destinations are unknown. Do not derive active output-control firmware from photographs.

The accompanying CSV records individual CAN component pin endpoints for future unpowered continuity corroboration. All MCU pins, connector assignments and verified net flags remain unknown. The motor-driver observations are recorded separately in the same ledger without speculative control routing. No live output tests, changes to board firmware or production build.

## Search outcome

Multilingual schematic searches returned service wiring and repair guides already known, not a full N54 internal drawing. [E90Post repair thread page 15](https://www.e90post.com/forums/showthread.php?page=15&t=734162) supplies additional owner-reported IRF644B-family component references, but exact fitted surface-mount package and original BOM not established. No new physical net verified. Next useful evidence: labeled donor images with readable markings and passive continuity from both CAN transceivers to the connector and candidate CPU routes.

# N54 R12 — cross-board device evidence and independent interface corroboration

Date: 2026-12-10 local. No full PCB schematic or new physical MCU net recovered.

## N54-specific evidence

BMW service bulletin [SIB 12 10 11](https://bmwrepairguide.com/sib/121011.pdf), dated 2011-05-01, page 1 visually inspected, explicitly identifies both MSD80 and MSD81 and two knock-sensor signal faults (2E68 and 2E69). This corroborates both sensor channels, not their IC or SPI selection. The bulletin also lists MSD87 for N54 F01/F02; this is an additional gasoline comparison board, not equivalent wiring.

BMW training document [Engine Electronics IPOs](https://www.e90post.com/forums/attachment.php?attachmentid=1584173&d=1488748009), printed page 31 visually inspected, identifies MSD81 N54 vehicle interface diagram SSP-BSB-T6109019. PT-CAN, PT-CAN2, LIN and FlexRay appear in the vehicle diagram; do not equate all buses shown with directly populated ECU transceivers. The diagram is not a PCB schematic, and its precise chassis and board applicability need independent confirmation. No new pin assignments derived from it.

## Related gasoline ECU component identification

[Automotive module repair manual](https://www.scribd.com/document/967886365/ECU-Repair-Manual-23-10-4), MSD85.1 section (listed at p.228), reports the following components for a BMW X5/X6 direct-injection ECU. HTML text inspected; original component photograph and exact donor label not independently verified. Entries are comparator-only, not an N54 BOM.

| Reported part | Reported function | Quantity reported |
|---|---|---|
| SAK-TC1796-256F150E | Processor | 1 |
| ATIC94D1 | Injector interface | 2 |
| TLE7209-2R | Motor driver | 2 |
| TJA1020T | LIN transceiver | 2 |
| V503GS | Ignition switch marking | Unspecified |
| 4251D | Regulator marking | Unspecified |
| 30660 | Transceiver marking | Unspecified |

[NXP TJA1020 documentation](https://www.nxp.com/products/TJA1020) independently identifies its LIN function. Prior N54 R4 photo suggested TLE7209-2R on MSD81, but the MSD85.1 list is not independent confirmation on MSD81. No inferred manufacturer or full orderable part number for abbreviated markings. No automatic transfer of any part or pin to N54.

## Parallel analysis reconciliation

Reviewed internal R13/R14 static research receipts at 8086003745f99522dcd30c786c803cabe3f0b1dd. They report data-dependent SSC1 selection and configuration descriptors, with actual contents and pin mux still unresolved. Underlying files not reopened or executed this pass. No physical chip select or destination ASIC established. Keep existing N54 pin and peripheral ledgers unchanged.

## Next gate

Obtain actual readable N54 component markings, exact donor identity and passive connectivity evidence. No build or hardware validation performed; no new board configuration. MSD85.1 is recorded separately as a research comparator, not a promoted build target.

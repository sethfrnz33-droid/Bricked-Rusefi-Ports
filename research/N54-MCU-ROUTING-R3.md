# N54 MCU routing research — R3

2026-12-10. Scope: original Siemens MSD80 and Continental MSD81 N54 hardware, independent board revisions. No complete internal PCB schematic located. No MCU-to-board net verified during this pass.

## New board-level findings

[Bimmerprofs MSD80 repair](https://bimmerprofs.com/30ba30bb-repair-msd80/) identifies a secondary peripheral MCU, gate-driver ICs, ignition switches on the main board and the high-side injector circuitry on the lower board. It reports ignition IGBT marking ISL9V5036S3ST. These observations are from the repair reference, not inspection of a verified N54 donor; no secondary MCU part number or communications interface is established.

[MSD81 repair](https://bimmerprofs.com/msd81-defect/) documents a different physical partition: injector stages on the smallest PCB, ignition stages on the larger central PCB. Do not infer identical MCU wiring. [Injector management article](https://bimmerprofs.com/management-of-injectors/) provides a functional topology reference for N43/N53; its applicability to each N54 hardware revision is not established.

[DS Auto Electronics](https://www.dsautoelectronics.com.au/catalogue/ecu.php?id=21) states they reverse-engineered the injector circuit but do not publish the schematic. This is a possible direct inquiry for a legally shareable drawing, not evidence that one has been obtained.

## Connector endpoints and CPU candidates

[Fekzen N54 connector reference](https://www.fekzen.se/standalone/) identifies representative Siemens part numbers 5WK93642, 5WK93724 and 5WK93748 and external signal endpoints. Its N43 section is distinct and must not be substituted. [BimmerTuningTools](https://www.bimmertuningtools.com/pinouts/msd80/) corroborates CAN availability; earlier research corroborated crank and intake cam independently. All internal routing remains unknown.

[Infineon TC1796 BE data sheet](https://www.infineon.com/assets/row/public/documents/10/49/infineon-sak-tc1796-256f150e-be-datasheet-en.pdf), printed page 23, Table 2, visually checked: four CAN node pairs and SSC1 signals. These are silicon capabilities only, not assignments on either ECU. Confirm actual MCU package/stepping before using ball coordinates.

| Peripheral candidate | RX or input | TX or output | PCB connection |
| --- | --- | --- | --- |
| CAN0 | P6.8 F4 | P6.9 E4 | Unknown |
| CAN1 | P6.10 F2 | P6.11 E2 | Unknown |
| CAN2 | P6.12 E1 | P6.13 G2 | Unknown |
| CAN3 | P6.14 F1 | P6.15 G1 | Unknown |
| SSC1 | P6.5 G4 | P6.4 F3 | Unknown |

SSC1 clock P6.6/E3; select input P6.7/G3. Actual interface between main and secondary MCU is unknown. No assumption of SSC1 usage.

## Evidence plan

Independent board records in the CSV below preserve external endpoints and explicitly blank all unverified MCU mappings. Acquire identifiable photographs or an authorized original net-level schematic for each revision, and use unpowered continuity inspection to corroborate the transceiver and signal-conditioning paths. Do not operate physical outputs or assume engine control readiness. No firmware or board configuration changed.

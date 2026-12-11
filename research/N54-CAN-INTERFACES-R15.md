# N54 R15 — MSD81.0 CAN interface and variant evidence

**R28 provenance correction:** the cover of the referenced Dimsport MSD81 PDF explicitly identifies MSD81.2, N43, 5WK93727 / 7595179 Index 04; the internal photographs are therefore comparator evidence only, not confirmed N54 MSD81 photographs. The MSD80 document cover identifies 5WK93614 / 7573863 Index 01, not the selected 5WK93642 Index 02 donor. Within-document association is plausible but not independently proven. See [R28 source audit](N54-PHOTO-PROVENANCE-R28.md).

Date: 2026-12-10 local. New revision-specific connector evidence; no complete PCB schematic or physical MCU net established.

## Three documented CAN interface labels

The [Russian N54 Z4 E89 service-data mirror](https://diagnostdata.ru/bmw/z4/e89-2009-2013/remont/testirovanie-i-diagnostika-sistemy-upravleniia-dvigatelem/samodiagnostika-teoriia-i-rabota-n54/other/), section 1.15, contains an MSD81.0 signal table with BMW and SVDO signal nomenclature. The [English 2010 335i table search index](https://lemon-manuals.la/BMW/2010/335i%204D%20Sedan%2C%20Automatic/Repair%20and%20Diagnosis%20%28Single%20Page%29/Engine%20Performance/System/Self%20Diagnosis%20-%20Theory%20%26%20Operation%20%28N54%29/1.15%20Listing%20of%20all%20ECM%20Input%20and%20Output%20Signals/) corroborates both newly identified high-line labels, but direct page retrieval failed. Both may derive from the same original service table.

| Interface | High connector | Low connector |
|---|---|---|
| PT-CAN | X60001:14 | X60001:1 |
| Local CAN | X60005:22 | X60005:44 |
| Application CAN | X60007:16 | X60007:20 (optional) |

These are listed platform connector assignments, not proof of fitted transceivers or board net continuity. Module numbers in the source table are interpreted as X6000n following the established connector naming convention. No use of optional ports is assumed.

## Critical variant distinction

The [generic E87/E90 WDS table](https://wds.psjr.org/en/e87/zinfo/E90_PA6000A.htm) instead marks both local CAN positions unused and assigns the application CAN positions to injector/valvetronic functions. That table contains DISA and eccentric-shaft sensor entries and is not a valid interchangeable N54 pinout. This is a concrete reason not to apply generic BMW connector tables to a specific board. The [N54 harness reference](https://support.motivmotorsport.com/index.php/N54_MHD%2B_CANbus_Wiring) confirms the PT-CAN high connector position; [BimmerTuningTools](https://www.bimmertuningtools.com/pinouts/msd80/) confirms the two PT-CAN positions on MSD80/MSD81.

R14 identified two apparent TJA1050 packages on the photographed MSD81 reference. The three named interfaces in this service table do not establish which two are populated, whether additional transceivers are present, which CAN nodes are used, or whether the photograph matches the E89 revision. Keep each possibility unassigned. Do not connect or drive undocumented optional connector positions.

Separate six-endpoint CSV created, leaving the existing physical MCU ledger unchanged. No new board firmware, active testing or build promotion. Next acceptance gate is exact donor identity and passive continuity between confirmed transceiver endpoints and connector/MCU nodes.

# N54 MCU revision and donor identification — R5

**R28 provenance correction:** the cover of the referenced Dimsport MSD81 PDF explicitly identifies MSD81.2, N43, 5WK93727 / 7595179 Index 04; the internal photographs are therefore comparator evidence only, not confirmed N54 MSD81 photographs. The MSD80 document cover identifies 5WK93614 / 7573863 Index 01, not the selected 5WK93642 Index 02 donor. Within-document association is plausible but not independently proven. See [R28 source audit](N54-PHOTO-PROVENANCE-R28.md).

2026-12-10 local. No complete schematic, recovered original BGA tracing image or new internal MCU net confirmed.

## Primary silicon documentation

Infineon's [BC errata v2.2](https://www.infineon.com/assets/row/public/documents/10/52/tc1796-bc-errata-sheet-v2-2-02131a.pdf), printed p1, identifies the BGA416 package and explicitly specifies the April 2008 TC1796 datasheet, July 2007 user manual, April 2008 addendum and January 2008 TriCore architecture manual. The [April 2008 datasheet](https://www.infineon.com/assets/row/public/documents/10/49/infineon-sak-tc1796-256f150e-be-ds-en.pdf) is therefore relevant to the photographed BC device, not just BE. The datasheet p78 notes that VDDOSC/VSSOSC have no external bond in BC/BD. Table 9 p80 differentiates RTID values: BC 0x0100, BD 0x0101, BE 0x0300; GPTA/LTCA identification revisions are common across BC/BD/BE. The silicon identification table does not establish the board revision, oscillator frequency or wiring.

BC errata p146 identifies unreliable MultiCAN hardware timestamps; the [BE errata v1.3](https://www.infineon.com/assets/row/public/documents/10/52/tc1796-be-errata-sheet-v1-3-02104a.pdf) also lists the same issue on p132. This is a shared driver requirement, not a BC-only distinction. Full peripheral errata comparison and implementation tests remain open.

## Candidate donor records

| Board | Reported identifiers | Application evidence | PCB link |
| --- | --- | --- | --- |
| MSD80 | BMW 7583332 / Siemens 5WK93642 | N54 E9x 335i, 2007–2008 | No matching labeled internal photo yet |
| MSD81 | BMW 12 14 7 586 934 | E60/E61 N54 parts catalogue | No matching labeled internal photo yet |
| MSD80 photo reference | 5WK93614 on document cover | Exact N54 donor correspondence unverified | R4 photo document |
| MSD81 photo reference | TC1796 BC on package | Exact donor correspondence unverified | R4 photo document |

Sources: [Westperformance](https://westperformance.de/teil/956), [Injectronics](https://injectronics.com.au/products/msd80rep), [BMW parts catalogue mirror](https://bmwfans.info/parts-catalog/E60N/USA/535xi-N54/L-N/apr2008/browse/engine_electrical_system/base_control_unit_dme_msd81), [MSD80 reference PDF](https://ecu.design/files/ecu_pinout/siemens_msd80_irom_tc1796_ssm_bmw.pdf). Repair listings and catalogue mirrors are not independent PCB revision verification. Do not merge photos from different part numbers.

The original R4 image names and multilingual schematic searches produced no new accessible internal drawing. Next gate is labeled high-resolution photos of the exact donor or an authorized net-level schematic. No board definitions or firmware behavior changed.

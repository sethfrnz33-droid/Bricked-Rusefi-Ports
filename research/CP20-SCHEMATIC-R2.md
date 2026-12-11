# R2 — second internal schematic acquisition: Bosch EDC17CP20

Date: 2026-12-10 local. Highest-priority second-board candidate, not a validated board or acquired schematic.

## Exact documentation identified

Several public archive inventories reproduce the same CP20 directory and name these documents:

- `STR_0281Y03CN4_01_EDC17CP20-1.1_HW12_Schaltbild.pdf` — internal drawing candidate for HW12.
- `EDC17CP20_Bestuckplots.pdf` — component placement plots.
- `Pinbellegung_HW11.pdf` — HW11 pin assignment (do not apply automatically to HW12).
- `Y462U04910_Pinliste_EDC17CP20.pdf` — pin list.
- `TKU_EA-Beschreibung_EDC17CP20-1 1_HW12.pdf` — hardware description.

Inventory sources: [Scribd](https://www.scribd.com/document/546557686/archivetempdiagrams-autodtc), [Data-EXE](https://data-exe.com/ja/products/ecu-data-everything-about-cars-ecu-pinouts-connection-schematic-diagrams-circuit-diagrams-repair-manuals), [Motorcarsoft](https://www.motorcarsoft.com/viewtopic.php?t=12766). These appear to reproduce a common inventory, not independent inspections of the PDF.

Commercial acquisition lead: [AUTODTC Bosch circuit diagram collection](https://autodtc.net/ecu-item/database/ecu-circuit-diagram/) lists EUR 99 and CP20 coverage, but explicitly warns it does not contain wiring diagrams for every listed model. [OBD2 Technology](https://obd2technology.com/product/bosch-ecu-pcb-schematic-package-edc15-edc16-edc17-me7-med7-full-collection/) advertises CP20 PCB-level coverage. Neither archive was purchased or inspected; confirm rights, exact filenames, page count and availability with the supplier before payment.

## Independent hardware evidence

[Amarok CP20 repair reference](https://es.scribd.com/document/827422362/00-Edc17cp20-Amarok) identifies Bosch 0 281 016 272 / VW 03L 907 309 K, TC1796, and describes board component views for both sides (figures 3 and 4). It identifies markings 40076 for power supply and 30577 for injection control. These are reported component markings, not validated datasheets or MCU net assignments. The reference does not establish that the donor is HW12. No internal drawing sheets were acquired or visually inspected. [Brazilian CP20/C54 repair dossier](https://saberdaeletronica.com.br/fichas/ecu-bosch-edc17cp20-c54-vw-amarok-20-tdi/) is an additional repair lead, not full schematic evidence.

## Other candidates checked

- [MED17.5.1/.2/.5 repair dossier](https://saberdaeletronica.com.br/fichas/ecu-bosch-med175-vw-14-20-tsi-jetta-tiguan/) explicitly describes block diagrams and measurements, not a full net-level schematic.
- [MSD80/MSD81 repair provider](https://www.dsautoelectronics.com.au/catalogue/ecu.php?id=21) reports reverse engineering of the injector circuit; does not publish its internal schematic.
- [Simos 8.5 public research](https://github.com/oscarmcnulty/vag-ecu-re) identifies TC1796 and describes an independently developed analysis framework. It is a candidate missing from the original inventory; verify exact variants before changing catalog totals. No full internal schematic established.
- Generic EDC17 Russian PDF is described as vehicle wiring, not a verified PCB schematic; screenshot retrieval failed.

## Next acceptance gates

Obtain an authorized copy of the actual HW12 drawing and placement plots, check title block/revision and sheet index, verify coverage of processor, power, sensor, communications and output interfaces, then compare to a matching physical donor. Acquire authorized matching firmware reference and record provenance and hash. No board mapping copied from CP14; no firmware build or hardware validation performed.

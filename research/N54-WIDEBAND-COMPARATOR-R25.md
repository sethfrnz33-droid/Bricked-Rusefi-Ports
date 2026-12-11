# N54 R25 — independent Siemens wideband comparator and paired configuration evidence

Date: 2026-12-10 local. Reviewed parallel static-analysis R26 at aa1e5feb0842117d7a4dccb33e22cd4e45551c9e. No underlying ROM bytes reopened or executed here.

## Independent comparator

[MS4X Siemens MS45 component inventory](https://ms4x.net/index.php?title=Siemens_MS45_PCB_Components) independently reports a Bosch CJ120 on the older Siemens MS45.1 and identifies ATIC39S2 as the lambda heater output stage. It also distinguishes the optional local CAN and wideband hardware population between MS45 and MS45.1. This is a useful example of why a common ECU family or connector does not establish identical fitted circuitry. Search-index text was accessible; direct full-page retrieval failed and board photographs were not independently inspected. Neither component is thereby established on N54. [CJ120 product information listing](https://www.ms4x.net/index.php?title=File%3ACJ120_Product_Info.pdf) is an additional documentation lead; the linked file could not be retrieved in this pass.

[MS4X MSV70 overview](https://www.ms4x.net/wiki/Siemens_MSV70) describes that ECU as derived from MS45.1, and [BMW platform comparison recorded in R8](N54-FIRMWARE-GPIO-R8.md) identifies MSV70 as predecessor context for MSV80/MSD80. This is a lineage clue only, not a validated electrical equivalence. [MS4X definitions](https://www.ms4x.net/wiki/Definition_Files) lists two MSV80 software definitions (9QKMD24S and 9QKMH53S, both with 2048 KiB full-image definitions). These are definition files, not verified firmware backups or N54 hardware evidence.

## Paired firmware structure

The reviewed R26 receipt reports two separate per-instance structure strides (20 and 48 bytes), and a conditional association between an engineering configuration header and the previously matched paired SSC0 records. The proposed header still depends on an unverified base register value. No symbol association, runtime dispatch or ASIC name is established. This strengthens the software-side pairing without resolving the wideband hypothesis. Do not transfer MS45.1 circuit design or engineering firmware selections into a production N54 board configuration.

Existing 31 candidate balls, 19 production-supported candidates and zero verified physical nets remain unchanged. No complete N54 schematic, new firmware acquisition or hardware test. The next acceptance gate remains a labeled N54 component photograph or independently verified symbol/physical route.

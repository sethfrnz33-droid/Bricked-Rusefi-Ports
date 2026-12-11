# ECU evidence acquisition — R1

Date: 2026-12-10. All 182 existing catalog rows now have an evidence-acquisition record, prioritizing 41 model labels with a reported TC1796 variant. This is a first cross-catalog screening pass, not individual exhaustive research of all rows.

- 39 ECU labels have an internal schematic or repair-document lead (includes mixed collections and commercial claims, not confirmed complete schematics).
- 7 have a board/repair-reference lead.
- 93 have a model-listed firmware lead; no new binary was acquired or validated.
- 107 have at least one model-level lead in those categories; remaining rows require dedicated searches. Counts overlap.

## Research priority update

Retain all existing evidence. New target research prioritizes gasoline ECUs; CP14 remains the active diesel development target in the same repository. CP20 and other additional diesel candidates are deferred. Historical R1/R2 findings below remain unchanged.

## N54 R30 follow-up

[Paired GPIO static linkage and named wideband evidence](N54-PAIRED-LINKAGE-R30.md) — two existing GPIO associations strengthened; engineering A2L explicitly names CJ120 in a diagnostic description per reviewed static receipt. Production IC identity and physical routes remain unverified.

## N54 R29 follow-up

[Paired GPIO candidate reconciliation](N54-PAIRED-GPIO-R29.md) — four associated GPIO candidates, three new unique balls; 34 total, 21 production-supported, 16 engineering-supported, zero physical routes.

## N54 R28 follow-up

[Photo provenance correction](N54-PHOTO-PROVENANCE-R28.md) — MSD81 PDF cover is explicitly MSD81.2 N43 Index 04, not verified N54 MSD81; MSD80 cover is Index 01. Component ledgers corrected and historical source warnings inserted.

## N54 R27 follow-up

[Donor application and image qualification](N54-DONOR-QUALIFICATION-R27.md) — exact donor part reported for both N53/N54, catalogue dates corroborated, and three different reported image sizes distinguished. No physical routing promoted.

## N54 R26 follow-up

[Wideband application circuit and I8A0S donor qualification](N54-DONOR-CIRCUIT-R26.md) — actual Bosch CJ120/CJ125 reference diagram retrieved; two commercial I8A0S-family listings associate software with 5WK93642, and a repair record identifies Index 02. No N54 PCB net confirmed.

## N54 R25 follow-up

[Siemens wideband comparator and paired configuration evidence](N54-WIDEBAND-COMPARATOR-R25.md) — independent MS45.1 component inventory corroborates CJ120 in a predecessor Siemens platform; prior static analysis reports paired configuration and state structures. N54 fitted part and PCB routing remain unverified.

## N54 R24 follow-up

[Wideband IC and photographed logic candidates](N54-COMPONENT-CANDIDATES-R24.md) · [Candidate component ledger](n54-ic-candidates-r24.csv) — Bosch CJ120 reported in the related MSV/MSD family; AHCT244 and ATIC71 B1 marking candidates on MSD81 imagery. No verified N54 wideband part or MCU route.

## N54 R23 follow-up

[Cross-version SPI record correspondence](N54-SPI-CORRESPONDENCE-R23.md) · [Eight-record comparison ledger](n54-spi-cross-version.csv) — five distinct engineering-to-production select correspondences, paired handler relationship corroborated in prior static receipts; no device or physical net identified.

## N54 R22 follow-up

[Paired handler dispatch and wideband connector boundaries](N54-WIDEBAND-BOUNDARY-R22.md) · [Wideband connector ledger](n54-wideband-endpoints.csv) — prior static evidence strengthens paired handler dispatch; ten external wideband endpoints cross-checked, precise signal roles and internal connectivity unknown.

## N54 R21 follow-up

[Paired SPI handler and wideband diagnostic evidence](N54-SPI-HANDLERS-R21.md) — seven callback-shaped objects in prior production analysis, three primary candidate handler families and independent N54 bank-one SPI diagnostic corroboration. No physical device assignments promoted.

## N54 R20 follow-up

[Production SSC module and select reconciliation](N54-PRODUCTION-SSC-R20.md) — five existing candidate balls gain conditional production firmware evidence; 19 production-supported candidates within the 31-ball unified ledger. Exact device destinations and physical routing remain unknown.

## N54 R19 follow-up

[Revision-aware pin consolidation](N54-REVISION-PIN-MAP-R19.md) · [Unified candidate map](n54-unified-mcu-candidates.csv) — production SPI candidates P2.2 and P0.15 differ from engineering P7.2; merged and checked 31 unique candidate balls, none physically verified.

## N54 R18 follow-up

[Production GPIO evidence and candidate count](N54-PRODUCTION-GPIO-R18.md) · [GPIO candidate ledger](n54-production-gpio-evidence.csv) — nine production output-modification candidates, twelve unique production GPIOs including prior inputs; thirty unique mixed-evidence candidate balls overall. Physical routes remain unverified.

## N54 R17 follow-up

[BSD interface and CAN population reconciliation](N54-BSD-CAN-R17.md) · [Interface conflict ledger](n54-bsd-can-evidence.csv) — three BSD endpoints share a logical signal designation; an N54-specific connector table marks optional CAN positions unused. Physical topology and chip identity unknown.

## N54 R16 follow-up

[SPI selection evidence and package cross-check](N54-SPI-SELECT-R16.md) · [SPI select ledger](n54-spi-select-evidence.csv) — seven reported SSC0 select candidates and one engineering SSC1 software-select candidate; seven new unique BGA coordinates. No physical routes or device associations verified.

## N54 R15 follow-up

[MSD81.0 CAN interface and variant evidence](N54-CAN-INTERFACES-R15.md) · [CAN connector ledger](n54-can-interface-evidence.csv) — local CAN and application CAN connector candidates identified from an MSD81.0-specific service table. Population and routing unverified; generic non-N54 connector tables conflict at these positions.

## N54 R14 follow-up

[Communication and motor-driver component inspection](N54-COMPONENT-INSPECTION-R14.md) · [Passive endpoint ledger](n54-component-endpoints.csv) — two apparent TJA1050 CAN transceivers on the MSD81 reference board, TLE7209-family motor-driver markings on both board references, and ten datasheet-backed CAN component endpoints. Actual MCU nets remain unknown.

## N54 R13 follow-up

[BMW internal schematic comparator and N54 acquisition leads](N54-SCHEMATIC-ACQUISITION-R13.md) — ten-page MS_S65_C3 internal drawing located and sampled visually; different processor architecture, comparison only. Two commercial N54 repair-library leads qualified; no N54 drawing or physical net verified.

## N54 R12 follow-up

[Cross-board device evidence](N54-COMPARATOR-EVIDENCE-R12.md) · [Separate MSD85.1 component ledger](msd85-1-component-evidence.csv) — BMW bulletin confirms both N54 knock channels on MSD80/MSD81; related gasoline MSD85.1 repair reference names seven device markings. No physical N54 net verified.

## N54 R11 follow-up

[Peripheral-function corroboration](N54-PERIPHERAL-EVIDENCE-R11.md) · [Logical peripheral ledger](n54-peripheral-evidence.csv) — N54 service excerpts corroborate knock and wideband-bank-two SPI interfaces and the multi-output-stage module. Exact ICs, chip selects and physical routing remain unknown.

## N54 R10 follow-up

[SSC peripheral evidence and silicon constraints](N54-SSC-EVIDENCE-R10.md) · [SSC pin candidates](n54-ssc-pin-candidates.csv) — ten package routes checked against Infineon documentation, plus BC-specific errata requirements. Actual mux and peripheral connections remain unverified.

## N54 R9 follow-up

[Exact TC1796 GPTA register semantics](N54-GPTA-REGISTER-EVIDENCE-R9.md) — two timer-register identities and output-state bit verified against the exact-device manual; prior firmware receipts indicate a GPIO-versus-timer-output comparison. No physical net verified.

## N54 R8 follow-up

[Firmware GPIO evidence cross-check](N54-FIRMWARE-GPIO-R8.md) · [Separate firmware-derived candidates](n54-firmware-gpio-candidates.csv) — four GPIO and ball coordinates independently checked against Infineon documentation; prior static firmware observations reviewed, external signal identities and physical nets still unknown.

## N54 R7 follow-up

[MSD80 partial circuit and PCB evidence](N54-PARTIAL-SCHEMATIC-R7.md) — visually inspected simplified injector schematic, component assignment illustration, main/inverter PCB photos and Siemens 5WK93608 Index 01 label. Not a full schematic or verified MCU netlist.

## N54 R6 follow-up

[Internal sensor and engineering documentation evidence](N54-INTERNAL-SENSORS-R6.md) — three MSD80 onboard functions identified from BMW service information, six board-specific routing records added, and named software-document acquisition lead; no internal pin mappings confirmed.

## N54 R5 follow-up

[MCU revision and donor identification](N54-MCU-REVISION-R5.md) — official BC/BE documentation, oscillator bond distinction, shared CAN erratum and model-specific donor identifiers. No confirmed internal routing.

## N54 R4 follow-up

[MSD80/MSD81 PCB photographs and BGA tracing lead](N54-PCB-EVIDENCE-R4.md) — independent N54 owner documented a partial BGA tracing attempt; original images inaccessible. Separate PCB photos visually inspected, including a readable MSD81 TC1796 BC marking and candidate H-bridge devices. No confirmed internal routing.

## N54 R3 follow-up

[MSD80/MSD81 internal routing dossier](N54-MCU-ROUTING-R3.md) · [Independent board net tracker](n54-mcu-routing.csv). New component/topology evidence and candidate silicon pin functions; no confirmed internal MCU nets or complete PCB schematic.

## R2 follow-up

[EDC17CP20 HW12 schematic acquisition dossier](CP20-SCHEMATIC-R2.md) — exact drawing and placement filenames, multiple archive inventory sources, commercial acquisition leads and independent donor repair evidence; actual drawing still unavailable for inspection.

## Strongest leads
- EDC17CP14 HW12: existing internal schematic reference; original project reports supplied ROMs. No new acquisition.
- EDC17CP20 HW12: an archive inventory names the internal circuit drawing. Its contents and exact PCB match still need inspection.
- MSD80 and MSD81: independent component-level PCB repair sources, plus model-specific file listings; no full internal schematic or authenticated full dump acquired.
- MED17 and MEVD17: repair database advertises multiple specific models, but access and actual circuit coverage need confirmation.
- DDEC VI: NTSB report figure 1 (page 4) shows exposed MCM PCB; no internal schematic or CPU identification from the photograph.

## Acquisition rules

For each hardware revision record OEM part number, board identifier, MCU marking, full internal diagram vs partial circuit vs photo vs connector-only evidence, source URL, page, date and permission/provenance. For each authorized original firmware reference record software/HW IDs, source, image region, byte length, hash and exact completeness assessment. Prefer authorized OEM update/service access or owner-supplied backups. Calibration-only files and dealer update packages are not automatically full physical ROMs. No modified images or credential/security data in the public repository; no OEM proprietary binaries or drawings are copied here. Do not change firmware stage based on catalog evidence alone.

## Model-by-model tracker

P1 = TC1796 pairing reported; P2 = other TC17 variants. Generic OEM service route is not model-specific file verification. A dash means no matching lead established in this pass. Catalog labels may be wrong; verify physical revision.

| ECU | Priority | Schematic lead | PCB / repair lead | Firmware lead | Notes |
|---|---|---|---|---|---|
| BMSMP | P2 | Not located; — | — | OEM service route; exact file unverified; [F5](https://aos.bmwgroup.com/) | — |
| BMSX | P2 | Not located; — | — | OEM service route; exact file unverified; [F5](https://aos.bmwgroup.com/) | — |
| EDC17C06 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu) | — |
| EDC17C08 | P2 | Catalog lead; uninspected; [S2](https://autodtc.net/ecu-item/database/ecu-circuit-diagram/), [S5](https://manuals.plus/ae/3256810247253627) | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17C10 | P1 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17C11 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17C18 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17C19 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17C41 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17C42 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17C43 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F7](https://ecuflash.pro/en/ecu-wiki) | — |
| EDC17C46 | P2 | Catalog lead; uninspected; [S2](https://autodtc.net/ecu-item/database/ecu-circuit-diagram/), [S5](https://manuals.plus/ae/3256810247253627) | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/), [F7](https://ecuflash.pro/en/ecu-wiki), [F6](https://www.vwgroup-datahub.com/erwininfo) | — |
| EDC17C49 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17C50 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17C53 | P2 | Not located; — | — | Not located; search queued; — | — |
| EDC17C54 | P2 | Catalog lead; uninspected; [S2](https://autodtc.net/ecu-item/database/ecu-circuit-diagram/), [S5](https://manuals.plus/ae/3256810247253627) | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17C55 | P2 | Not located; — | — | Not located; search queued; — | — |
| EDC17C56 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu) | — |
| EDC17C57 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17C59 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17C60 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17C64 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/), [F7](https://ecuflash.pro/en/ecu-wiki), [F6](https://www.vwgroup-datahub.com/erwininfo) | — |
| EDC17C66 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17C69 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/), [F7](https://ecuflash.pro/en/ecu-wiki) | — |
| EDC17C72 | P2 | Not located; — | — | Not located; search queued; — | — |
| EDC17C74 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17C76 | P2 | Not located; — | — | Not located; search queued; — | — |
| EDC17C79 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu) | — |
| EDC17C84 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17CP01 | P1 | Not located; — | — | Model-listed lead; bytes unverified; [F7](https://ecuflash.pro/en/ecu-wiki) | — |
| EDC17CP02 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/), [F7](https://ecuflash.pro/en/ecu-wiki), [F5](https://aos.bmwgroup.com/) | — |
| EDC17CP04 | P1 | Catalog lead; uninspected; [S2](https://autodtc.net/ecu-item/database/ecu-circuit-diagram/) | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/), [F7](https://ecuflash.pro/en/ecu-wiki), [F6](https://www.vwgroup-datahub.com/erwininfo) | — |
| EDC17CP05 | P1 | Not located; — | — | Model-listed lead; bytes unverified; [F7](https://ecuflash.pro/en/ecu-wiki) | — |
| EDC17CP06 | P1 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17CP07 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/), [F7](https://ecuflash.pro/en/ecu-wiki) | — |
| EDC17CP09 | P1 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F7](https://ecuflash.pro/en/ecu-wiki), [F5](https://aos.bmwgroup.com/) | — |
| EDC17CP10 | P1 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/), [F7](https://ecuflash.pro/en/ecu-wiki) | — |
| EDC17CP11 | P1 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/), [F7](https://ecuflash.pro/en/ecu-wiki) | — |
| EDC17CP14 | P1 | Existing drawing reference; [S1](https://www.scribd.com/document/737645168/EDC17CP14-1-1-01-Schaltbild-HW12), [S2](https://autodtc.net/ecu-item/database/ecu-circuit-diagram/) | — | Existing supplied images reported; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/), [F7](https://ecuflash.pro/en/ecu-wiki), [F6](https://www.vwgroup-datahub.com/erwininfo) | Existing supplied ROMs reported in separate private research repo; stock originality and exact revision not independently established. |
| EDC17CP15 | P1 | Not located; — | — | Not located; search queued; — | — |
| EDC17CP19 | P2 | Not located; — | — | Not located; search queued; — | — |
| EDC17CP20 | P1 | Named internal drawing lead; [S3](https://www.scribd.com/document/546557686/archivetempdiagrams-autodtc), [S2](https://autodtc.net/ecu-item/database/ecu-circuit-diagram/) | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/), [F7](https://ecuflash.pro/en/ecu-wiki), [F6](https://www.vwgroup-datahub.com/erwininfo) | Archive inventory names STR_0281Y03CN4_01_EDC17CP20-1.1_HW12_Schaltbild.pdf; drawing itself not acquired. |
| EDC17CP22 | P1 | Not located; — | — | Model-listed lead; bytes unverified; [F7](https://ecuflash.pro/en/ecu-wiki) | — |
| EDC17CP24 | P1 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/), [F7](https://ecuflash.pro/en/ecu-wiki), [F6](https://www.vwgroup-datahub.com/erwininfo) | — |
| EDC17CP42 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F7](https://ecuflash.pro/en/ecu-wiki) | — |
| EDC17CP44 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/), [F7](https://ecuflash.pro/en/ecu-wiki) | — |
| EDC17CP45 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/), [F7](https://ecuflash.pro/en/ecu-wiki), [F5](https://aos.bmwgroup.com/) | — |
| EDC17CP47 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F7](https://ecuflash.pro/en/ecu-wiki) | — |
| EDC17CP48 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F7](https://ecuflash.pro/en/ecu-wiki) | — |
| EDC17CP49 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F7](https://ecuflash.pro/en/ecu-wiki), [F5](https://aos.bmwgroup.com/) | — |
| EDC17CP52 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/), [F7](https://ecuflash.pro/en/ecu-wiki) | — |
| EDC17CP54 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/), [F7](https://ecuflash.pro/en/ecu-wiki) | — |
| EDC17CP55 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17CP57 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EDC17CP58 | P2 | Not located; — | — | Not located; search queued; — | — |
| EDC17CP60 | P2 | Not located; — | — | Not located; search queued; — | — |
| EDC17CP65 | P2 | Not located; — | — | Not located; search queued; — | — |
| EDC17CP74 | P2 | Not located; — | — | Not located; search queued; — | — |
| EDC17CV42 | P2 | Not located; — | — | Not located; search queued; — | — |
| EDC17CV52 | P2 | Not located; — | — | Not located; search queued; — | — |
| EDC17CV56 | P2 | Not located; — | — | Not located; search queued; — | — |
| EDC17U1 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/), [F7](https://ecuflash.pro/en/ecu-wiki) | — |
| EDC17U5 | P1 | Not located; — | — | Model-listed lead; bytes unverified; [F7](https://ecuflash.pro/en/ecu-wiki) | — |
| M17.8.7 | P2 | Not located; — | — | Not located; search queued; — | — |
| ME17.1.6 | P2 | Not located; — | — | Not located; search queued; — | — |
| ME17.2 | P2 | Not located; — | — | Not located; search queued; — | — |
| ME17.4.5 | P1 | Not located; — | — | Not located; search queued; — | — |
| ME17.4.6 | P1 | Not located; — | — | Not located; search queued; — | — |
| ME17.5.6 | P2 | Not located; — | — | Not located; search queued; — | — |
| ME17.5.20 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| ME17.5.24 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| ME17.5.26 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| ME17.7 | P1 | Not located; — | — | Not located; search queued; — | — |
| ME17.7.8 | P2 | Not located; — | — | Not located; search queued; — | — |
| ME17.7.20 | P2 | Not located; — | — | Not located; search queued; — | — |
| ME17.8.3 | P2 | Not located; — | — | Not located; search queued; — | — |
| ME17.8.5 | P2 | Not located; — | — | Not located; search queued; — | — |
| ME17.9.1 | P1 | Not located; — | — | Not located; search queued; — | — |
| ME17.9.11 | P2 | Not located; — | — | Not located; search queued; — | — |
| ME17.9.20 | P2 | Not located; — | — | Not located; search queued; — | — |
| ME17.9.23 | P2 | Not located; — | — | Not located; search queued; — | — |
| ME17.9.62 | P2 | Not located; — | — | Not located; search queued; — | — |
| MED17.0.1 | P2 | Not located; — | — | Not located; search queued; — | — |
| MED17.1 | P1 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/), [F6](https://www.vwgroup-datahub.com/erwininfo) | — |
| MED17.1.1 | P1 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/), [F6](https://www.vwgroup-datahub.com/erwininfo) | — |
| MED17.1.6 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| MED17.1.11 | P2 | Not located; — | — | Not located; search queued; — | — |
| MED17.1.21 | P2 | Not located; — | — | Not located; search queued; — | — |
| MED17.1.27 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu) | — |
| MED17.1.61 | P2 | Not located; — | — | Not located; search queued; — | — |
| MED17.2 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| MED17.2.2 | P1 | Not located; — | [P5](https://www.autocodeworks.com/ecu-repair-manuals) | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu) | — |
| MED17.3 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Not located; search queued; — | — |
| MED17.3.3 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Not located; search queued; — | — |
| MED17.3.4 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Not located; search queued; — | — |
| MED17.3.5 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Not located; search queued; — | — |
| MED17.4 | P1 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| MED17.4.2 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| MED17.4.4 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Not located; search queued; — | — |
| MED17.5 | P1 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/), [F6](https://www.vwgroup-datahub.com/erwininfo) | — |
| MED17.5.1 | P1 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/), [F6](https://www.vwgroup-datahub.com/erwininfo) | — |
| MED17.5.2 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/), [F6](https://www.vwgroup-datahub.com/erwininfo) | — |
| MED17.5.5 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/), [F6](https://www.vwgroup-datahub.com/erwininfo) | — |
| MED17.5.20 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| MED17.5.21 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| MED17.5.25 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| MED17.7.1 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Not located; search queued; — | — |
| MED17.7.2 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| MED17.7.3 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Not located; search queued; — | — |
| MED17.7.3.1 | P2 | Not located; — | — | Not located; search queued; — | — |
| MED17.7.5 | P2 | Not located; — | — | Not located; search queued; — | — |
| MED17.8.2 | P2 | Not located; — | — | Not located; search queued; — | — |
| MED17.8.3 | P2 | Not located; — | — | Not located; search queued; — | — |
| MED17.8.31 | P2 | Not located; — | — | Not located; search queued; — | — |
| MED17.8.32 | P2 | Not located; — | — | Not located; search queued; — | — |
| MED17.8.33 | P2 | Not located; — | — | Not located; search queued; — | — |
| MED17.9.3 | P2 | Not located; — | — | Not located; search queued; — | — |
| MED17.9.7 | P2 | Not located; — | — | Not located; search queued; — | — |
| MED17.9.8 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| MED17.9.9 | P2 | Not located; — | — | Not located; search queued; — | — |
| MED17.9.52 | P2 | Not located; — | — | Not located; search queued; — | — |
| MED17.9.63 | P2 | Not located; — | — | Not located; search queued; — | — |
| MEDC17.9 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| MEDG17.0 | P2 | Not located; — | — | Not located; search queued; — | — |
| MEG17.9.13 | P2 | Not located; — | — | Not located; search queued; — | — |
| MEV17.2 | P1 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | OEM service route; exact file unverified; [F5](https://aos.bmwgroup.com/) | — |
| MEV17.2.2 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/), [F5](https://aos.bmwgroup.com/) | — |
| MEV17.4 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| MEV17.4.6 | P1 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| MEVD17.2 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F5](https://aos.bmwgroup.com/) | — |
| MEVD17.2.2 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | OEM service route; exact file unverified; [F5](https://aos.bmwgroup.com/) | — |
| MEVD17.2.3 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/), [F5](https://aos.bmwgroup.com/) | — |
| MEVD17.2.4 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F5](https://aos.bmwgroup.com/) | — |
| MEVD17.2.5 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/), [F5](https://aos.bmwgroup.com/) | — |
| MEVD17.2.6 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | OEM service route; exact file unverified; [F5](https://aos.bmwgroup.com/) | — |
| MEVD17.2.7 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | OEM service route; exact file unverified; [F5](https://aos.bmwgroup.com/) | — |
| MEVD17.2.8 | P2 | Not located; — | — | OEM service route; exact file unverified; [F5](https://aos.bmwgroup.com/) | — |
| MEVD17.2.9 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/), [F5](https://aos.bmwgroup.com/) | — |
| MEVD17.2.G | P2 | Not located; — | — | OEM service route; exact file unverified; [F5](https://aos.bmwgroup.com/) | — |
| MEVD17.2.H | P2 | Not located; — | — | OEM service route; exact file unverified; [F5](https://aos.bmwgroup.com/) | — |
| MEVD17.2.P | P2 | Not located; — | — | OEM service route; exact file unverified; [F5](https://aos.bmwgroup.com/) | — |
| MEVD17.4.2 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| MEVD17.4.4 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Not located; search queued; — | — |
| MEVD17.8.4 | P2 | Not located; — | — | Not located; search queued; — | — |
| CRD3.10 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| EMS2208 | P2 | Not located; — | — | Not located; search queued; — | — |
| EMS2302 | P2 | Not located; — | — | Not located; search queued; — | — |
| EMS2511 | P2 | Not located; — | — | Not located; search queued; — | — |
| EMS3110 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | [P5](https://www.autocodeworks.com/ecu-repair-manuals) | Model-listed lead; bytes unverified; [F3](https://tunegrid.au/files/ecu/continental) | — |
| EMS3120 | P2 | Not located; — | — | Not located; search queued; — | — |
| EMS3155 | P2 | Not located; — | — | Not located; search queued; — | — |
| EMS3180 | P2 | Not located; — | — | Not located; search queued; — | — |
| MSD80 | P1 | Not located; — | [P1](https://bimmerprofs.com/30ba30bb-repair-msd80/), [P4](https://bimmerprofs.com/msd80-pinout/) | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F5](https://aos.bmwgroup.com/) | — |
| MSD81 | P1 | Not located; — | [P2](https://bimmerprofs.com/msd81-defect/) | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F8](https://torquecloud.org/ECU_Files/BMW/), [F5](https://aos.bmwgroup.com/) | — |
| MSD81.2 | P1 | Not located; — | — | OEM service route; exact file unverified; [F5](https://aos.bmwgroup.com/) | — |
| MSD85 | P1 | Not located; — | — | Model-listed lead; bytes unverified; [F8](https://torquecloud.org/ECU_Files/BMW/), [F5](https://aos.bmwgroup.com/) | — |
| MSD85.4 | P1 | Not located; — | — | OEM service route; exact file unverified; [F5](https://aos.bmwgroup.com/) | — |
| MSD87 | P1 | Not located; — | — | OEM service route; exact file unverified; [F5](https://aos.bmwgroup.com/) | — |
| MSV80 | P1 | Not located; — | — | Model-listed lead; bytes unverified; [F8](https://torquecloud.org/ECU_Files/BMW/), [F5](https://aos.bmwgroup.com/) | — |
| MSV90 | P1 | Not located; — | — | Model-listed lead; bytes unverified; [F8](https://torquecloud.org/ECU_Files/BMW/), [F5](https://aos.bmwgroup.com/) | — |
| PCR2.1 | P1 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/), [F3](https://tunegrid.au/files/ecu/continental), [F6](https://www.vwgroup-datahub.com/erwininfo) | — |
| SDI3 | P1 | Not located; — | — | Not located; search queued; — | — |
| SDI4 | P1 | Not located; — | — | Not located; search queued; — | — |
| SDI6 | P1 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Not located; search queued; — | — |
| SDI6.1 | P1 | Not located; — | — | Not located; search queued; — | — |
| SID208 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | [P5](https://www.autocodeworks.com/ecu-repair-manuals) | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/), [F3](https://tunegrid.au/files/ecu/continental), [F7](https://ecuflash.pro/en/ecu-wiki) | — |
| SID305 | P2 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| SID307 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/), [F3](https://tunegrid.au/files/ecu/continental) | — |
| SID309 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| SID310 | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| SID807 | P1 | Catalog lead; uninspected; [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) | [P5](https://www.autocodeworks.com/ecu-repair-manuals) | Model-listed lead; bytes unverified; [F1](https://ecuoriginalfiles.co.uk/ecu), [F2](https://autoecufile.com/browse/ecu-models/) | — |
| SID807-EVO | P2 | Not located; — | — | Model-listed lead; bytes unverified; [F2](https://autoecufile.com/browse/ecu-models/) | — |
| SIM2K-240 | P2 | Not located; — | — | Not located; search queued; — | — |
| SIM2K-241 | P2 | Not located; — | — | Not located; search queued; — | — |
| SIM2K-250 | P2 | Not located; — | — | Not located; search queued; — | — |
| SIM2K-251 | P2 | Not located; — | — | Not located; search queued; — | — |
| SIM2K-253 | P2 | Not located; — | — | Not located; search queued; — | — |
| SIMOS12.1 | P2 | Not located; — | — | OEM service route; exact file unverified; [F6](https://www.vwgroup-datahub.com/erwininfo) | — |
| SIMOS12.2 | P2 | Not located; — | — | OEM service route; exact file unverified; [F6](https://www.vwgroup-datahub.com/erwininfo) | — |
| SIMOS18.1 | P2 | Not located; — | — | OEM service route; exact file unverified; [F6](https://www.vwgroup-datahub.com/erwininfo) | — |
| SIMOS18.10 | P2 | Not located; — | — | OEM service route; exact file unverified; [F6](https://www.vwgroup-datahub.com/erwininfo) | — |
| DDEC6 | P1 | Not located; — | [P3](https://data.ntsb.gov/Docket/Document/docBLOB?FileExtension=.PDF&FileName=Vehicle+Recorders+Factual+Report-Master.PDF&ID=40445793) | Not located; search queued; — | MCM board photo inspected; verify module identity and actual CPU before mapping. |

## Sources

- [S1](https://www.scribd.com/document/737645168/EDC17CP14-1-1-01-Schaltbild-HW12) — Internal drawing reference: CP14 HW12
- [S2](https://autodtc.net/ecu-item/database/ecu-circuit-diagram/) — Document collection index; mixed internal and vehicle wiring documents
- [S3](https://www.scribd.com/document/546557686/archivetempdiagrams-autodtc) — Archive inventory naming CP20 HW12 circuit drawing
- [S4](https://auto-xdiag.com/product/ecus-datasheet-2-0/) — Repair database advertised model coverage; actual schematic completeness unverified
- [S5](https://manuals.plus/ae/3256810247253627) — Repair database model list and board component example
- [P1](https://bimmerprofs.com/30ba30bb-repair-msd80/) — MSD80 component-level repair article
- [P2](https://bimmerprofs.com/msd81-defect/) — MSD81 internal PCB analysis
- [P3](https://data.ntsb.gov/Docket/Document/docBLOB?FileExtension=.PDF&FileName=Vehicle+Recorders+Factual+Report-Master.PDF&ID=40445793) — DDEC VI MCM board photograph, report p.4 figure 1; MCU marking not readable
- [P4](https://bimmerprofs.com/msd80-pinout/) — BMW external connector and system reference; not internal schematic
- [P5](https://www.autocodeworks.com/ecu-repair-manuals) — Repair guide catalog only
- [F1](https://ecuoriginalfiles.co.uk/ecu) — Commercial stock-file family index; individual dump content not examined
- [F2](https://autoecufile.com/browse/ecu-models/) — Commercial model index; mixed file categories, filter for authorized original files only
- [F3](https://tunegrid.au/files/ecu/continental) — Commercial Continental original-file family page
- [F4](https://solutions.ecuhard.com/original-files/) — Commercial original stock-file search, model coverage not confirmed for unlisted rows
- [F5](https://aos.bmwgroup.com/) — BMW official service programming portal, regional access and licensing apply
- [F6](https://www.vwgroup-datahub.com/erwininfo) — Volkswagen official repair and programming information
- [F7](https://ecuflash.pro/en/ecu-wiki) — Commercial ROM and calibration index; family-level ROM counts may be reused; do not infer full image
- [F8](https://torquecloud.org/ECU_Files/BMW/) — BMW archive directory listing, mixed provenance; no bytes acquired or authenticity established

General fallback: [F4 original file search](https://solutions.ecuhard.com/original-files/) is a search route only, not proof of coverage. Dedicated search queue: prioritize all P1 rows with missing schematics or original flash evidence, then other processor groups, maintaining separate model/revision records.

# N54 R27 — donor application and software-image qualification

2026-12-10 local. No new parallel firmware-analysis receipt beyond R26 at aa1e5feb0842117d7a4dccb33e22cd4e45551c9e.

## Donor specificity correction
The recommended MSD80 5WK93642 / BMW 12147583332 Index 02 is not exclusive to N54. [West Performance](https://westperformance.de/teil/956) explicitly lists N53B30A and N54B30A applications under the same part number. [ECU-RC](https://www.ecu-rc.nl/control/7727/24/17/M/S0/dmemsd80-index-02-30ba-dme-injectoren-1,2,3) independently associates this exact hardware index with 325/530 applications; [N54 donor listing](https://properparts.co/products/bmw-e9x-e82-e88-n54-msd80-dme-ecu-7583332) supports N54 use. These are third-party application records, not proof of identical PCB population.

[RealOEM cross-reference](https://www.realoem.com/bmw/enUS/partxref?q=12147583332) and [BMWFans catalogue mirror](https://fr.bmwfans.info/parts-catalog/12147583332) corroborate the original part's September 2007 to July 2008 catalogue interval and earlier/later service replacements. Service interchangeability does not establish electrical interchangeability or identical MCU revision. Require donor engine family, exact software identifier, case label, PCB label, and readable MCU marking as separate evidence fields.

## Stock image geometry
A second [I8A0S listing](https://origbin.com/item/47597-bmw-msd80-i8a0s) reports 0044DC0I8A0SIEY2S, 5WK93642, and 0x202000 bytes (bFlash), while the previously recorded [WBAVS listing](https://origbin.com/item/54574-bmw-msd80-i8a0s) reports 0x220000 bytes. The existing user-supplied production candidate is 0x200000 bytes according to prior static receipts. Differences are 0x2000 and 0x20000 respectively; no region layout, authenticity, or binary equivalence established. Neither commercial file was acquired. The stock file supplier explicitly says these are not complete backups. Do not use advertised file lengths to infer flash geometry.

An [N53 diagnostic report](https://forum.btcf.fi/forum/mallisarjakohtainen-keskustelu/-3-ja-4-sarja/-2006-2011-e9x/94514-e9x-325i-k%C3%A4yntih%C3%A4iri%C3%B6t-n53/page37) independently names CJ120 in a bank-two diagnostic label, supporting the family-level candidate, not proving the N54 fitted part.

No exact donor PCB drawing or new physical net located. Existing 31-ball candidate ledger unchanged (19 production-supported, zero physical routes). No firmware modification or hardware test performed.
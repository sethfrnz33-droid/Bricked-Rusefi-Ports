# N54 R18 — production GPIO evidence and shared candidate count

Date: 2026-12-10 local. Reviewed parallel static-analysis receipts R19/R20 at 540c3b83ffb7a070532ab1a171077373342a00d6. Underlying firmware bytes were not independently reopened or executed. Independently checked all ten GPIO-to-ball mappings against screenshots of Infineon TC1796 datasheet Table 2, printed pages 17,18,20,22,25: https://www.infineon.com/assets/row/public/documents/10/49/infineon-sak-tc1796-256f150e-be-datasheet-en.pdf .

| GPIO | BGA416 ball | Reported firmware evidence |
|---|---|---|
| P0.5 | A6 | production_and_engineering |
| P0.12 | C5 | production |
| P0.13 | D5 | production |
| P1.13 | L3 | production |
| P1.14 | L2 | production |
| P3.2 | C13 | production |
| P5.7 | A15 | production |
| P8.6 | K3 | production |
| P8.0 | H2 | production |
| P0.6 | B6 | engineering_only |

Production receipt reports 23 of 35 syntactic call candidates have locally resolved literal or finite branch-dependent GPIO selector arguments. This is not executed-code coverage. Nine distinct production output-modification candidates include P8.0, already in the input-read ledger. Together with the four prior input candidates, twelve unique production GPIOs are reported. P0.6 is engineering-only; P0.5 is corroborated across both candidate images. Earlier SPI evidence plus these eight new production balls and one engineering-only ball increases the mixed evidence union from 21 to 30 unique candidate balls. These categories include silicon capabilities, not 30 established board routes.

Production SPI analysis reports descriptor-driven selection and an allocation-like initialization path; no actual production P7.2 selection or target ASIC established. The port 0 reset-state sampling capability noted in the datasheet is an additional reason not to infer operating modes or output behavior from GPIO calls. All GPIO directions, external destinations, board revisions and physical nets remain unknown. No new schematic, firmware configuration, active output testing or build status change.

Next acceptance gate: named external functions and passive board evidence, not additional counting of generic silicon capabilities.

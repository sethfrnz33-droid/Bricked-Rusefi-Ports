# N54 R29 — paired GPIO candidate reconciliation

2026-12-10 local. Reviewed parallel static-analysis R27 at 53fdc6984db3dc72713c5d95a93f3efd0fc4b761. The original binaries were not reopened in this pass. The receipt describes an independent pointer-chain match for the engineering header and a corresponding production header with direct caller references. It also reports identical transaction identifier tables in both images and four associated GPIO selector candidates. Production pointer chain into the GPIO read helper remains incomplete; engineering header attribution is conditional. No execution proof or electrical function established.

| Paired instance | Production candidate | Engineering candidate |
|---|---|---|
| 0 | P1.6 / N3 | P6.7 / G3 |
| 1 | P1.7 / N2 | P7.3 / U3 |

All four GPIO/ball coordinates independently visually checked in Infineon's [TC1796 BE datasheet](https://www.infineon.com/assets/row/public/documents/10/49/infineon-sak-tc1796-256f150e-be-ds-en.pdf), printed pages 18, 23, 24. The port tables distinguish GPIO capability from alternate functions; P1.6/P1.7 have alternate MLI0 output roles, P6.7 has an alternate SSC1 input role, P7.3 has an alternate ADC multiplexer control role. None establishes board wiring. P6.7 was already present as silicon-only evidence. The other three balls are new to the unified ledger. Automated checks: 34 unique balls, 21 production, 16 engineering, 7 silicon-only, zero physical; categories overlap.

Fresh exact donor searches corroborate [5WK93724 N54 IJE0S](https://www.ecuperformance.net/original-ecu-files/bmw-1-5wk93724-0044cc0ije0sifp3s-siemens-continental-dme-msd81/) and [5WK93724 N54 IME0S](https://ecuoriginalfiles.co.uk/bmw/z4/msd81). Another commercial listing associates the same hardware number with N52, a claim not independently established and not proof of a matching board: https://auto-remap.com/original-files/SIEMENS/5WK93724/07612455 . No new labeled N54 MSD81 PCB photograph or schematic acquired. No firmware build or active tests. Actual peripheral names and routes remain unknown.

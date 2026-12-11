# N54 R20 — production SSC module and select evidence reconciliation

Date: 2026-12-10 local. Reviewed internal static-analysis receipt R22 at 0eae98e1be91d48ff60902d4a6f09bf59db60560. The underlying firmware was not reopened or executed in this pass. Independently inspected the manufacturer TC1796 datasheet, printed pages 19 and 50, Table 2 and Figure 9: https://www.infineon.com/assets/row/public/documents/10/49/infineon-sak-tc1796-256f150e-be-ds-en.pdf . All five GPIO/ball mappings below agree with the datasheet.

The prior receipt now associates the production-candidate source groups with SSC0 and SSC1 register ranges, based on locally decoded module indexing. This strengthens the module association but does not establish runtime execution. The hardware-select descriptor interpretation is conditional on allocator/descriptor initialization, and the actual select polarity and pin multiplexing are not established.

| GPIO | BGA416 ball | SSC output | Production source records |
|---|---|---|---:|
| P2.3 | D2 | SLSO3 | 2 |
| P2.4 | D1 | SLSO4 | 2 |
| P2.5 | C1 | SLSO5 | 2 |
| P2.6 | B1 | SLSO6 | 1 |
| P2.7 | B2 | SLSO7 | 1 |

All five already existed in the unified map as silicon capabilities or engineering-derived candidates. They now also have conditional production-candidate evidence; no new ball coordinates are claimed. Production SSC0 candidate selects are 3–7, whereas the engineering receipt reports 0–6. Production SSC1 software-select candidates remain P2.2 and P0.15, in contrast with engineering P7.2. Do not infer physical PCB changes or distinct device counts from these software differences.

Automated ledger checks: 31 unique balls, 19 with production evidence, 14 with engineering evidence, eight silicon-only, zero verified physical nets. Production and engineering categories overlap. All device destinations remain unknown. No new schematic, active output control, board configuration or flashable build. Next evidence gate: exact device identities and independent continuity on matching donor hardware; do not promote conditional descriptors to verified physical connections.

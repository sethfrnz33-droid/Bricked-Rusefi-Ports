# N54 R19 — revision-aware candidate pin consolidation

Date: 2026-12-10 local. Reviewed internal R21 research receipt at ea396e3fd33c7d0039d184405620a7fc6d58ba9b. Underlying ROM not independently reopened; prior static analysis reports two groups of 8 and 21 SPI source records recovered from ROM-backed initialization data. Group-to-module association and runtime initialization remain provisional.

The production-candidate image reports two software-select GPIO candidates, P2.2 and P0.15, rather than the engineering-candidate P7.2. The reported record counts are configuration entries, not physical devices. These are not proven physical chip selects, and no production firmware configuration is generated from them.

| Image evidence | GPIO | BGA416 ball |
|---|---|---|
| Production candidate I8A0S | P2.2 | D3 |
| Production candidate I8A0S | P0.15 | D4 |
| Engineering candidate 80B37I0E | P7.2 | U4 |

Independently verified P2.2 and P0.15 against [Infineon TC1796 datasheet](https://www.infineon.com/assets/row/public/documents/10/49/infineon-sak-tc1796-256f150e-be-ds-en.pdf), printed pp.17 and 19, screenshots inspected. P2.2 has an alternate SSC output function; the active mux is not known. P0.15 also participates in port-zero reset sampling; actual board mode not established.

## Consolidated evidence

Merged four existing candidate CSVs by package ball, asserting consistent GPIO identifiers across duplicate records, preserving production, engineering and silicon-only evidence in separate columns, then added the two newly reported candidates. Automated count check: 30 prior unique balls, 31 after addition. 14 have production-candidate evidence, 14 have engineering-candidate evidence, 9 have silicon-only evidence; first two groups overlap. All 31 rows explicitly have unknown destination and unverified physical connectivity. Existing physical signal, component and connector ledgers remain separate. See [unified candidate map](n54-unified-mcu-candidates.csv).

No complete new schematic located in fresh public searches; no active testing or board configuration changed. Actual N54 board revision, destinations, pin mux and continuity remain the acceptance gates. Do not apply the engineering selection to the production image or infer that a software difference necessarily means a PCB revision difference.

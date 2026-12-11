# N54 R10 — SSC peripheral evidence and silicon constraints

Date: 2026-12-10 local. Reviewed parallel R11/R12 receipts at cc42dd2f7d3a86b9246bd8196130a15ad2f10e7e. Underlying firmware files were not independently reopened. No physical MCU nets verified.

## Independent cross-check

[Infineon TC1796 datasheet](https://www.infineon.com/assets/row/public/documents/10/49/infineon-sak-tc1796-256f150e-be-datasheet-en.pdf), printed pages 19, 23 and 50, screenshots inspected, confirms ten possible SSC1 package routes. SLSI1 is an input; SLSO2–7 are shared between SSC0 and SSC1. These are silicon capabilities, not observed BMW mux settings.

| Function | GPIO | BGA416 ball |
|---|---|---|
| MTSR1 | P6.4 | F3 |
| MRST1 | P6.5 | G4 |
| SCLK1 | P6.6 | E3 |
| SLSI1 | P6.7 | G3 |
| SLSO2 | P2.2 | D3 |
| SLSO3 | P2.3 | D2 |
| SLSO4 | P2.4 | D1 |
| SLSO5 | P2.5 | C1 |
| SLSO6 | P2.6 | B1 |
| SLSO7 | P2.7 | B2 |

Prior receipts report SSC1 register writes in a provisional engineering image and measurement labels for SPI diagnosis of knock and other peripherals. They do not establish active mode, selected hardware chip selects, or which ASIC is connected. Keep all destination-device fields unknown. These ten entries supplement four earlier GPIO candidates, not fourteen verified board connections.

## Shared driver requirements

[BC errata 2.2](https://www.infineon.cn/assets/row/public/documents/10/52/tc1796-bc-errata-sheet-v2-2-02131a.pdf), printed pp.176,181,183, visually inspected: SSC_AI.020 requires zero SSOTC in slave mode; SSC_AI.026 describes phase errors at maximum master baud; SSC_TC.017 requires waiting for transfer busy state to clear before starting the next transmission to preserve select timing. Record these for later revision-specific driver verification; no driver code or active settings changed.

## New repair lead

[Bimmerpro N54 replacement repair page](https://bimmerpro.ca/shop/en/bmw_en/46-msd80-replacement-for-n54-engines.html) reports a separate circuit associated with water pump, oil sensor and alternator communication; no schematic or component identity established. Do not infer a connection to SSC1 from this listing.

No complete schematic acquired. Next evidence gate is physical device identification and independent board net evidence. No flashable build or hardware test.

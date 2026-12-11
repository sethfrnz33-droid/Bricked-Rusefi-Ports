# N54 R21 — paired SPI handler evidence and wideband diagnostic cross-check

Date: 2026-12-10 local. Reviewed parallel static-analysis R23 at 841126e1077afd8c32fc4142313ab1ab1796112f. Underlying firmware bytes were not reopened or executed this pass.

The receipt inventories 29 production-candidate SPI source records, ten records containing non-null callback-shaped references, seven distinct referenced objects, and three candidate primary handler families. In particular the SSC0 SLSO4 and SLSO5 records share a handler family with separate instance values. This narrows functional identification but does not establish callback execution, device type or bank assignment.

Independent N54-specific service description [Z4 E89 section 1.7.1.3](https://diagnostdata.ru/bmw/z4/e89-2009-2013/remont/testirovanie-i-diagnostika-sistemy-upravleniia-dvigatelem/samodiagnostika-teoriia-i-rabota-n54/other/) identifies WRAF SPI monitoring for both upstream oxygen-sensor banks. Indexed text and the [N54 repair index](https://diagnostdata.ru/bmw/z4/e89-2009-2013/remont/upravlenie-dvigatelem/) support P3022/P3023, with P3024/P3025 as corresponding initialization faults. The original detail page redirects on direct retrieval. BMW's [SAE code list](https://bmwtechinfo.bmwgroup.com/sib_attachments/B123214_SAE_P-Code_List.pdf#page=184) independently corroborates both bank-specific SPI and initialization code meanings; PDF text accessible but screenshot retrieval failed.

The previously uncorroborated bank-one logical SPI endpoint is now supported by N54-specific service text. The paired firmware handler is a possible avenue to identifying the two wideband functions, **not evidence that SLSO4/SLSO5 actually connect to them**. Retain both select destinations unknown. No chip model or physical net is newly established. Existing 31-ball map remains unchanged; no full schematic, firmware build or hardware test.

Next evidence gate: independently identify handler function through symbol or diagnostic cross-reference, then corroborate on matching donor hardware. Avoid inferring physical bank wiring from instance numbering.

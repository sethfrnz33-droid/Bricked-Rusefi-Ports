# N54 R17 — BSD interface and CAN population reconciliation

Date: 2026-12-10 local. No new firmware analysis receipt after R18 in the parallel research repository at the time of inspection. No new physical MCU net or complete schematic verified.

## BSD interface

The N54-specific section of [Fekzen connector reference](https://www.fekzen.se/standalone/) lists three bidirectional BSD endpoints: X60001:3 (battery sensor), X60005:35 (BSD connection), X60007:26 (coolant pump). The [MSD81.0 N54 service table, section 1.15](https://diagnostdata.ru/bmw/z4/e89-2009-2013/remont/testirovanie-i-diagnostika-sistemy-upravleniia-dvigatelem/samodiagnostika-teoriia-i-rabota-n54/other/) gives all three the same D_BSD / BSD signal designation. This supports a common logical interface; whether these pins are electrically common within a specific ECU, joined externally, or individually buffered is unknown.

[N54 135i service description](https://charm.li/BMW/2008/135i%20Coupe%20%28E82%29%20L6-3.0L%20Turbo%20%28N54%29/Repair%20and%20Diagnosis/Powertrain%20Management/Description%20and%20Operation/Bit-Serial%20Data%20Interface%20%28BSD%29/) and [N54 535i description](https://charm.li/BMW/2008/535i%20Sedan%20%28E60%29%20L6-3.0L%20Turbo%20%28N54%29/Repair%20and%20Diagnosis/Powertrain%20Management/Description%20and%20Operation/Motor%20Electronics%20%28N52%20Engine%20or%20N54%20Engine%20or%20N52K%20Engine%29/Interfaces/Bit-Serial%20Data%20Interface%20%28BSD%29/Bit-Serial%20Data%20Interface%20%28BSD%29/) both describe a single-wire 1.2 kBd interface in indexed excerpts; direct page access failed. Do not assume ordinary LIN protocol or a specific MCU serial peripheral. A [repair provider](https://injectronics.com.au/products/msd81rep) also reports BSD failures on MSD81.

[Related MSD85.0 repair forum](https://mhhauto.com/Thread-How-to-repair-BMW-N52-MSV90-ECU-BSD-failure-oil-level-fault-can-not-be-reset) contains a user-reported TJA1020 failure association. This is not N54 component evidence, nor proof that the same transceiver is used here. Exact N54 interface IC and CPU connection remain unknown.

## Additional N54-specific CAN discrepancy

Unlike the general BMW table cited in R15, the explicitly N54-scoped Fekzen table also marks X60005:22/44 and X60007:16/20 unused. The MSD81.0 service table names local and application CAN at these positions. This may reflect optional capability, vehicle configuration or hardware revision; no population conclusion is justified. Keep the R15 connector ledger and physical routing ledger separate, add a conflict record, and require actual donor identity before using these ports.

No physical net promoted, no firmware change or hardware test.

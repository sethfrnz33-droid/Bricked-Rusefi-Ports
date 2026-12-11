# N54 R30 — paired GPIO static-linkage and named wideband evidence

Reviewed parallel static-analysis R28 at 02a1e389f9b4f68903190a5fd3f7f0acfee50845. Underlying original ROM/A2L were not reopened here. The receipt reports a decoded configuration copy and corresponding indexed read, resolving the previously missing local pointer dependency for two existing production GPIO candidates. The unified ledger now records static linkage instead of the earlier incomplete pointer chain.

| Instance | Existing production GPIO | Package ball | Associated SPI configuration |
|---|---|---|---|
| 0 | P1.6 | N3 | SSC0 SLSO4 |
| 1 | P1.7 | N2 | SSC0 SLSO5 |

This is an association within a paired firmware configuration, not evidence that the GPIOs physically connect to the same IC as the associated select or establish direction or peripheral identity. Runtime reachability and startup RAM initialization remain unverified.

The engineering A2L, as reported in R28, explicitly names the CJ120 WRAF controller in a diagnostic measurement and describes two SPI initialization registers. This is stronger software evidence than the earlier general Siemens-family references, but still not a production component identification. Independent [Bosch semiconductor catalog](https://www.bbrc.ru/upload/iblock/cbf/yqu9pxzmu3ocnv9960xk4cp0wzvbpakm/bosch_1.pdf#page=16) search-index text confirms CJ120 is an SPI wideband sensor interface. [N54T service code P3023](https://charm.li/BMW/2011/335is%20Coupe%20%28E92%29%20L6-3.0L%20Turbo%20%28N54T%29/Repair%20and%20Diagnosis/A%20L%20L%20%20Diagnostic%20Trouble%20Codes%20%28%20DTC%20%29/Testing%20and%20Inspection/P%20Code%20Charts/P3023/) corroborates the bank-two WRAF SPI communication fault but does not specify the chip model. No newly identified exact board photo or netlist found. The engineering name must not be assigned to the paired selects without further evidence.

Ledger verification: 34 distinct candidate balls, 21 with production evidence, 16 with engineering evidence, zero physically verified. No new ball claimed. No executable changes or runtime tests. Remaining gate: associate named A2L diagnostics with paired handler state, identify actual IC markings on a matching donor, and corroborate board routing.

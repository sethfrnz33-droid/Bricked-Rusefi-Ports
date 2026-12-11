# N54 R22 — paired handler dispatch and wideband connector boundaries

Date: 2026-12-10 local. Reviewed parallel R24 receipt at 507367332b6f31654cfb948153c18035f7476e63. Underlying firmware bytes were not reopened or executed here. The receipt reports verification of the indirect dispatch wrapper shared by three SPI callback objects, and a common indexed downstream handler for SSC0 SLSO4/SLSO5, with separate instance arguments and 20-byte state stride. This strengthens the paired-handler relationship but does not identify the function or establish physical connectivity. The initial invocation from the SPI engine and the state-table initialization remain unresolved.

## Independent connector-side evidence
The explicitly N54-scoped [Fekzen MSD80/MSD81 pinout](https://www.fekzen.se/StandAlone/), section X60002, identifies five ECU-side terminals for each upstream oxygen sensor. [Bimmerprofs connector table](https://bimmerprofs.com/msd80-pinout/) agrees on those ten positions, although it is not independently revision-specific and may derive from common service data.

| Endpoint category | Bank 1 (X60002) | Bank 2 (X60002) |
|---|---|---|
| Signal terminals (roles unspecified) | 6, 8, 18 | 5, 7, 9 |
| Sensor reference/ground label | 10 | 11 |
| Heater control label | 12 | 13 |

[N54 service monitoring description](https://www.shinevfn.com/BMW/2010/335i%202D%20Coupe%2C%20Automatic/Repair%20and%20Diagnosis%20%28Single%20Page%29/Engine%20Performance/Testing%20%26%20Diagnosis/Self%20Diagnosis%20-%20Theory%20%26%20Operation%20%28N54%29/1.7%20Oxygen%20Sensor%20Monitoring%20linear%20upstream%2Fbinary%20downstream/1.7.1%20Upstream%20Oxygen%20Sensor%20Monitoring%20%28linear%29/1.7.1.2%20Upstream%20Oxygen%20Sensor%20-%20Open%20Circuit%20Monitoring/1.7.1.2.2%20Monitoring%20description/) identifies four monitored wideband signal circuits: reference voltage, virtual ground, pump current and trim current. Search excerpt accessible; full page retrieval failed. Do not assign these four individual functions to the four non-heater terminals from the generic connector labels, or equate the sensor ground label with chassis ground. Heater control direction in the pinout is not independently verified.

The new connector ledger provides a boundary for passive board tracing; it does not establish which IC is connected, its SPI select, or any MCU ball. All ten rows have physical net status false. No complete schematic, new MCU ball, executable change or hardware test. Existing 31-ball unified map and 19 production evidence entries remain unchanged.

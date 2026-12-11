# N54 R16 — SPI select candidates with independent package verification

Date: 2026-12-10 local. Reviewed parallel static-analysis receipts R17 and R18 at revision 7ffdf49aaac052625e282dd447fb77d7ead3a71e. This pass did not reopen the proprietary firmware bytes or reproduce the static analysis; it independently checked the package mapping against the manufacturer's original datasheet. Engineering reconstruction and exact donor identity remain provisional.

## Candidate mapping

[Infineon TC1796 datasheet](https://www.infineon.com/assets/row/public/documents/10/49/infineon-sak-tc1796-256f150e-be-ds-en.pdf), printed pp.19,24,27,50, visually inspected. The following ledger separates reported firmware evidence from silicon capabilities.

| Peripheral | Signal | GPIO | Ball | Evidence |
|---|---|---|---|---|
| SSC0 | SLSO0 | dedicated | AE14 | engineering_descriptor |
| SSC0 | SLSO1 | dedicated | AC15 | engineering_descriptor |
| SSC0 | SLSO2 | P2.2 | D3 | engineering_descriptor |
| SSC0 | SLSO3 | P2.3 | D2 | engineering_descriptor |
| SSC0 | SLSO4 | P2.4 | D1 | engineering_descriptor |
| SSC0 | SLSO5 | P2.5 | C1 | engineering_descriptor |
| SSC0 | SLSO6 | P2.6 | B1 | engineering_descriptor |
| SSC0 | MTSR0 | dedicated | AF15 | silicon_capability |
| SSC0 | MRST0 | dedicated | AE15 | silicon_capability |
| SSC0 | SCLK0 | dedicated | AF14 | silicon_capability |
| SSC0 | SLSI0 | dedicated | AD15 | silicon_capability |
| SSC1 | software_select | P7.2 | U4 | engineering_static_call |

Parallel R17 reports 29 configuration records, ten associated with SSC0 and nineteen with SSC1; seven distinct SSC0 select candidates occur in the decoded records. R18 reports a software selection path associated with P7.2 in the engineering image, while the production-candidate image only corroborates the generic GPIO helper convention. No proof that the production SSC1 path uses that pin. P7.2 also has an ADC multiplexer alternate function; active mux and electrical destination are not independently established. Do not infer selection polarity, target IC, number of populated devices or actual physical wiring.

Five SSC0 select balls overlap the earlier SSC1 silicon-capability ledger because these lines are shared; six dedicated SSC0 balls plus P7.2 are new, increasing the union of recorded GPIO/SSC candidate balls from 14 to 21. No physical net was promoted. No active firmware or board target changed. CAN node mapping remains unresolved; the newly found SPI evidence is not CAN evidence.

## Next evidence gate

Named peripheral associations and exact hardware revision, independently corroborated against PCB connectivity. No complete schematic acquired.

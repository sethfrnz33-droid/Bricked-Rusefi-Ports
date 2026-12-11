# N54 R9 — exact GPTA register semantics

Date: 2026-12-10 local. Reviewed parallel static-analysis receipt R10 at 9fbf2a92773c735624c1c798f80ec77ca55bd6fb and earlier R8–R9 receipts. Underlying firmware bytes were not reopened in this pass; no runtime test or physical output test.

## Independent primary-document cross-check

Infineon TC1796 User's Manual V2.0, 2007-07, [accessible text mirror](https://www.scribd.com/document/406582703/tc1796-um-v2-0-2007-07-pdf), volume 1 register overview and volume 2 section 24.3.8, printed pp.24-175–24-179: GPTA0 GTCCTRn base 0xF0001900, stride 8, n=0–31. Thus the previously recovered descriptor addresses resolve to the exact TC1796 registers below, no longer dependent on a related TC1161 register listing.

| Register | Address | Read field |
| --- | --- | --- |
| GPTA0 GTCCTR28 | 0xF00019E0 | OUT, bit 15 |
| GPTA0 GTCCTR26 | 0xF00019D0 | OUT, bit 15 |

The manual defines bit 15 as timer-cell output state in both capture and compare mode (printed pp.24-176 and 24-179). It is not a sampled timer count. Earlier parallel R8 reports a GPIO-input bit XOR with this extracted bit. Taken together, the local code is consistent with comparison of GPIO readback and internal timer output state. Exact function identity, fault response, active runtime path and physical wiring remain unresolved. Do not derive a board configuration or output behavior from this observation.

Parallel R10 reports matching descriptor offsets in two image versions, and clarifies that a second pointer write clears the table slot rather than selecting a different table. This is reviewed reported evidence, not an independent reproduction in this pass. Engineering image interpretation remains provisional.

Official [Infineon manual listing](https://www.infineon.com/gated/tc1796-um-v2.0-2007-07_35d5c1e3-e1ad-4d82-a8f3-d9b6a2fa2595) requires login. PDF mirror retrieval for page screenshot failed; exact register and field definitions were checked in the full manual's HTML text mirror, cross-referencing its register overview and both mode descriptions.

## Status

Four prior GPIO candidates, two confirmed peripheral-register identities, zero verified external signal mappings or physical MCU-to-PCB nets. No complete schematic found. Existing physical routing tracker remains unchanged. No new production board configuration, firmware or release status.

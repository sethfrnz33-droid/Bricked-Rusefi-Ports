# N54 R11 — independent peripheral-function corroboration

Date: 2026-12-10 local. Search focused on physical ASIC identification and independent service evidence for the SPI functions reported by prior firmware analysis. No newly verified board nets or exact ASIC markings.

## N54 service references

| Function | Diagnostic evidence | Strength / limits |
|---|---|---|
| Knock interface | 2AB5 / P16A4 | 2010 335i N54 service search result explicitly describes knock-chip SPI timeout and monitoring. |
| Multiple-output-stage interface | 2AB6 / P16A5 | 2012 335is N54 service index identifies the multiple-output-stage module. N52K service entry explicitly names SPI; the N54 SPI association is also supported by the prior engineering A2L receipt, not independently proven by the N54 service excerpt alone. |
| Wideband bank 2 interface | 2C42 / P3023 | 2011 335is N54T service search result names WRAF-IC SPI communication. |
| Wideband bank 1 interface | Prior A2L receipt | Separate bank-one diagnostic candidate; N52 service code P3022 is a comparator, not an N54-specific independent confirmation. |

Sources:
- [2010 N54 2AB5](https://charm.li/BMW/2010/335i%20Coupe%20%28E92%29%20L6-3.0L%20Turbo%20%28N54%29/Repair%20and%20Diagnosis/A%20L%20L%20%20Diagnostic%20Trouble%20Codes%20%28%20DTC%20%29/Testing%20and%20Inspection/Manufacturer%20Code%20Charts/2AB5/)
- [2012 N54 diagnostic index](https://lemon-manuals.la/BMW/2012/335is%202D%20Coupe/Repair%20and%20Diagnosis%20%28Single%20Page%29/Quick%20Lookups/DTC%20Index%20-%20Diagnostics%20%28N54%29/Self-Diagnostics%20DTCS/)
- [2011 N54T P3023](https://charm.li/BMW/2011/335is%20Coupe%20%28E92%29%20L6-3.0L%20Turbo%20%28N54T%29/Repair%20and%20Diagnosis/A%20L%20L%20%20Diagnostic%20Trouble%20Codes%20%28%20DTC%20%29/Testing%20and%20Inspection/P%20Code%20Charts/P3023/)
- [N52K 2AB6 comparator](https://charm.li/BMW/2009/328i%20Sedan%20%28E90%29%20L6-3.0L%20%28N52K%29/Repair%20and%20Diagnosis/A%20L%20L%20%20Diagnostic%20Trouble%20Codes%20%28%20DTC%20%29/Testing%20and%20Inspection/Manufacturer%20Code%20Charts/2AB6/)
- [N52 P3022 comparator](https://charm.li/BMW/2006/330i%20Sedan%20%28E90%29%20L6-3.0L%20%28N52%29/Repair%20and%20Diagnosis/A%20L%20L%20%20Diagnostic%20Trouble%20Codes%20%28%20DTC%20%29/Testing%20and%20Inspection/P%20Code%20Charts/P3022/)

Search-index excerpts available; direct full-page retrieval of N54 service references failed. Exact MSD80 versus MSD81 assignment is not established by model/year alone.

## Revision distinction

[COBB ROM identification reference](https://cobbtuning.atlassian.net/wiki/plugins/viewsource/viewpagesrc.action?pageId=481099799) reports N54 MSD80 identifiers beginning 0044DC0 and MSD81 identifiers beginning 0044CC0. Use as software identification clues only; do not identify hardware solely from a calibration string.

## Evidence ledger

Four logical peripheral endpoints recorded separately from the candidate pin list. These do not establish four separate IC packages, four distinct chip selects, use of SSC1 for every device, specific chip part numbers or a shared bus topology. No new physical net assignments; existing 14 candidate pin entries unchanged. No schematic acquired or firmware tested. Next useful evidence is readable package markings on a labeled donor and continuity corroboration, or an actual internal circuit drawing.

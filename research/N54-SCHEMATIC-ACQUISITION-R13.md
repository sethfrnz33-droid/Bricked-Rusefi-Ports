# R13 — BMW internal schematic comparator and N54 acquisition leads

Date: 2026-12-10 local. A different gasoline ECU's internal design drawing was located, not a new TriCore or N54 schematic.

## Actual internal circuit drawing

[Public forum attachment 253421](https://nam3forum.com/forums/filedata/fetch?id=253421) is a ten-page component-level drawing whose title blocks identify BMW AG and MS_S65_C3. Visually inspected PDF pages 1, 3, and 8; the overall architecture, processor core, and high-side circuitry are actual circuit drawings rather than vehicle harness diagrams. The page 8 title block is dated 04/09/03. The PDF text mentions Motorola MPC/PPC and FPGA; do not add as a TC17 target. Exact production ECU correspondence is unverified. [Attachment 253420](https://nam3forum.com/forums/filedata/fetch?id=253420) is a second ten-page document with very similar extracted content and the same design designation; not assumed identical or independent.

The eight functional groups in the overview cover power, core electronics, communication, analog inputs, digital inputs, high-side drivers, low-side drivers, and auxiliary digital circuitry. This provides a useful example of the coverage expected from an internal BMW schematic. ATIC35 is explicitly shown as an output-stage IC on page 8, contradicting unsupported generic search descriptions that treat it as a power-management/watchdog ASIC. No evidence establishes this device's use on N54. Only bibliographic metadata and links retained; no third-party drawing copied into the repository. Exact document provenance and redistribution permission unverified.

## N54-specific acquisition leads

- [AutoCodeWorks repair catalog](https://www.autocodeworks.com/ecu-repair-manuals) explicitly lists MSD80 N54/N54T, MSD81 and a combined MSD80/MSD81/MSD85 entry. [Library description](https://www.autocodeworks.com/auto-blog/autocodeworks-ecu-repair-manuals-library-guide) describes account-based repair resources. Actual N54 schematics are not publicly displayed; completeness and revision coverage require confirmation before purchasing access.
- [Electronic Repair Egypt](https://www.electronicrepairegypt.com/ecu-repair-manual) advertises a closely matching list. Similar wording may indicate shared source material, not independent documentation. [Library description](https://www.electronicrepairegypt.com/auto-tuning-blog/ecu-repair-manuals-cars-trucks-library) describes circuit diagrams and support requests. No account or purchase made.
- [Pico Technology N53 repair thread](https://picoauto.com/support/viewtopic.php/topic13611.html?t=13611), May 2016, reports W644B markings on six power transistors and an R050 marking on a separate component. This is an N53 comparator, not a verified N54 BOM. The thread points to the previously known E90Post tracing project, not an independently recovered netlist.
- [MSD80 original-file index](https://auto-remap.com/original-files/car/bmw/3-series/siemens-msd80/) advertises 273 file entries across BMW 3 Series MSD80 applications. Count is a supplier claim and not an N54-only count or proof of full flash images. No bytes downloaded or validated.

Searches for MSD80/MSD81 paired with the drawing's VISULA and internal sheet naming conventions yielded no matching N54 drawing. Generic AI-generated ASIC descriptions and uncorroborated repair tables were excluded.

## Status and next gate

Existing 44 signal records and 14 GPIO/SSC candidates remain unchanged, zero physical MCU net assignments verified. Seek revision-specific core, interface and output schematics or labeled donor imagery. Do not infer N54 connections from the older BMW schematic. No new board target, firmware build, or hardware test.

# N54 R23 — cross-version SPI record correspondence

Reviewed parallel static-analysis R25 at revision 8a342de27f9fa16f0485af7113d3ef5126874c43. Underlying binaries were not independently reopened or executed this pass. Reported evidence matches eight distinct SSC0 configuration records across the production-candidate and engineering-candidate images by their leading fields and callback presence. Five distinct select correspondences result:

| Engineering select | Production select | Matched records |
|---|---|---|
| 0 | 3 | 2 |
| 1 | 6 | 1 |
| 2 | 7 | 1 |
| 3 | 4 | 2 |
| 4 | 5 | 2 |

The prior receipt also reports matching paired-handler instruction sequences and instance indexing in both images, strengthening the functional relationship of production selects 4 and 5. Two additional engineering records lack a matching production SSC0 entry under this criterion. This is a firmware-record correspondence, not proof of physical revision changes, removed devices or external ASIC identities.

Fresh searches in English, German and Russian for MSD80/MSD81 wideband controller markings did not locate a reliable device identification. BMW's [Engine Electronics IPO training document](https://device.report/m/1e21d0d6d5f7787f7c13c49f2b551f3fa925f89890085aa92b11865817b50fec.pdf), printed pages 26 and 31, was visually inspected. The diagrams show vehicle-level connections to the DME, not the internal component netlist. They cannot resolve the paired handler's external function.

Added an eight-row cross-version evidence ledger with every external device and physical connection explicitly unknown. Existing 31-ball map (19 production-supported, 14 engineering-supported, eight silicon-only) remains unchanged. No new physical connection, full schematic, executable modification or hardware test. Next acceptance gate is a matching software symbol or independent component-level evidence; do not use these correspondences as production board configuration.

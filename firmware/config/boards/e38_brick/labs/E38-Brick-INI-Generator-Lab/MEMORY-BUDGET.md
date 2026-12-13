# E38 offline configuration memory inventory

2026-12-12: the generated offline schema and transport sources were inspected again. The independent INI verifier passed all 16 checks. All 146 manifest entries of E38-Brick-Git-Import.zip were SHA-256 verified (archive SHA-256 61331f80eaab4108cebc1e8f4d3e52a7abb33480e4e6718a24debcf93dfb50bd).

| Item | Bytes | Basis |
| --- | ---: | --- |
| persistent_config_s | 17680 | generated size assertion and page size |
| TunerStudio output block | 2248 | generated INI ochBlockSize; wire size, not necessarily a separate RAM allocation |
| Offline ts_stream | 2608 | Clang PowerPC ELF32 symbol size |
| Nested transport | 544 | included in ts_stream, not additional |
| Upstream channel scratch buffer | 1054 | default blockingFactor 1024 + 30, if no override |
| Existing RAM lab reserved stack | 4096 | lab convention, not a full RTOS stack budget |

For illustration, allocating one persistent config, one offline stream, one default scratch buffer and the lab stack separately totals 25438 bytes, leaving 7330 bytes out of nominal 32768-byte CALRAM. This excludes channel base members, staging bytes, any additional configuration copies, other data, code if resident in RAM, and additional stacks. Do not sum protocol page sizes as if they were independent allocations. This is not a measured complete firmware footprint. The full linker map, external RAM mapping and physical validation are still required.

No ECU writes, hardware configuration changes or flash image were made.

# Bricked — powered by rusEFI

Factory hardware. Unleashed firmware.

This repository is the firmware-only home for BrickECU's OEM TriCore TC17 ports. It is not the stock-ROM analysis or emulator asset repository.

## Board targets

| Board | Processor | Status |
| --- | --- | --- |
| EDC17CP14 Brick | TC1796 | In development; bring-up only |
| MSD80 Brick | TC1796 | Hardware research |
| MSD81 Brick | TC1796 | Hardware research |

## Current development scope

One shared rusEFI TriCore platform, one repository, separate ECU and hardware-revision build targets. Retain the EDC17CP14 diesel target and all existing diesel development evidence; continue CP14 integration without expanding to additional diesel board targets for now. Prioritize gasoline ECU schematic and firmware-reference research for new targets (MSD80, MSD81, MED17.1, MSV80 and other verified TC17 variants). Keep the full candidate catalog and CP20 research as reference; CP20 is deferred, not an active build. Do not duplicate the shared CPU port or engine code by fuel type. No new board is claimed to build until its own configuration and full firmware are verified.

## Port roadmap

**182 identified candidate ECU model labels:** 1 in bring-up, 2 in hardware research, 179 candidates not started; no complete firmware builds or hardware-validated releases.

[Full ECU progress matrix](PORTS.md) · [Machine-readable catalog](ports.csv)

## Hardware and firmware research

[ECU evidence tracker (all 182 models)](research/ECU-EVIDENCE.md) · [Evidence CSV](research/ecu-evidence.csv)

Initial catalog screening: 39 schematic/repair-document leads, 7 board/repair-reference leads, 93 model-listed firmware leads; no newly acquired or validated binaries.

## Layout

Use the normal rusEFI layout: `firmware/config/boards/<ecu>_brick/` for board-specific configuration and hardware revision selection, and `firmware/hw_layer/ports/tricore/` for shared CPU support. Keep engine controllers, tuning, configuration generators, dependencies and regression tests. No unrelated board release targets or GitHub Actions. No OEM ROMs, EEPROM dumps, research archives or compiler archives.

Upstream baseline: rusEFI `55ea77163faa065711d3ff8e4772213676cc0a52`. Preserve all upstream license notices and GPL-3.0 obligations.

**Development status:** no complete flashable rusEFI TC17 build has been verified. No ECU installation or production use is supported yet.

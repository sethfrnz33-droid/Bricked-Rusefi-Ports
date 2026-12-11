# N54 internal sensor evidence and engineering documentation — R6

Date: 2026-12-10 local. No complete PCB schematic or verified MCU net acquired in this pass.

## New internal board functions

BMW WDS N54 engine description, [DME section](https://wds.psjr.org/en/e90/zinfo/FB-110001-A06.htm), identifies three sensors physically on the MSD80 board:

| Function | Evidence | MCU pin or device |
| --- | --- | --- |
| ECU internal temperature | Component thermal monitoring | Unknown |
| Ambient pressure | Altitude/mixture correction | Unknown |
| Supply voltage | Terminal 87 supply monitoring | Unknown |

These are distinct from external coolant, MAP and rail pressure inputs. WDS does not identify IC part numbers, ADC channels, bus protocols or reference voltages. MSD81 equivalent functions require independent confirmation. Six records added to the routing tracker: three documented MSD80 functions and three unconfirmed MSD81 counterparts.

## New engineering-document acquisition lead

[MSD80 engineering package listing](https://ecuflashfiles.com/damos/bmw-135i-335i-535i-n54-continental-msd80-winols-a2l-hex-damos-official-funktionsrahmen/) advertises a EUR 59 bundle (catalog 752642, listed 2026-12-08) with software function descriptions and measurement definitions for multiple software identifiers. Exact named documents include 4DC3310S.pdf, 80B3710S.pdf, 4DC3700S_52707x1e_application_export.pdf and associated A2L definitions. The detailed listing claims six PDFs, whereas its headline claims eleven; contents, provenance and licensing not independently verified. Listed HEX files are predominantly approximately 0.57–0.60 MB text files, including a dummy-data file. This does not establish full flash contents. No purchase or download performed. These are software engineering references, not a demonstrated PCB netlist.

[Cartesian MSD80 archive](https://cartesianecu.com/files/continental/msd80/) also lists hardware/software identifiers, including 0044DC0I880SIFD2S for E90/E91 335i, but mixes ECU families; cross-check against [COBB ROM identifier documentation](https://cobbtuning.atlassian.net/wiki/plugins/viewsource/viewpagesrc.action?pageId=481099799). No bytes or authenticity verified.

## Other photo leads and exclusions

[Motor-Talk post 27, 2023-02-01](https://www.motor-talk.de/forum/e60-motor-startet-nicht-cas-ews-fehler-bitte-um-hilfe-t7399551.html?page=2) reports side-by-side MSD80 and MSD81 photos. The thread concerns an N53 donor, so it cannot establish N54 routing; attachment images were not retrieved in this pass. Bench connector diagrams and generic repair tables do not establish internal MCU connectivity.

Next gate remains an authorized full schematic or labeled donor board inspection and unpowered continuity evidence. Software documentation may assist identification of logical signals but cannot alone prove physical wiring. No board firmware or progress stage changed.

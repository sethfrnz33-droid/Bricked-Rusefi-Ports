# Bricked TC17 ECU roadmap and progress

Updated 2026-12-10 (local project date).

**182 candidate ECU model labels**, 1 in bring-up, 2 in hardware research, 179 not started, 0 verified full firmware builds, 0 hardware-validated releases.

This is a researched seed inventory, not an exhaustive worldwide catalogue or compatibility claim. Model labels are counted once, even when multiple MCU variants are reported. A listed processor is a catalog pairing; exact silicon stepping, PCB revision, memory layout and device drivers must be verified independently. TCU, body modules, non-TC17 platforms (including E38 PowerPC and AURIX TC2xx/TC3xx), and unidentified families are outside this roadmap. Commercial catalog evidence is not proof of runtime support. Only board directories already present in this repository are actual development targets; remaining rows are candidates, not build targets.

## Shared platform

| Milestone | Evidence / status |
| --- | --- |
| TC1796 compiler and native probe | Previously verified native GCC 13.4.1 TC1.3 compile and relocatable link |
| Synthetic RAM execution | Previously passed 12/12 checks per recorded QEMU run; no physical reset implied |
| rusEFI utility / ABI | Previous isolated library tests passed 16/16, 35 size and 1,588 offset assertions for an existing generated config; not a CP14 INI |
| ChibiOS | Previous cooperative synthetic test completed 2,000 lifecycles and 6,000 switches per run; real IRQ/preemption and production port remain outstanding |
| New public repo | Initial reference and RAM bring-up sources imported; remaining RTOS/utility tests and upstream core import pending |
| Complete engine application / ECU hardware | Not verified |

Technical status above is based on recorded results from the existing CP14 development project, not a fresh build in this repository. No percentage is assigned without a measured denominator. Board milestones: identify MCU/revision → verify internal routing → build board config and HAL → native full firmware → bench validation → release.

## Active boards

| Board | State | Next gate |
| --- | --- | --- |
| EDC17CP14 Brick | Bring-up | Complete upstream integration, production CPU/HAL, board-specific config and bench validation |
| MSD80 Brick | Hardware research | Validate MCU-to-driver routing and board revision; no native board build |
| MSD81 Brick | Hardware research | Validate independent PCB and MCU-to-driver routing; no native board build |

## All catalogued candidates

Each row denotes a potential **Bricked** board family; multiple processor listings require separate revision-level evaluation.

| ECU manufacturer | Potential board | Reported MCU(s) | Progress | Evidence |
| --- | --- | --- | --- | --- |
| Bosch | BMSMP Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | BMSX Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C06 Brick | TC1766 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C08 Brick | TC1766 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C10 Brick | TC1796 / TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C11 Brick | TC1766 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C18 Brick | TC1766 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C19 Brick | TC1792 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C41 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C42 Brick | TC1767 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C43 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C46 Brick | TC1767 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C49 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C50 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C53 Brick | TC1767 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C54 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C55 Brick | TC1767 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C56 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C57 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C59 Brick | TC1767 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C60 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C64 Brick | TC1767 / TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130), [V](https://vfengineering.com/pages/vf-dealer-tool-1-ecu-list) |
| Bosch | EDC17C66 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C69 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C72 Brick | TC1782 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Bosch | EDC17C74 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C76 Brick | TC1793 | Candidate — No port work verified | [B](https://www.microtronik.com/support/hexprogeculist/BMW) |
| Bosch | EDC17C79 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17C84 Brick | TC1782 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP01 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP02 Brick | TC1766 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP04 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP05 Brick | TC1796 / TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP06 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP07 Brick | TC1766 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP09 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP10 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP11 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP14 Brick | TC1796 | Bring-up — Native probe/RAM tests; full integration pending | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP15 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP19 Brick | TC1766 | Candidate — No port work verified | [H](https://www.microtronik.com/support/hexprogeculist) |
| Bosch | EDC17CP20 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP22 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP24 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP42 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP44 Brick | TC1797 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Bosch | EDC17CP45 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP47 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP48 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP49 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP52 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP54 Brick | TC1793 / TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP55 Brick | TC1793 | Candidate — No port work verified | [H](https://www.microtronik.com/support/hexprogeculist) |
| Bosch | EDC17CP57 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP58 Brick | TC1767 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP60 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP65 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CP74 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CV42 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CV52 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17CV56 Brick | TC1767 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17U1 Brick | TC1766 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | EDC17U5 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | M17.8.7 Brick | TC1762 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | ME17.1.6 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | ME17.2 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | ME17.4.5 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | ME17.4.6 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | ME17.5.6 Brick | TC1767 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Bosch | ME17.5.20 Brick | TC1767 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | ME17.5.24 Brick | TC1724 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Bosch | ME17.5.26 Brick | TC1724 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Bosch | ME17.7 Brick | TC1796 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Bosch | ME17.7.8 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | ME17.7.20 Brick | TC1782 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Bosch | ME17.8.3 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | ME17.8.5 Brick | TC1762 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | ME17.9.1 Brick | TC1796 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Bosch | ME17.9.11 Brick | TC1762 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Bosch | ME17.9.20 Brick | TC1782 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | ME17.9.23 Brick | TC1724 | Candidate — No port work verified | [H](https://www.microtronik.com/support/hexprogeculist) |
| Bosch | ME17.9.62 Brick | TC1724 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Bosch | MED17.0.1 Brick | TC1767 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.1 Brick | TC1796 / TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.1.1 Brick | TC1796 / TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.1.6 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.1.11 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.1.21 Brick | TC1793 | Candidate — No port work verified | [V](https://vfengineering.com/pages/vf-dealer-tool-1-ecu-list) |
| Bosch | MED17.1.27 Brick | TC1793 | Candidate — No port work verified | [V](https://vfengineering.com/pages/vf-dealer-tool-1-ecu-list) |
| Bosch | MED17.1.61 Brick | TC1793 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Bosch | MED17.2 Brick | TC1766 / TC1767 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.2.2 Brick | TC1767 / TC1796 / TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.3 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.3.3 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.3.4 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.3.5 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.4 Brick | TC1766 / TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.4.2 Brick | TC1767 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.4.4 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.5 Brick | TC1766 / TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130), [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Bosch | MED17.5.1 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.5.2 Brick | TC1767 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.5.5 Brick | TC1766 / TC1767 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130), [V](https://vfengineering.com/pages/vf-dealer-tool-1-ecu-list) |
| Bosch | MED17.5.20 Brick | TC1766 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.5.21 Brick | TC1782 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.5.25 Brick | TC1782 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.7.1 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.7.2 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.7.3 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.7.3.1 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.7.5 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.8.2 Brick | TC1767 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Bosch | MED17.8.3 Brick | TC1797 | Candidate — No port work verified | [H](https://www.microtronik.com/support/hexprogeculist) |
| Bosch | MED17.8.31 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.8.32 Brick | TC1793 | Candidate — No port work verified | [H](https://www.microtronik.com/support/hexprogeculist) |
| Bosch | MED17.8.33 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.9.3 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.9.7 Brick | TC1767 | Candidate — No port work verified | [H](https://www.microtronik.com/support/hexprogeculist) |
| Bosch | MED17.9.8 Brick | TC1767 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.9.9 Brick | TC1793 | Candidate — No port work verified | [H](https://www.microtronik.com/support/hexprogeculist) |
| Bosch | MED17.9.52 Brick | TC1782 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MED17.9.63 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MEDC17.9 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MEDG17.0 Brick | TC1797 | Candidate — No port work verified | [H](https://www.microtronik.com/support/hexprogeculist) |
| Bosch | MEG17.9.13 Brick | TC1762 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Bosch | MEV17.2 Brick | TC1796 | Candidate — No port work verified | [B](https://www.microtronik.com/support/hexprogeculist/BMW) |
| Bosch | MEV17.2.2 Brick | TC1767 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MEV17.4 Brick | TC1766 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MEV17.4.6 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MEVD17.2 Brick | TC1797 | Candidate — No port work verified | [B](https://www.microtronik.com/support/hexprogeculist/BMW) |
| Bosch | MEVD17.2.2 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MEVD17.2.3 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MEVD17.2.4 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MEVD17.2.5 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MEVD17.2.6 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MEVD17.2.7 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MEVD17.2.8 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MEVD17.2.9 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MEVD17.2.G Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MEVD17.2.H Brick | TC1797 | Candidate — No port work verified | [B](https://www.microtronik.com/support/hexprogeculist/BMW) |
| Bosch | MEVD17.2.P Brick | TC1797 | Candidate — No port work verified | [B](https://www.microtronik.com/support/hexprogeculist/BMW) |
| Bosch | MEVD17.4.2 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MEVD17.4.4 Brick | TC1793 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Bosch | MEVD17.8.4 Brick | TC1797 | Candidate — No port work verified | [B](https://www.microtronik.com/support/hexprogeculist/BMW) |
| Delphi | CRD3.10 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Siemens / Continental | EMS2208 Brick | TC1767 | Candidate — No port work verified | [H](https://www.microtronik.com/support/hexprogeculist) |
| Siemens / Continental | EMS2302 Brick | TC1724 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Siemens / Continental | EMS2511 Brick | TC1791 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Siemens / Continental | EMS3110 Brick | TC1766 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Siemens / Continental | EMS3120 Brick | TC1738 | Candidate — No port work verified | [H](https://www.microtronik.com/support/hexprogeculist) |
| Siemens / Continental | EMS3155 Brick | TC1782 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Siemens / Continental | EMS3180 Brick | TC1738 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Siemens / Continental | MSD80 Brick | TC1796 | Research — Connector evidence; internal mapping pending | [B](https://www.microtronik.com/support/hexprogeculist/BMW) |
| Siemens / Continental | MSD81 Brick | TC1796 | Research — Connector/PCB evidence; internal mapping pending | [B](https://www.microtronik.com/support/hexprogeculist/BMW) |
| Siemens / Continental | MSD81.2 Brick | TC1796 | Candidate — No port work verified | [B](https://www.microtronik.com/support/hexprogeculist/BMW) |
| Siemens / Continental | MSD85 Brick | TC1796 | Candidate — No port work verified | [B](https://www.microtronik.com/support/hexprogeculist/BMW) |
| Siemens / Continental | MSD85.4 Brick | TC1796 | Candidate — No port work verified | [B](https://www.microtronik.com/support/hexprogeculist/BMW) |
| Siemens / Continental | MSD87 Brick | TC1796 | Candidate — No port work verified | [B](https://www.microtronik.com/support/hexprogeculist/BMW) |
| Siemens / Continental | MSV80 Brick | TC1796 | Candidate — No port work verified | [B](https://www.microtronik.com/support/hexprogeculist/BMW) |
| Siemens / Continental | MSV90 Brick | TC1796 | Candidate — No port work verified | [B](https://www.microtronik.com/support/hexprogeculist/BMW) |
| Siemens / Continental | PCR2.1 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Siemens / Continental | SDI3 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Siemens / Continental | SDI4 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Siemens / Continental | SDI6 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Siemens / Continental | SDI6.1 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Siemens / Continental | SID208 Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Siemens / Continental | SID305 Brick | TC1766 | Candidate — No port work verified | [H](https://www.microtronik.com/support/hexprogeculist) |
| Siemens / Continental | SID307 Brick | TC1767 | Candidate — No port work verified | [H](https://www.microtronik.com/support/hexprogeculist) |
| Siemens / Continental | SID309 Brick | TC1767 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Siemens / Continental | SID310 Brick | TC1791 | Candidate — No port work verified | [H](https://www.microtronik.com/support/hexprogeculist) |
| Siemens / Continental | SID807 Brick | TC1796 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Siemens / Continental | SID807-EVO Brick | TC1797 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Siemens / Continental | SIM2K-240 Brick | TC1767 | Candidate — No port work verified | [E](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130) |
| Siemens / Continental | SIM2K-241 Brick | TC1767 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Siemens / Continental | SIM2K-250 Brick | TC1782 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Siemens / Continental | SIM2K-251 Brick | TC1782 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Siemens / Continental | SIM2K-253 Brick | TC1782 | Candidate — No port work verified | [F](https://cmd.flashtec.ch/index.php/boot-mode-tricore) |
| Siemens / Continental | SIMOS12.1 Brick | TC1797 | Candidate — No port work verified | [V](https://vfengineering.com/pages/vf-dealer-tool-1-ecu-list) |
| Siemens / Continental | SIMOS12.2 Brick | TC1797 | Candidate — No port work verified | [V](https://vfengineering.com/pages/vf-dealer-tool-1-ecu-list) |
| Siemens / Continental | SIMOS18.1 Brick | TC1791 | Candidate — No port work verified | [V](https://vfengineering.com/pages/vf-dealer-tool-1-ecu-list) |
| Siemens / Continental | SIMOS18.10 Brick | TC1791 | Candidate — No port work verified | [V](https://vfengineering.com/pages/vf-dealer-tool-1-ecu-list) |
| Temic | DDEC6 Brick | TC1796 | Candidate — No port work verified | [H](https://www.microtronik.com/support/hexprogeculist) |

## Source key

- [E: https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130](https://www.evc.de/en/product/bsl/ecu.asp?filtertyp=&sel=BSL130)
- [H: https://www.microtronik.com/support/hexprogeculist](https://www.microtronik.com/support/hexprogeculist)
- [B: https://www.microtronik.com/support/hexprogeculist/BMW](https://www.microtronik.com/support/hexprogeculist/BMW)
- [F: https://cmd.flashtec.ch/index.php/boot-mode-tricore](https://cmd.flashtec.ch/index.php/boot-mode-tricore)
- [V: https://vfengineering.com/pages/vf-dealer-tool-1-ecu-list](https://vfengineering.com/pages/vf-dealer-tool-1-ecu-list)

Update progress only with a source commit and reproducible test or hardware evidence. Keep private OEM binaries, proprietary drawings and research archives outside the public firmware repository.

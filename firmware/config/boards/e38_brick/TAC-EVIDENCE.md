# E38 Brick R16 — TAC companion evidence

2026-12-12 local project date. Evidence only; no hardware access, fabricated companion responses, protection changes, or flash operations.

## Candidate companion identity

- The E38 ETC research thread reports a photographed chip with mask marking 1M34C and identifies it as an MC9S12C32 (HCS12). [Reported board evidence](https://pcmhacking.net/forums/viewtopic.php?p=133357).
- [NXP mask errata](https://www.nxp.com/docs/en/errata/MSE9S12C32_1M34C.htm) confirms the marking is applicable to MC9S12C32 and several related C/GC/Q devices. Thus the mask is useful family-level evidence, not unique proof of an exact part or of the operator's PCB.
- The MC9S12C32 is a 16-bit MCU with 32 KiB flash, 2 KiB RAM and SPI. [Manufacturer product family](https://www.nxp.com/products/S12C).
- A conflicting HC08 claim appears in the E39A discussion; the HCS12 candidate has stronger supporting evidence, but physical confirmation on the exact target revision remains outstanding.
- NXP erratum MUCts03403 concerns stale transmit behavior during particular slave SPI disable/re-enable conditions. Do not infer that observed first-word anomalies necessarily represent protocol fields. PWM shutdown-related errata also exist; retain OEM companion firmware and independent shutdown behavior.

## Exact main-image evidence

The operator's PCM Hammer PHZ archive was reopened locally. ZIP CRC checks passed; main image length is 2,097,152 bytes and SHA-256 is 5b41a5922ea019704da06da5bf836f101cd0aac9f379fbc1767ef6e043d990cd. The archive references slave OS 12605899 and slave calibration 12605912, with neither corresponding image included.

A fresh read-only byte occurrence count also found these identifiers in the actual main image:

| Identifier | ASCII decimal | Unsigned 32-bit big endian | Unsigned 32-bit little endian |
| --- | ---: | ---: | ---: |
| Main OS 12614088 | 1 | 4 | 0 |
| Slave OS 12605899 | 3 | 3 | 0 |
| Slave calibration 12605912 | 3 | 3 | 0 |

These are literal occurrences, not proven live identity checks or proof of the contents of the slave. No offsets, stock firmware bytes or customer identifiers are published. The main-image hash and original archive remained unchanged.

Fresh regression reruns: seven QSPI inventory unittest methods and three passive capture unittest methods passed. Actual main-image QSMCM inventory reproduced 543 static candidate accesses. No SPI capture or confirmed device routing is available.

## Independent port evidence

The EpicEFI E38 developer reported a running engine and no slave issues on December 5, 2026; the discussion also reports reducing tune size from approximately 38 KB to 22 KB to fit the target. [Developer's public post](https://www.reddit.com/r/LSSwapTheWorld/comments/1ydmd0v/i_ported_standalone_ecu_firmware_to_an_e38/). The post does not publish the companion link implementation, and the reported simple link has not been independently verified. It does not establish safety-equivalent behavior for another implementation.

## Remaining evidence gates

Confirm the actual chip marking and passive SPI capture on the stock isolated bench ECU with throttle motor disconnected, identify routing from physical evidence, and compare repeated captures. Do not assume a successful packet exchange proves throttle supervision. Keep diagnostic builds non-actuating until independent protection and failure behavior are established. No flash readiness or decoded companion protocol is claimed.

## R17 — QSPI clock configuration candidate inventory

Added a bounded static scan of direct halfword stores to the QSPI control register SPCR0, using local constant propagation. Actual OS 12614088 PHZ passed its main-image manifest hash and size checks. Nine candidate store sites, eight with unknown/conflicting constant data, one with recoverable configuration: master, normal output mode, SPI mode 1, configured width 16 bits, system-clock divisor 32. This is not proof of active settings, TAC routing, actual transfer width (BITSE can select 8 bits), or absolute SCK frequency. No protocol payloads or locations published.

Reference: MPC561RM rev 1.2, §15.6.1.1 and tables 15-13/15-14, §15.6.5.2 (https://www.nxp.com/docs/en/data-sheet/MPC561RM.pdf). Indexed reference text verified; screenshot retrieval unavailable.

Local tests: seven unittest methods passed, including all 65,536 SPCR0 field combinations. Both source blob hashes match the local tested files. Reproduce from board directory with `python -m unittest -v test_qspi_clock_inventory` and `python qspi_clock_inventory.py /path/to/read.phz`. No physical IO, stock modification, protection changes, or flash-readiness claim.

## R19 — local QSPI transport and remaining companion evidence

Added an injected-register-model internal loopback transport, with 1–32 word queues, bounded polling, completion index checks, mode/halt fault detection, stale completion handling and mismatch detection. No physical register binding or external TAC frames. Timeout is not a hardware abort; discard/reset the isolated model. Local UBSan host tests passed 1,024 combinations and 14 negative/status cases. ELF32 big-endian PowerPC compilation produced 788 bytes text, zero data/BSS, no unresolved non-null symbols; all three remote source hashes matched tested files. No native runtime or actual TAC exchange established.

Reproduce from repository root: `g++ -std=c++17 -Wall -Wextra -Werror -O2 -fsanitize=undefined -Ifirmware/hw_layer/ports/mpc5xx firmware/config/boards/e38_brick/qspi_loopback_test.cpp -o /tmp/qspi-test && /tmp/qspi-test`. Reference MPC561RM chapter 15, tables 15-17/18; indexed text accessed.

Reviewed existing independent research receipt: https://github.com/sethfrnz33-droid/E38-RusEFI-Port/blob/c2d719f32721d3bb88ca8f3a2a268096bbd90c2b/docs/spi-receive-record-execution-r75.json reports 256 synthetic receive-record runs, 155,392 retired instructions and 537 distinct instruction addresses. Not a live capture and exact OS equivalence to operator's firmware not verified. These are historical reported counts, not new test executions.

Public E38 slave binary collection: https://pcmhacking.net/forums/viewtopic.php?p=133353 (post by antus dated May 30, 2025). The attachment requires forum permissions; contents and availability of matching OS 12605899 and calibration 12605912 not verified. Same thread describes independent slave throttle supervision. PCM Hammer developer thread https://pcmhacking.net/forums/viewtopic.php?t=9349 reports main OS obtains slave segment identities and CVNs via SPI. Exact EpicEFI implementation not accessible. No verified compatible external TAC protocol; no claim of companion completion or flash readiness.

## R20 — matching companion OS located in PCM Hammer

The operator PHZ was reopened and its manifest and readme inspected: slave OS 12605899 and slave calibration 12605912 are external library references, not embedded firmware. PCM Hammer's developers confirm that the PHZ format deliberately supports such references (https://pcmhacking.net/forums/viewtopic.php?start=20&t=9349). The public PCM Hammer source at a8c8d9cbadd9eb3e7c4aabdcdaa3302bcf56ebd6 contains the matching OS:
https://github.com/PcmHammer/PcmHammer/blob/a8c8d9cbadd9eb3e7c4aabdcdaa3302bcf56ebd6/SlaveLibrary/12605899.bin

Fetched the actual binary via GitHub at that immutable revision, decoded base64 and checked the resulting bytes. Length 26,752 bytes; Git blob 62a7111053aea693972eccfe678c2cef58743cd8; all 256 byte values present, two literal ASCII decimal occurrences of its own part number and two unsigned 32-bit big-endian occurrences, no little-endian occurrences. This corroborates file identity but is not OEM authentication, complete slave flash, or proof of compatibility. The matching calibration 12605912.bin returned 404 at both the pinned revision and develop; no equivalent calibration inferred or substituted. An external archive listing also corroborates the main/slave part-number combination but requires restricted download access and does not establish that the slave images are included (https://ecu-firmware-files.ru/resources/12614088-12614232-12614218-12614317-12616059-12614095.6970/).

The upstream library resolver searches a SlaveLibrary folder next to the executable and falls back to its embedded archive; source: https://github.com/PcmHammer/PcmHammer/blob/a8c8d9cbadd9eb3e7c4aabdcdaa3302bcf56ebd6/Apps/PcmLibrary/Package/SlaveLibrary.cs . No OEM binary bytes copied into this repository. No actual TAC transaction trace, companion implementation, or flash readiness established. The exact OS is now available for offline research while preserving OEM throttle supervision.

## R21 — companion segment format cross-check

Fetched three actual upstream library binaries at pinned PCM Hammer commit a8c8d9cbadd9eb3e7c4aabdcdaa3302bcf56ebd6 and checked their byte lengths and literal part-number occurrences. Matching OS 12605899 and reference OS 12625892 each contain 26,752 bytes, two ASCII and two big-endian integer ID occurrences; reference calibration 12629150 contains 1,536 bytes, one occurrence of each ID representation. Reference files are not substitutes for the target calibration. The matching OS exceeds the reported 26,624-byte raw OS segment by 128 bytes, consistent with a distinct library/programming representation but not proof of its exact header structure. Source for raw segment sizes and format distinction: https://pcmhacking.net/forums/viewtopic.php?p=133346 . The same OS paired with a different calibration (12605916) is publicly documented at https://pcmhacking.net/forums/viewtopic.php?p=139393 ; do not infer interchangeability. Exact 12605912 still not retrieved.

Added read-only slave_library_audit.py to check PHZ references against loose local files, report SHA-256 and candidate identity evidence, and reject missing/mismatched segments. Expected sizes are reference observations, not a universal E38 file format or authentication rule. Three unittest methods passed locally; both source hashes verified remotely. Actual operator PHZ references were correctly recovered by the tool using an empty local library directory; upstream binary checks were separately performed using GitHub bytes. No ECU access, programming, protocol implementation or safety compatibility validation. No OEM bytes published. Run from the board directory: python -m unittest -v test_slave_library_audit ; python slave_library_audit.py read.phz /path/to/SlaveLibrary .

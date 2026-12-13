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

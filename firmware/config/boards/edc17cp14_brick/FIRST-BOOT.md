# EDC17CP14 Brick — first physical boot milestone (2026-12-12)

Scope: standalone startup, stable supplies/reset, CAN startup announcement; no engine-control or actuator operation. The existing application/ADC/ISO-TP work is not a dependency for this milestone.

## Actual baseline
The archived CP14-timed-CAN virtual-reset.elf (SHA256 818735531a1249414bbae4e8b75b354e49daf96ea39c5fabb658027c58eb606b) passed its archive checksums. ELF has a single RX segment (6600 bytes) at A0000000; payload is 6536 bytes in instruction scratchpad. Both stored stock iROM variants have identical primary/secondary boot-header bytes, despite 11732 differing bytes elsewhere. Both have zero-filled first 16 KiB and the same stock alternate boot entry. This is a concrete mismatch between the virtual-loader entry and stock export, not proof of actual latched boot mode.

Ran the unchanged archived ELF three times on recovered routed timed QEMU SHA256 f58ef8669beba063fec67330b810a9215a5f6a65eb0b1d2fa9eb23d4c763a644, 6.25/10/15 MHz fixed diagnostic clocks, watchdog-time=on, explicit ELF loader, no RAM seeds or SPI captures, no CAN requests. Every case reaches modeled CAN initialization and then resets on internal watchdog expiry. Each trace has zero WDT_CON0 writes, zero SSC writes, zero CAN TX, one prewarning, one reset request; QMP confirms guest-reset, despite process exit zero. No NMI option exists in this recovered executable. Receipt SHA256 2c9ce31c981121eb0bf685ce749dc4e19cc924ab4606a80f570c45cba143cce8. The guest is request-driven and does not implement an unsolicited startup announcement. No physical timings or actual boot verified.

## First boot integration scope
Reuse the previously source-tested startup, RAM/CSA, clock/CAN preparation and supervisor components from the research repository, rather than extending the old virtual CAN fixture as though it were production firmware. The combined native watchdog fixture uses virtual timing and the SSC-supervised fixture has synthetic replies; neither proves CY320 acceptance. The real build must preserve hardware supervision, fail closed on initialization errors, and leave actuator loads disconnected. Qualification requires authentic read-only boot/flash configuration evidence and an independent stock restore path, followed by actual isolated bench startup and CAN observation. Do not treat an emulator exit code or mock reply as approval to flash.

No firmware image, physical flash change, or protection change was made in this pass.

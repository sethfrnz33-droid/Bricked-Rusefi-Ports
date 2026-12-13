# E38 Brick — stock bench baseline

Operator-reported PCM Hammer CLI build 2026-12-11 20:45:37, OpenDIAG J2534, CAN 500 kbit/s, stock OS 12614088. Test performed December 12, 2026 local time.

- Stock Kernel-E38.bin (3204 bytes, MD5 DE3626DE41B76F872CFFE7C248B904C7) uploaded and reported running.
- Six firmware checksums and six CVNs passed.
- All 46 reported flash sector CRC comparisons matched, covering the complete 2 MiB main image, including boot and parameter sectors.
- Kernel exit initially reported an unexpected response. A subsequent independent stock identification command succeeded, establishing normal diagnostic responsiveness.
- Flash chip reported AMD 29BDD160G.
- Stock identification returned SWMI 09 = 12605899 and SWMI 10 = 12605912, consistent with the original package references.
- No erase or programming operation was requested.

This is evidence for the upstream stock RAM kernel and the main flash baseline only. It is not a hardware test of our callable routine, proof of the TAC SPI protocol, a complete secondary flash backup, or proof of throttle safety compatibility. The exact secondary calibration binary remains missing. No customer identifiers, access credentials or raw kernel bytes are retained here.

## Stock diagnostic sweep

Operator-supplied log: 256 identifiers requested, 43 positive responses, 213 unsupported. Independent parsing counted 43 unique positive identifiers. C9 and CA repeat the expected companion part numbers 12605899 and 12605912. C0 returned 12605900 and CC returned 12579969; their meanings are unverified. D9 returned NB and DA returned AB; revision interpretation is unverified. No internal SPI traffic or calibration binary was exposed. No customer identifiers or raw diagnostic trace retained. This does not validate a custom kernel or companion compatibility.

## Physical CAN controller evidence

Independent parsing of the operator's verification log confirmed 46 matching sectors spanning 2,097,152 bytes; the local stock image SHA-256 is 5b41a5922ea019704da06da5bf836f101cd0aac9f379fbc1767ef6e043d990cd. Static inspection of the logged upstream kernel transfer contains repeated PowerPC instruction patterns for accesses to CAN-A interrupt flags and mailbox 1, consistent with NXP MPC561RM table B-14. This identifies CAN-A as the controller used by the stock kernel; it does not constitute a dynamic instruction trace or establish ownership of any mailbox for our code. The upstream kernel was physically exercised; our replacement was not. Remaining release blockers are independently verified RAM ownership, initialization and reset/exit behavior, and hardware validation with actuators disconnected. No raw transfer data or credentials retained.

## Exact operator-supplied kernel binary

Local binary inspection: 3204 bytes, MD5 de3626de41b76f872cffe7c248b904c7 (matches physical verification log), SHA-256 c2170de5e33c11f916536bccd57847c18305ad67bccc21dd217717d06a266150. Big-endian PowerPC entry begins with a relative branch to the following instruction; the following two instructions initialize r1 explicitly. This confirms the upstream entry establishes its own stack, not the same startup assumptions as our generic laboratory linker. The initial stock stack value differs from the laboratory stack-top setting. Static inspection alone cannot establish stack bounds, shutdown behavior, peripheral state or RAM ownership. No proprietary kernel bytes or personal data committed. No upload-ready image produced.

## R34 — exact stock binary startup/exit analysis

Disassembled the supplied 3,204-byte binary locally with LLVM's big-endian PowerPC disassembler. Reconfirmed MD5 de3626de41b76f872cffe7c248b904c7 and SHA-256 c2170de5e33c11f916536bccd57847c18305ad67bccc21dd217717d06a266150.

- Startup establishes an explicit stack, initializes a derived version value, and calls two peripheral routines before entering a CAN polling loop. The startup stack address lies beyond the uploaded code/data interval; the transfer footprint is therefore not the full RAM working-set bound.
- The receive dispatcher contains a terminal path which sends a one-byte 0x98 payload and then branches to itself, rather than returning to its caller. The actual bench log shows exactly this payload on the normal-mode request, followed by successful stock identification in the next session. Thus the unexpected-response message is consistent with the supplied binary; the mechanism and timing by which stock execution resumes are still unverified.
- Static analysis also identifies startup writes to the QSPI control and queue regions, plus a completion-status polling loop. A QSPI snapshot taken after this initialization cannot be assumed to represent factory runtime configuration or the TAC exchange. The purpose of this transfer and the secondary MCU safety contract remain unverified.

These are static observations cross-checked against the operator's real bench log, not dynamic execution of the stock binary. Do not copy its peripheral writes or terminal loop into an independent diagnostic without verifying state ownership, side effects and recovery. No proprietary code bytes, security credentials or customer identifiers committed. No custom upload or hardware execution performed.

## R35 — correct startup-only QSPI interpretation

Rechecked the local operator-provided binary (MD5 de3626de41b76f872cffe7c248b904c7) against its disassembly. The entry's second peripheral call is also the target of the unconditional loop back-edge after CAN handling and the conditional idle back-edge. It is therefore called repeatedly in the polling loop, not only once during startup. The routine touches QSPI configuration and transmit/command regions and waits for completion; it also accesses the system watchdog service register. The independent startup includes an MPC561-specific interrupt-state instruction (EID, SPR 81), which is absent from the generic lab startup. NXP MPC561RM section 3.9.10.1 documents EID semantics. Sources: https://www.nxp.com/docs/en/data-sheet/MPC561RM.pdf ; https://pcmhacking.net/forums/viewtopic.php?t=9349 .

Implication: a QSPI snapshot from the running PCM Hammer kernel is not evidence of the normal stock runtime companion protocol. Replaying its periodic transfer or treating it as the TAC runtime compatibility contract is unjustified. The current custom diagnostic plan needs revision: obtain a documented OEM-compatible companion interface or observe the stock runtime without replacing that interface. Do not treat the existing kernel's exit response as proof of reset mechanics. No changes to operational firmware, no kernel upload or physical tests performed in R35.

## R36 — open-source upstream kernel and exact-board RAM cross-check

Reviewed FL0WL0W/KernelMPC561 at b45eea7e525a739da8153825fe7175280a51f531 (GPL-3.0). Its separate external-RAM image and CALRAM work areas differ from our small internal-RAM laboratory image. Its README and startup/linker source describe explicit loader prerequisites, polling watchdog service, and bootloader re-entry. The README specifically identifies the periodic QSPI target as ON20845-007, not the TAC MCU; this is upstream attribution, not a physical identification of the device on the operator's PCB. Do not infer a TAC compatibility contract from it.

Independently disassembled the exact operator stock main image (SHA-256 recorded above) using LLVM objdump. Its boot code at 0x398–0x3B4 loads the paired ROM table entries at 0x298A and 0x298E and writes them to the memory-controller register pair. Their values agree with the upstream external RAM mapping (128 KiB at 0x00240000). This is direct static evidence for the exact stock OS, not a live RAM test or proof that the loader will grant exclusive ownership.

Build prerequisites: confirmed that the upstream EmbeddedIOServices repository now contains HardwareAbstractions/MPC56x/include/MPC56xCANService.h, HardwareAbstractions/MPC56x/src/MPC56xSPIService.cpp and include/ISPIService.h. The target preset requires CMake 4.0+ and the upstream LLVM fork with RCPU support. The current build environment has CMake 3.31.6 and Clang 17; an actual compiler probe rejects -mcpu=rcpu, and git ls-remote fails DNS resolution in the local runtime. A full upstream target build is therefore not verified. Its published firmware includes flash erase/program operations and is not a read-only diagnostic. No upstream operational code copied, no changes to ECU firmware or hardware, no custom upload-ready binary generated. Prioritize a supported RCPU build environment and a non-actuating, read-only diagnostic variant before any bench execution; retain watchdog and TAC protections.

Sources: https://github.com/FL0WL0W/KernelMPC561/tree/b45eea7e525a739da8153825fe7175280a51f531 and https://github.com/FL0WL0W/EmbeddedIOServices .

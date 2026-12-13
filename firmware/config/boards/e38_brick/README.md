# E38 Brick — powered by rusEFI

Initial independent MPC5xx PowerPC port component; not a TriCore target. Target MCU family: Motorola MPC561, 32 KiB CALRAM, two TPU3 units, three TouCAN controllers. External flash and board revision must be verified independently. No board clock frequency or connector pin mapping is assumed.

The native timebase component is read-only. It does not initialize clocks, enable outputs, alter watchdogs, configure peripherals, write flash, or supply a complete rusEFI application. Keep the secondary throttle MCU and its existing safeguards outside this initial target.

## Reproduce (from repository root)

```sh
P=firmware/hw_layer/ports/mpc5xx
B=firmware/config/boards/e38_brick
g++ -I"$P" -std=c++17 -Wall -Wextra -Werror -O2 "$B/test.cpp" -o /tmp/e38-test
/tmp/e38-test
clang++ --target=powerpc-none-eabi -mcpu=generic -I"$P" -ffreestanding -fno-exceptions -fno-rtti -Os -Wall -Wextra -Werror -c "$B/native.cpp" -o /tmp/e38-native.o
ld.lld -m elf32ppc -r /tmp/e38-native.o -o /tmp/e38-linked.o
readelf -h /tmp/e38-linked.o
readelf -Ws /tmp/e38-linked.o
size /tmp/e38-native.o
```

2026-12-12: local Clang 17 cross-compile and relocatable link passed, ELF32 big-endian PowerPC, 316 bytes text, no initialized data/BSS or undefined non-null symbols. Host tests passed 100,042 conversion cases plus counter rollover and zero-frequency rejection. Target instruction execution and actual clock frequency remain unverified. Conversion is a bounded 32-bit tick interval reference implementation, not a measured real-time scheduler.

Next dependencies: verify MPC561 compiler instruction subset and startup/memory layout; integrate rusEFI time API and RTOS or minimal scheduler with measured RAM; validate ADC and CAN drivers against actual board routing; establish timing hardware and independent bench validation. No flashable binary or full upstream integration yet.

Reference: https://www.nxp.com/products/MPC561

## R2 — freestanding runtime

Adds startup section copy/zero primitives, inactive-stack watermark measurement and a fractional-carry uptime accumulator. These are callable runtime components, not reset entry assembly or a complete interrupt/RTOS implementation. Caller owns valid section bounds, stack inactivity and synchronization. The clock rate must be supplied, and update intervals exceeding UINT32_MAX ticks are rejected without mutating state.

From the repository root:

```sh
P=firmware/hw_layer/ports/mpc5xx
B=firmware/config/boards/e38_brick
g++ -I"$P" -std=c++17 -O2 -Wall -Wextra -Werror -fsanitize=undefined,address "$P/runtime.cpp" "$B/runtime_test.cpp" -o /tmp/e38-runtime-test
/tmp/e38-runtime-test
clang++ --target=powerpc-none-eabi -mcpu=generic -I"$P" -ffreestanding -fno-exceptions -fno-rtti -Os -Wall -Wextra -Werror -c "$B/native.cpp" -o /tmp/e38-native.o
clang++ --target=powerpc-none-eabi -mcpu=generic -I"$P" -ffreestanding -fno-builtin -fno-exceptions -fno-rtti -fno-unwind-tables -Os -Wall -Wextra -Werror -c "$P/runtime.cpp" -o /tmp/e38-runtime.o
ld.lld -m elf32ppc -r /tmp/e38-native.o /tmp/e38-runtime.o -o /tmp/e38-combined.o
size /tmp/e38-runtime.o /tmp/e38-combined.o
readelf -h /tmp/e38-combined.o
readelf -Ws /tmp/e38-combined.o
```

2026-12-12 verified locally: 70,129 new host test cases (129 memory/stack, 70,000 uptime), plus rollover, invalid rate and interval-boundary assertions; ASan/UBSan reported no errors. Previous 100,042 conversion cases rerun successfully. Clang 17/LLD relocatable link: 628 bytes new text, 944 bytes combined text, zero data/BSS in these objects and no undefined non-null symbols. This excludes caller-owned state, application stack and the rest of rusEFI. Exact source blob hashes compared against locally tested files. No PowerPC runtime execution or real hardware validation in this pass; no physical startup sequence, interrupt vectors or firmware image produced.

## R3 — RAM-only linked startup experiment

An executable ELF32 big-endian PowerPC image with a 16-byte aligned stack, explicit BSS initialization and C++ entry. The experiment assumes CALRAM is already mapped at 0x003f8000 and instruction-fetchable; it is not the actual hardware reset entry and does not establish those mappings. Data is loaded at its run address by the lab loader. No flash image, physical MCU register writes or ECU I/O.

Reproduce from the repository root (Clang/LLD 17, GNU readelf and Python 3):

```sh
P=firmware/hw_layer/ports/mpc5xx
B=firmware/config/boards/e38_brick
F="--target=powerpc-none-eabi -mcpu=generic -ffreestanding -fno-builtin -fno-pic -fno-exceptions -fno-rtti -fno-unwind-tables -fno-asynchronous-unwind-tables -Os -Wall -Wextra -Werror"
clang++ $F -I"$P" -c "$B/ram_main.cpp" -o /tmp/e38-ram-main.o
clang --target=powerpc-none-eabi -mcpu=generic -c "$B/ram_start.S" -o /tmp/e38-ram-start.o
clang++ $F -I"$P" -c "$P/runtime.cpp" -o /tmp/e38-ram-runtime.o
ld.lld -m elf32ppc -T "$B/ram_lab.ld" --gc-sections /tmp/e38-ram-start.o /tmp/e38-ram-main.o /tmp/e38-ram-runtime.o -o /tmp/e38-ram.elf
python3 "$B/verify_ram.py" /tmp/e38-ram.elf
size /tmp/e38-ram.elf
```

Verified 2026-12-12: ELF entry 0x003f8000, 1,016 bytes text, 4 bytes initialized data, 32 bytes BSS, 4 KiB reserved stack. The focused integer verifier executed 171 linked startup instructions to the C++ entry boundary, confirmed 32 poisoned BSS bytes cleared, boundary sentinels, initialized data and stack alignment. It does not execute the C++ payload. Negative link tests rejected a 30,000-byte retained BSS addition and an explicit init_array section; unsupported constructor/runtime section checks are not a general ABI conformance proof. R1 and R2 host tests rerun (100,042 and 70,129 cases passed). Native C++ execution, exception vectors, interrupt handling, actual reset mapping, clock setup and full rusEFI remain outstanding. No hardware readiness claimed.

CALRAM mapping reference: https://www.nxp.com/products/MPC561 (MPC561RM chapter 22).

## R4 — native integer exception context frame (offline)

Shared MPC5xx assembly saves/restores all 32 GPRs, CR, LR, CTR, XER, SRR0 and SRR1 in a 176-byte aligned frame. Header layout assertions compile on host and PowerPC. The MPC561 reference manual identifies external interrupt offset 0x500 and decrementer offset 0x900; these are constants only, not installed vectors (https://www.nxp.com/docs/en/data-sheet/MPC561RM.pdf, chapter 3). No C handler, FPU context, nested exceptions, interrupt acknowledge, MSR restoration semantics or physical exception entry is implemented. Capture and resume symbols are deliberately separate offline experiment entry points.

From repository root after R3 build:

```sh
P=firmware/hw_layer/ports/mpc5xx
B=firmware/config/boards/e38_brick
clang --target=powerpc-none-eabi -mcpu=generic -c "$P/exception_frame.S" -o /tmp/e38-frame.o
python3 "$B/verify_exception.py" /tmp/e38-frame.o
ld.lld -m elf32ppc -T "$B/ram_lab.ld" --gc-sections -u mpc5xx_lab_capture -u mpc5xx_lab_resume /tmp/e38-ram-start.o /tmp/e38-ram-main.o /tmp/e38-ram-runtime.o /tmp/e38-frame.o -o /tmp/e38-integrated.elf
python3 "$B/verify_ram.py" /tmp/e38-integrated.elf
size /tmp/e38-integrated.elf
```

Verified locally 2026-12-12: 1,024 randomized context round trips, 33,792 decoded instructions including the rfi boundary (no rfi state-transition semantics), register clobber/recovery and memory sentinels. Assembly object 136 bytes text; integrated RAM-only ELF 1,152 bytes text, 4 data, 32 BSS. R3 startup verifier passed again at 171 instructions. All three remote source blobs match local tested contents after removing a redundant Python semicolon and rerunning its tests. No real interrupt handling or scheduler, ECU actuation, physical execution or flash image claimed.

## R5 — cooperative tick scheduler

Fixed eight-slot, allocation-free event scheduler for one-shot and periodic non-actuating application work. Returns elapsed event counts and a ready mask, retains periodic phase across delayed polls, and exposes the next relative deadline. No callbacks are invoked. Arm delays are relative to the most recent successful poll (or begin); callers must poll before arming if time has advanced. All access must be serialized. Intervals greater than UINT32_MAX ticks are rejected without state/output changes. This is not a ChibiOS port, an interrupt driver or an engine output scheduler.

Reproduce from repository root:

```sh
P=firmware/hw_layer/ports/mpc5xx
B=firmware/config/boards/e38_brick
g++ -I"$P" -std=c++17 -O2 -Wall -Wextra -Werror -fsanitize=undefined "$P/scheduler.cpp" "$B/scheduler_test.cpp" -o /tmp/e38-scheduler-test
/tmp/e38-scheduler-test
clang++ --target=powerpc-none-eabi -mcpu=generic -I"$P" -ffreestanding -fno-builtin -fno-exceptions -fno-rtti -fno-unwind-tables -Os -Wall -Wextra -Werror -c "$P/scheduler.cpp" -o /tmp/e38-scheduler.o
ld.lld -m elf32ppc -r /tmp/e38-scheduler.o /tmp/e38-native.o /tmp/e38-runtime.o -o /tmp/e38-scheduler-combined.o
size /tmp/e38-scheduler.o /tmp/e38-scheduler-combined.o
readelf -Ws /tmp/e38-scheduler-combined.o
```

Verified locally 2026-12-12: 100,000 randomized scheduler rounds, 800,000 per-slot comparisons against an independent absolute-deadline reference, including wraparound, invalid input, maximum elapsed interval and periodic catch-up. UBSan clean. Native PowerPC object text 488 bytes; combined relocatable timebase/runtime/scheduler text 1,432 bytes, no unresolved non-null symbols or static data/BSS. Host scheduler instance 80 bytes, result 36 bytes; target instance footprint not measured. Remote Git blobs matched local tested files. No target runtime execution or hardware timing verification.

## Deployment direction — PCM Hammer

Operator selected PCM Hammer as planned E38 bench flashing tool. Upstream lists E38 read/write support: https://github.com/PcmHammer/PcmHammer/blob/develop/ReadMe.md . Keep the main firmware build independent of the flashing utility. Actual custom image acceptance, hardware revision, main-flash layout, stock backup integrity, secondary processor compatibility, and recovery are unverified. No flash packaging, protection changes or hardware writes in R5. The present RAM-only lab ELF is not a PCM Hammer image.

## R6 — decrementer timer layer

Adds native privileged DEC read/load instructions and a pure deadline planner. The decrementer counts in timebase ticks and requests an exception on transition from zero to all ones; loading N-1 schedules the transition after N ticks. See MPC561RM rev 1.2, system configuration and protection, decrementer register description: https://www.nxp.com/docs/en/data-sheet/MPC561RM.pdf . The plan caps idle and long intervals at a caller-selected maintenance interval (1 through 2^31 ticks). Actual board clock, pending exception delivery, rearm latency and interrupt ownership remain unverified. No timer is armed by existing RAM-only startup.

Reproduce from repository root:

```sh
P=firmware/hw_layer/ports/mpc5xx
B=firmware/config/boards/e38_brick
g++ -I"$P" -std=c++17 -Wall -Wextra -Werror -O2 -fsanitize=undefined "$B/timer_test.cpp" -o /tmp/e38-timer-test
/tmp/e38-timer-test
g++ -I"$P" -std=c++17 -Wall -Wextra -Werror -O2 -fsanitize=undefined "$P/scheduler.cpp" "$B/timer_scheduler_test.cpp" -o /tmp/e38-timer-scheduler-test
/tmp/e38-timer-scheduler-test
clang++ --target=powerpc-none-eabi -mcpu=generic -I"$P" -ffreestanding -fno-builtin -fno-exceptions -fno-rtti -fno-unwind-tables -Os -Wall -Wextra -Werror -c "$B/timer_native.cpp" -o /tmp/e38-timer-native.o
clang++ --target=powerpc-none-eabi -mcpu=generic -I"$P" -ffreestanding -fno-builtin -fno-exceptions -fno-rtti -fno-unwind-tables -Os -Wall -Wextra -Werror -c "$P/scheduler.cpp" -o /tmp/e38-scheduler.o
ld.lld -m elf32ppc -r /tmp/e38-timer-native.o /tmp/e38-scheduler.o -o /tmp/e38-timer-scheduler.o
size /tmp/e38-timer-native.o /tmp/e38-timer-scheduler.o
readelf -Ws /tmp/e38-timer-scheduler.o
```

Fresh local results: 100,049 timer-planner checks and 10,000 combined scheduler/planner simulation rounds passed, with late-poll catch-up, wraparound, long and idle deadlines tested. UBSan clean. PowerPC big-endian ELF32 relocatable objects linked; 68 bytes timer text, 556 bytes combined scheduler/timer text, zero static data/BSS and no unresolved non-null symbols. Four new source blobs and both reused scheduler source blobs matched locally verified hashes. These are host simulations and cross-compilation, not target execution or real interrupt integration. PCM Hammer remains the planned flashing utility; no flash image or hardware operation in this pass.

## R7 — SIU interrupt source selection

MPC561 regular mode exposes 16 priority positions; enhanced mode exposes 48. Implemented snapshot-based source selection from pending/mask banks, comparison with SIVEC, and decoding into external, USIU level and IMB source numbers. Register fields and priority ordering checked against MPC561RM rev 1.2 chapter 6, tables 6-3/6-4 and figures 6-15 through 6-17 (https://www.nxp.com/docs/en/data-sheet/MPC561RM.pdf), and NXP AN2472 (https://www.nxp.com/docs/en/application-note/AN2472.pdf). Indexed manufacturer excerpts were accessible; complete reference manual retrieval was unavailable.

The decoder assumes non-nested interrupt operation, no source in service, and an externally acquired coherent snapshot. SIVEC mismatch returns Inconsistent, not a dispatched handler. No active request returns None regardless of SIVEC. It ignores reserved pending/mask bits. No register reads/writes, masks, acknowledgment, SISR handling, vector installation, board-specific peripheral assignment or actual interrupt delivery. Scheduler linkage below is a relocatable object link, not runtime integration.

From repository root (using the R5 combined relocatable object):

```sh
P=firmware/hw_layer/ports/mpc5xx
B=firmware/config/boards/e38_brick
g++ -I"$P" -std=c++17 -O2 -Wall -Wextra -Werror -fsanitize=undefined "$P/siu_interrupt.cpp" "$B/siu_test.cpp" -o /tmp/e38-siu-test
/tmp/e38-siu-test
clang++ --target=powerpc-none-eabi -mcpu=generic -I"$P" -ffreestanding -fno-builtin -fno-exceptions -fno-rtti -fno-unwind-tables -Os -Wall -Wextra -Werror -c "$P/siu_interrupt.cpp" -o /tmp/e38-siu.o
ld.lld -m elf32ppc -r /tmp/e38-siu.o /tmp/e38-scheduler-combined.o -o /tmp/e38-siu-combined.o
size /tmp/e38-siu.o /tmp/e38-siu-combined.o
readelf -Ws /tmp/e38-siu-combined.o
```

Fresh local verification: 100,064 host cases passed (64 individual source positions and 100,000 random snapshots), including priority, masks, no pending source and inconsistent vector rejection. UBSan reported no errors. PowerPC cross-compile and relocatable link passed: 244 bytes new text, 1,676 bytes combined with R5 runtime/timebase/scheduler; zero static data/BSS and no unresolved non-null symbols. Three new remote source blobs matched local tested files exactly. No native interrupt dispatch execution, real board or flash validation. Next integrate a proven exception entry and timer service path, then peripheral-specific CAN and ADC handling.

## R8 — integrated timer service

The shared TimerService owns the fixed-capacity scheduler and validates the maintenance interval. Each successful service call reports elapsed events and the next decrementer reload. Invalid time intervals leave prior state and result unchanged; arm/cancel remain relative to the last successful service or begin. The native adapter samples the MPC5xx timebase and calls this service; it deliberately does not write DEC, install vectors, enable interrupts or invoke callbacks. The caller must serialize access and account for latency before programming a physical timer. The MPC561 reference manual (https://www.nxp.com/docs/en/data-sheet/MPC561RM.pdf, decrementer and timebase register descriptions) confirms the decrementer sign-transition behavior and timebase clock dependency; the actual board clock remains unverified.

From repository root (using the R7 combined relocatable object):

```sh
P=firmware/hw_layer/ports/mpc5xx
B=firmware/config/boards/e38_brick
g++ -I"$P" -std=c++17 -O2 -Wall -Wextra -Werror -fsanitize=undefined "$P/scheduler.cpp" "$P/timer_service.cpp" "$B/timer_service_test.cpp" -o /tmp/e38-service-test
/tmp/e38-service-test
F="--target=powerpc-none-eabi -mcpu=generic -ffreestanding -fno-builtin -fno-exceptions -fno-rtti -fno-unwind-tables -Os -Wall -Wextra -Werror"
clang++ $F -I"$P" -c "$P/timer_service.cpp" -o /tmp/e38-service.o
clang++ $F -I"$P" -c "$B/timer_service_native.cpp" -o /tmp/e38-service-native.o
ld.lld -m elf32ppc -r /tmp/e38-service.o /tmp/e38-service-native.o /tmp/e38-siu-combined.o -o /tmp/e38-service-combined.o
size /tmp/e38-service.o /tmp/e38-service-native.o /tmp/e38-service-combined.o
readelf -Ws /tmp/e38-service-combined.o
```

Fresh local results: 100,000 randomized service rounds, 800,000 slot comparisons against an independent absolute-deadline model, four maintenance limits, rollover, rejected intervals and invalid reinitialization. UBSan reported no errors. Clang 17 PowerPC build: 368 bytes service text, 84 bytes native adapter, 2,128 bytes combined relocatable text; zero static data/BSS and no unresolved non-null symbols. Host service instance 88 bytes, result 40 bytes; target object-instance sizes not measured. All four added source blobs matched the locally tested files. No target execution, real exception integration, hardware timer rearm, or full rusEFI build. PCM Hammer remains planned for eventual bench deployment.

## R9 — TouCAN frame codec

Shared MPC5xx CAN 2.0 frame-to-mailbox-word codec and native C-callable wrappers. Supports standard and extended IDs, data and remote frames, big-endian payload words, zero-padding and invalid ID/DLC rejection. Standard receive ID_LOW is not part of the identifier (it holds the full timestamp). The decoder accepts a stable mailbox snapshot; mailbox status/ownership, locking, timestamp handling, physical MMIO, initialization, bit timing and interrupts belong to a subsequent driver. DLC 9–15 is deliberately rejected rather than normalized. No CAN traffic is emitted.

Evidence: MPC561RM rev 1.2 chapter 16, message buffer structure and tables 16-1 through 16-7 (https://www.nxp.com/docs/en/data-sheet/MPC561RM.pdf; indexed excerpts available, PDF/screenshot retrieval failed). Existing E38 research fixtures: https://github.com/sethfrnz33-droid/E38-RusEFI-Port/blob/main/firmware/can_probe.c and https://github.com/sethfrnz33-droid/E38-RusEFI-Port/blob/main/firmware/can_extended_probe.c . Board CAN routing remains unverified.

Reproduce:

```sh
P=firmware/hw_layer/ports/mpc5xx
B=firmware/config/boards/e38_brick
g++ -I"$P" -std=c++17 -O2 -Wall -Wextra -Werror -fsanitize=undefined "$B/toucan_test.cpp" -o /tmp/e38-can-test
/tmp/e38-can-test
clang++ --target=powerpc-none-eabi -mcpu=generic -I"$P" -ffreestanding -fno-builtin -fno-exceptions -fno-rtti -Os -Wall -Wextra -Werror -c "$B/toucan_native.cpp" -o /tmp/e38-can.o
ld.lld -m elf32ppc -r /tmp/e38-can.o -o /tmp/e38-can-linked.o
size /tmp/e38-can-linked.o
readelf -h -Ws /tmp/e38-can-linked.o
```

Fresh local results: 136,864 host round trips (36,864 exhaustive standard ID/length/RTR combinations plus 100,000 seeded extended frames), two known register-word fixtures and invalid-input rejection. An initial incorrect expected extended ID_HIGH literal was corrected to 0xc6dd after independent arithmetic; the final test suite passed with UBSan enabled. Native relocatable ELF32 big-endian PowerPC object: 468 bytes text, zero static data/BSS, no unresolved non-null symbols. Three remote blobs matched local tested sources exactly. No native execution or physical CAN validation. PCM Hammer remains the planned flash tool; this is not a flashable firmware.

## R10 — TouCAN receive mailbox service

Bounded receive service over an injected 16-bit register provider: check IFLAG before CS, defer BUSY, read a locked full/overrun buffer, clear only its observed flag, and release via TIMER. Retains other flags and a simulated new frame queued until unlock. Standard timestamps retain 16 bits; extended timestamps retain eight. Unsupported DLC is consumed and reported malformed without modifying the caller's result. Unexpected mailbox states leave the flag pending for diagnosis. Caller owns an already configured receive buffer and exclusive controller access. No physical register provider, TX initiation, active CS writes or controller configuration. Clearing the observed flag before unlocking is a candidate ordering tested in a simplified model, not hardware-qualified timing.

References: MPC561RM rev 1.2, §§16.3.1, 16.4.4, 16.7.14 (https://www.nxp.com/docs/en/data-sheet/MPC561RM.pdf), and MPC561.C errata CDR_AR_1142 and adjacent TX/RX interaction and bus-off advisories (https://www.nxp.com/docs/en/errata/MPC561CCE.pdf). Active receive CS writes are avoided. Real TX/RX concurrency, stepping-specific errata, bus-off handling and timing remain outstanding. The reference manual indexed text was accessible but its page screenshot was unavailable; the errata page image was verified.

Reproduce from repository root:

```sh
P=firmware/hw_layer/ports/mpc5xx
B=firmware/config/boards/e38_brick
g++ -I"$P" -std=c++17 -O2 -Wall -Wextra -Werror -fsanitize=undefined "$B/toucan_rx_test.cpp" -o /tmp/e38-rx-test
/tmp/e38-rx-test
clang++ --target=powerpc-none-eabi -mcpu=generic -I"$P" -ffreestanding -fno-builtin -fno-exceptions -fno-rtti -Os -Wall -Wextra -Werror -c "$B/toucan_rx_native.cpp" -o /tmp/e38-rx.o
ld.lld -m elf32ppc -r /tmp/e38-rx.o -o /tmp/e38-rx-linked.o
size /tmp/e38-rx-linked.o
readelf -h -Ws /tmp/e38-rx-linked.o
```

Fresh local verification: 16,400 host cases plus invalid-slot rejection, covering all 16 mailbox indices, 16 code values, 16 DLC values, two ID formats and two modeled queued-frame conditions, plus empty-flag cases. UBSan clean. Removed a compiler-emitted memcpy by decoding directly into the output after DLC validation. Final native big-endian PowerPC relocatable text 728 bytes, zero static data/BSS, no unresolved non-null symbols. Three added source blobs and the existing R9 codec match the local tested Git blob hashes. No target runtime execution or actual CAN traffic; PCM Hammer deployment remains planned, no flashable image produced.

## R11 — CAN bit timing and first-flash preparation

The TouCAN timing planner calculates exact nominal bit rates from a supplied system clock, searches valid segment lengths and chooses the closest sample point, preferring more time quanta on ties. It uses single sampling, enforces at least ten system clocks per bit and avoids the prescaler-one/short phase-two case. See MPC561RM rev 1.2 §§16.3.3.1, 16.7.5–7 (https://www.nxp.com/docs/en/data-sheet/MPC561RM.pdf). Indexed manual text was accessible; page screenshots could not be retrieved. Board clock, propagation delay, oscillator tolerance and physical timing remain unverified. No configuration writes are performed.

Reproduce from repository root:

```sh
P=firmware/hw_layer/ports/mpc5xx
B=firmware/config/boards/e38_brick
g++ -I"$P" -std=c++17 -Wall -Wextra -Werror -O2 -fsanitize=undefined "$B/toucan_timing_test.cpp" -o /tmp/e38-timing-test
/tmp/e38-timing-test
clang++ --target=powerpc-none-eabi -mcpu=generic -I"$P" -ffreestanding -fno-builtin -fno-exceptions -fno-rtti -Os -Wall -Wextra -Werror -c "$B/toucan_timing_native.cpp" -o /tmp/e38-timing.o
ld.lld -m elf32ppc -r /tmp/e38-timing.o -o /tmp/e38-timing-linked.o
size /tmp/e38-timing-linked.o
readelf -Ws /tmp/e38-timing-linked.o
```

Local timing tests rerun: 10,661 passed, 700 bytes native text, zero static data/BSS, no unresolved non-null symbols. Added a read-only Python backup comparator and seven synthetic scenarios (matching, mismatch, truncated, uniform, empty, same file, missing file). These passed. All five new remote blobs exactly match local files. No target execution.

### First-flash gates

1. Acquire two independent main-flash reads from the same bench ECU; retain the identification/read logs, PCM Hammer version and ECU label/revision. Keep the original dumps privately and unchanged.
2. Compare size (expected 2 MiB for the targeted main flash), SHA-256 and byte equality using the read-only script. This cannot prove independent acquisition, completeness of the ECU backup, correct checksums or valid firmware.
3. Verify exact board/OS memory layout, image integrity requirements, preservation of existing protection and secondary processor compatibility; establish a proven restore path before writing a custom image.
4. First candidate is a non-actuating bench diagnostic firmware; no engine outputs or installed vehicle test. Produce and qualify an actual flash-format image separately from the RAM-only lab ELF. Confirm startup, watchdog behavior and CAN diagnostic connectivity on isolated hardware before further expansion.

Run from the board directory: `python audit_read.py read1.bin read2.bin` and `python -m unittest -v test_audit_read`.

As of 2026-12-12 the PCM Hammer develop README lists E38 read/write and boot sector support, but not clone, segment, recovery or slave writes (https://github.com/PcmHammer/PcmHammer/blob/develop/ReadMe.md). Main flash read/write support is not proof that a custom OS is accepted or recoverable. Actual read not supplied yet, no stock checksums verified, no flash-ready image produced, and no hardware writes performed. The audit result always reports flash_ready=false by design.

## R12 — integrated RAM diagnostic and PHZ audit

The new diagnostic entry combines startup-state checks, uptime, timer service, SIU snapshot selection, CAN frame codec and CAN bit-timing calculation in one synthetic, non-actuating application. A six-bit result mask of 0x3f represents all six checks passing. The new freestanding memcpy/memset helpers resolve the compiler-generated calls found during the integrated link. The build still assumes an existing CALRAM mapping; it is neither a reset-bootable image nor a PCM Hammer package. No MMIO, interrupt enable, CAN traffic, flash writes or watchdog changes in the diagnostic entry.

Reproduce from repository root (Clang/LLD 17):

```sh
P=firmware/hw_layer/ports/mpc5xx
B=firmware/config/boards/e38_brick
D=$(mktemp -d)
F="--target=powerpc-none-eabi -mcpu=generic -ffreestanding -fno-builtin -fno-pic -fno-exceptions -fno-rtti -fno-unwind-tables -fno-asynchronous-unwind-tables -Os -Wall -Wextra -Werror"
for x in runtime scheduler siu_interrupt timer_service; do clang++ $F -I"$P" -c "$P/$x.cpp" -o "$D/$x.o"; done
clang++ $F -I"$P" -c "$B/diagnostic_main.cpp" -o "$D/diag.o"
clang --target=powerpc-none-eabi -mcpu=generic -ffreestanding -fno-builtin -fno-pic -fno-unwind-tables -Os -Wall -Wextra -Werror -c "$B/lab_memory.c" -o "$D/memory.o"
clang --target=powerpc-none-eabi -mcpu=generic -c "$B/ram_start.S" -o "$D/start.o"
ld.lld -m elf32ppc -T "$B/ram_lab.ld" --gc-sections "$D/start.o" "$D/diag.o" "$D/runtime.o" "$D/scheduler.o" "$D/siu_interrupt.o" "$D/timer_service.o" "$D/memory.o" -o "$D/diagnostic.elf"
python3 "$B/verify_ram.py" "$D/diagnostic.elf"
size "$D/diagnostic.elf"
readelf -Ws "$D/diagnostic.elf"
gcc -O2 -fno-builtin -fsanitize=undefined -Dmemcpy=lab_memcpy -Dmemset=lab_memset -c "$B/lab_memory.c" -o "$D/host_memory.o"
g++ -std=c++17 -O2 -Wall -Wextra -Werror -fsanitize=undefined -I"$P" "$B/diagnostic_main.cpp" "$B/diagnostic_test.cpp" "$P/runtime.cpp" "$P/scheduler.cpp" "$P/siu_interrupt.cpp" "$P/timer_service.cpp" "$D/host_memory.o" -o "$D/host_diag"
"$D/host_diag"
(cd "$B" && python3 -m unittest -v test_audit_phz)
```

Local verification on 2026-12-12: six diagnostic checks, two negative startup fixtures and 257 memory-helper length cases passed under UBSan on the host. Integrated ELF32 big-endian PowerPC link passed using previously built component objects; 3,044 bytes text, 4 initialized data, 32 BSS, 4 KiB reserved stack, no unresolved non-null symbols. R3 startup subset verifier passed again (171 instructions); it stops before C++ execution. No native C++ execution or physical bench validation claimed. Five new remote source blobs matched local tested files exactly.

New `audit_phz.py` checks the version-one package manifest, controller type, main image size, archive CRC and manifest SHA-256, and reports missing slave references separately. Ten synthetic package scenarios passed. Applied to the operator-provided E38 OS 12614088 package: main image integrity passed, both referenced slave images absent, independent read not verified. Original package unchanged; no OEM bytes uploaded to the repository. Use `python3 audit_phz.py path/to/read.phz`. The tool never declares flash readiness or validates OEM firmware checksums.

PCM Hammer documentation: https://github.com/PcmHammer/PcmHammer/blob/develop/ReadMe.md . E38 developer discussion cautions against changing OS until slave handling is established: https://pcmhacking.net/forums/viewtopic.php?p=139467 . Outstanding gates: independently acquired matching main-flash read, board/revision and boot compatibility, secondary-processor compatibility, proven recovery, native diagnostic execution and correct flash image qualification. No flash-ready image produced.

## R13 — execute the integrated PowerPC diagnostic

Added a bounded, offline integer instruction-subset runner for the R12 RAM-only ELF. Run `python3 "$B/execute_diagnostic.py" "$D/diagnostic.elf"` after the R12 build, with Python assertions enabled and GNU readelf installed. It loads the actual big-endian ELF segments, poisons unloaded CALRAM, starts at the linked entry, enforces executable ranges and restricts stores to BSS and reserved stack. It stops at the linked lab stop symbol and checks the result, zeroed startup variables, restored stack pointer and untouched RAM gap. Unsupported instructions trap; CR summary-overflow and hardware exception/peripheral behavior are not modeled. This is a new focused interpreter, not an independent full MPC561 emulator or hardware qualification.

Verified locally against R12 diagnostic ELF SHA-256 `2c6b013662a653fad05f5dff40825973a46ae76300f6bae8c6c784b31a366ae3`: normal execution result 0x3f, all six checks passed; 8,162 instructions, 641 distinct PCs, 294 stores, 368 bytes maximum observed stack depth (including startup frame). Negative initialized-data fixture result 0x3e as expected; 8,146 instructions, 625 distinct PCs, 294 stores, same stack depth. Host diagnostic suite and original 171-instruction startup check also reran successfully. Runner Git blob `35ee5d7c9b6fae4ebc405421501986014df091ef` matches locally tested source. No actual clock, watchdog, interrupt, CAN controller or engine outputs accessed. No stock firmware modifications or flash image generated. The supplied PHZ archive was reopened, CRC passed, and confirmed to contain only the main image plus manifest/readme; no slave image or independent second read supplied. Remaining gates include physical reset/board mapping, independent backup, secondary MCU compatibility and verified restore path.

## R14 — secondary processor research, stock-image inventory

The public E38 ETC research thread describes an HCS12-family motor-control processor supervising throttle control and linked to the main CPU over SPI (https://pcmhacking.net/forums/viewtopic.php?t=8932). A later E39A discussion calls the E38 slave HC08 (https://pcmhacking.net/forums/viewtopic.php?p=140009); exact silicon identity for this board is therefore not confirmed. PCM Hammer developers warn that slave OS/calibration compatibility matters (https://pcmhacking.net/forums/viewtopic.php?t=9349). EpicEFI developer reports successful engine operation but the actual link implementation was not accessible: https://www.reddit.com/r/LSSwapTheWorld/comments/1ydmd0v/i_ported_standalone_ecu_firmware_to_an_e38/ .

New read-only qspi_inventory.py verifies main-image size and manifest hash and inventories candidate direct-address accesses to the QSMCM window, using a narrow bounded aligned-PPC constant scan inspired by the existing E38 lab peripheral_scan.py. No transmitted words or device response assumptions are produced. Seven synthetic unit tests passed locally; both remote source blobs match local tested files.

Actual uploaded OS 12614088 main-image SHA-256 5b41a5922ea019704da06da5bf836f101cd0aac9f379fbc1767ef6e043d990cd: 543 candidate accesses (command RAM 197 writes, receive RAM 68 reads, transmit RAM 184 writes and 1 read, control/status 47 reads and 27 writes, other QSMCM 2 reads and 17 writes). These counts are static candidates, not executed transactions. Raw data may decode as instructions; indirect addressing, aliases and unsupported instructions are outside this scan. No chip-select or device identity inference. Slave OS 12605899 and calibration 12605912 are referenced but absent in the PHZ. No OEM bytes or customer identifiers committed.

Reproduce from board directory: `python3 -m unittest -v test_qspi_inventory` and `python3 qspi_inventory.py /path/to/read.phz`. Next evidence requirement: actual chip marking and passive stock-ECU SPI capture on an isolated bench with throttle motor disconnected; compare real transactions without synthesizing responses or changing existing protections. No companion protocol, physical compatibility or flash readiness claimed.

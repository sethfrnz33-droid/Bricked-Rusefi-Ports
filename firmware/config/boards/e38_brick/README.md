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

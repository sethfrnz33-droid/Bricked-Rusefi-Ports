#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Offline callable ABI experiment only; not a PCM Hammer kernel or upload tool.
set -euo pipefail
B=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
P=$(cd -- "$B/../../../hw_layer/ports/mpc5xx" && pwd)
D=$(mktemp -d)
trap 'rm -rf -- "$D"' EXIT
CXX=${CXX_PPC:-clang++}
CC=${CC_PPC:-clang}
LD=${LD_PPC:-ld.lld}
F=(--target=powerpc-none-eabi -mcpu=generic -ffreestanding -fno-builtin -fno-pic -fno-unwind-tables -fno-asynchronous-unwind-tables -Os -Wall -Wextra -Werror)
for x in runtime scheduler siu_interrupt timer_service; do
    "$CXX" "${F[@]}" -fno-exceptions -fno-rtti -I"$P" -c "$P/$x.cpp" -o "$D/$x.o"
done
for x in callable_diagnostic callable_harness; do
    "$CXX" "${F[@]}" -fno-exceptions -fno-rtti -I"$P" -c "$B/$x.cpp" -o "$D/$x.o"
done
"$CC" "${F[@]}" -c "$B/lab_memory.c" -o "$D/memory.o"
"$CC" --target=powerpc-none-eabi -mcpu=generic -c "$B/ram_start.S" -o "$D/start.o"
# Upstream documented E38 kernel link address; not a claim of safe RAM ownership.
sed 's/ORIGIN = 0x003f8000, LENGTH = 32K/ORIGIN = 0x003fc434, LENGTH = 0x3bcc/' "$B/ram_lab.ld" > "$D/layout.ld"
grep -Fq 'ORIGIN = 0x003fc434, LENGTH = 0x3bcc' "$D/layout.ld"
"$LD" -m elf32ppc -T "$D/layout.ld" --gc-sections "$D/start.o" "$D/callable_harness.o" "$D/callable_diagnostic.o" "$D/runtime.o" "$D/scheduler.o" "$D/siu_interrupt.o" "$D/timer_service.o" "$D/memory.o" -o "$D/diagnostic.elf"
readelf -h "$D/diagnostic.elf" | grep -E 'Entry point address:[[:space:]]+0x3fc434$'
python3 "$B/execute_diagnostic.py" "$D/diagnostic.elf" --callable
size "$D/diagnostic.elf"
printf '%s\n' 'Offline callable ABI test passed. No loadable kernel or flash image generated.'

#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Clean build and offline tests only. Never accesses an ECU or creates a flash image.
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
"$CXX" "${F[@]}" -fno-exceptions -fno-rtti -I"$P" -c "$B/diagnostic_main.cpp" -o "$D/diag.o"
"$CC" "${F[@]}" -c "$B/lab_memory.c" -o "$D/memory.o"
"$CC" --target=powerpc-none-eabi -mcpu=generic -c "$B/ram_start.S" -o "$D/start.o"
"$LD" -m elf32ppc -T "$B/ram_lab.ld" --gc-sections "$D/start.o" "$D/diag.o" "$D/runtime.o" "$D/scheduler.o" "$D/siu_interrupt.o" "$D/timer_service.o" "$D/memory.o" -o "$D/diagnostic.elf"
python3 "$B/verify_ram.py" "$D/diagnostic.elf"
python3 "$B/execute_diagnostic.py" "$D/diagnostic.elf"
size "$D/diagnostic.elf"
gcc -O2 -fno-builtin -fsanitize=undefined -Dmemcpy=lab_memcpy -Dmemset=lab_memset -c "$B/lab_memory.c" -o "$D/host_memory.o"
g++ -std=c++17 -O2 -Wall -Wextra -Werror -fsanitize=undefined -I"$P" "$B/diagnostic_main.cpp" "$B/diagnostic_test.cpp" "$P/runtime.cpp" "$P/scheduler.cpp" "$P/siu_interrupt.cpp" "$P/timer_service.cpp" "$D/host_memory.o" -o "$D/host_diag"
"$D/host_diag"
(cd "$B" && python3 -m unittest -v test_audit_phz)
printf '%s\n' 'Offline diagnostic checks passed; hardware and flash readiness remain unverified.'

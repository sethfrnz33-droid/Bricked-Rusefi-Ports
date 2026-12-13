#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Offline footprint check, not an uploadable kernel or proof of RAM ownership.
set -euo pipefail
B=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")" && pwd)
P=$(cd -- "$B/../../../hw_layer/ports/mpc5xx" && pwd)
D=$(mktemp -d)
trap 'rm -rf -- "$D"' EXIT
CXX=${CXX_PPC:-clang++}
CC=${CC_PPC:-clang}
LD=${LD_PPC:-ld.lld}
F=(--target=powerpc-none-eabi -mcpu=generic -ffreestanding -fno-builtin -fno-pic -fno-unwind-tables -fno-asynchronous-unwind-tables -Os -flto -Wall -Wextra -Werror)
for x in runtime scheduler siu_interrupt timer_service; do
    "$CXX" "${F[@]}" -fno-exceptions -fno-rtti -I"$P" -c "$P/$x.cpp" -o "$D/$x.o"
done
"$CXX" "${F[@]}" -fno-exceptions -fno-rtti -I"$P" -c "$B/callable_diagnostic.cpp" -o "$D/callable_diagnostic.o"
"$CXX" "${F[@]}" -fno-exceptions -fno-rtti -I"$P" -c "$B/diagnostic_report.cpp" -o "$D/report.o"
"$CXX" "${F[@]}" -fno-exceptions -fno-rtti -I"$P" -c "$B/report_harness.cpp" -o "$D/harness.o"
"$CC" --target=powerpc-none-eabi -mcpu=generic -ffreestanding -fno-builtin -Os -c "$B/lab_memory.c" -o "$D/memory.o"
"$CC" --target=powerpc-none-eabi -mcpu=generic -c "$B/ram_start.S" -o "$D/start.o"
sed 's/ORIGIN = 0x003f8000, LENGTH = 32K/ORIGIN = 0x003fc434, LENGTH = 0x3bcc/' "$B/ram_lab.ld" > "$D/layout.ld"
grep -Fq 'ORIGIN = 0x003fc434, LENGTH = 0x3bcc' "$D/layout.ld"
"$LD" -m elf32ppc -T "$D/layout.ld" --gc-sections --undefined=e38_diag_callable "$D"/*.o -o "$D/report.elf"
python3 - "$D/report.elf" <<'PY'
import struct, sys
from pathlib import Path
raw = Path(sys.argv[1]).read_bytes()
e = struct.unpack_from('>16sHHIIIIIHHHHHH', raw)
assert raw[:7] == b'\x7fELF\x01\x02\x01' and e[1:3] == (2,20)
assert e[4] == 0x3fc434
for i in range(e[10]):
    kind, off, va, pa, fs, ms, flags, align = struct.unpack_from('>8I', raw, e[5]+i*e[9])
    assert kind == 1 and va == pa and fs <= ms
    assert 0x3fc434 <= va <= va+ms <= 0x3fd0b8
print('All load segments fit observed stock transfer footprint; RAM ownership unverified.')
PY
python3 "$B/execute_diagnostic.py" "$D/report.elf" --callable
size "$D/report.elf"

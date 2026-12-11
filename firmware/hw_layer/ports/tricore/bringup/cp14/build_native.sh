#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")"
TC=${TC_PREFIX:-tricore-elf-}
python3 compiler_preflight.py --prefix "$TC"
mkdir -p build-native
"${TC}g++" -mtc13 -std=c++17 -Os -ffreestanding -fno-exceptions -fno-rtti -fno-unwind-tables -fno-asynchronous-unwind-tables -Wall -Wextra -Werror -c native_probe.cpp -o build-native/native_probe.o
"${TC}g++" -mtc13 -nostdlib -r -o build-native/native_probe_linked.o build-native/native_probe.o -lc -lgcc
"${TC}readelf" -h build-native/native_probe_linked.o
undefined=$("${TC}nm" -u build-native/native_probe_linked.o)
if [[ -n "$undefined" ]]; then printf '%s\n' "$undefined" >&2; exit 1; fi
"${TC}size" build-native/native_probe.o build-native/native_probe_linked.o
sha256sum build-native/*.o

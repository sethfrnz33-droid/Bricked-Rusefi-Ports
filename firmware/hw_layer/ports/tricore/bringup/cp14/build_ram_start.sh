#!/usr/bin/env bash
set -euo pipefail
cd -- "$(dirname -- "$0")"
TC=${TC_PREFIX:-tricore-elf-}
"${TC}g++" -mtc13 -msmall=1 -mabs=1 -std=c++17 -Os -ffreestanding -fno-exceptions -fno-rtti -fno-unwind-tables -fno-asynchronous-unwind-tables -Wall -Wextra -Werror -nostdlib -nostartfiles -nodefaultlibs -static -Wl,-T,ram_start.ld,-Map,ram_start.map,--build-id=none -o ram_start.elf ram_start.S guest.cpp native_probe.cpp -lc -lgcc
"${TC}nm" -n ram_start.elf | grep -E 'ram_start|guest_|results|__bss'
"${TC}size" ram_start.elf
sha256sum ram_start.elf

/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "qspi_snapshot.h"
// Callable only after the platform owner verifies address mapping and privilege.
// No peripheral writes, pin changes, transfer initiation or loader entry point.
struct ReadOnlyRegisters {
    uint16_t read16(uintptr_t a){return *reinterpret_cast<const volatile uint16_t*>(a);}
    uint8_t read8(uintptr_t a){return *reinterpret_cast<const volatile uint8_t*>(a);}
};
extern "C" void e38_qspi_snapshot(e38::QspiSnapshot& out){ReadOnlyRegisters io;out=e38::snapshotQspi(io);}

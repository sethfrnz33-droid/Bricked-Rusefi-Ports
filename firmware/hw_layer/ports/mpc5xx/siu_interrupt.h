/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include <stdint.h>
namespace mpc5xx {
// Snapshot only: non-nested operation with no source in service.
// In enhanced mode bank0 is SIPEND2/SIMASK2, bank1 SIPEND3/SIMASK3.
// In regular mode bank0 is SIPEND/SIMASK; bank1 is ignored.
struct SiuSnapshot { uint32_t pending0, mask0, pending1, mask1, sivec; bool enhanced; };
enum class IrqStatus : uint8_t { None, Ready, Inconsistent };
struct IrqSelection { IrqStatus status; uint8_t index; };
IrqSelection selectSiu(const SiuSnapshot& s);
// An index is a priority slot, not a board peripheral mapping.
struct IrqSource { enum Kind : uint8_t { External, Level, Imb, Invalid } kind; uint8_t number; };
IrqSource describeSiu(bool enhanced, uint8_t index);
}

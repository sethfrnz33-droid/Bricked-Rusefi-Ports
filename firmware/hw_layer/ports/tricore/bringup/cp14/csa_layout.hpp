#pragma once
#include <cstdint>
#include <optional>

namespace cp14 {
// TC1.3 context address geometry only; no core register access.
constexpr std::optional<uint32_t> encodeCsa(uint32_t address) {
    if ((address & 0x0fc0003fu) != 0 || address == 0) return std::nullopt;
    return ((address >> 12) & 0xf0000u) | ((address >> 6) & 0xffffu);
}
constexpr std::optional<uint32_t> decodeCsa(uint32_t link) {
    if (!link || (link & 0xfff00000u)) return std::nullopt;
    return ((link & 0xf0000u) << 12) | ((link & 0xffffu) << 6);
}
// Validate geometry of a proposed contiguous pool, not its physical RAM ownership.
constexpr bool validCsaRange(uint32_t base, uint32_t bytes) {
    if (!bytes || (bytes & 63u) || !encodeCsa(base)) return false;
    const uint64_t last = uint64_t{base} + bytes - 64u;
    return last <= 0xffffffffu && (base >> 28) == (last >> 28)
        && encodeCsa(static_cast<uint32_t>(last)).has_value();
}
} // namespace cp14

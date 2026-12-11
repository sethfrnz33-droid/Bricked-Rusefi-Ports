#pragma once
#include <cstdint>
#include <limits>
#include <optional>

namespace cp14 {
// TC1796 STM is a 56-bit counter. TIM0 read latches CAP.
// Reader must serialize this pair against other TIM0..TIM5 readers.
inline constexpr uint64_t stmMask = (uint64_t{1} << 56) - 1;
constexpr uint64_t stmCapture(uint32_t low, uint32_t cap) {
    return (uint64_t{cap & 0x00ffffffu} << 32) | low;
}
template<class ReadLow, class ReadCapture>
uint64_t readStmSnapshot(ReadLow low, ReadCapture capture) {
    const uint32_t l = low();
    const uint32_t h = capture();
    return stmCapture(l, h);
}
// Explicit reset/reconfiguration is required when the counter or clock changes.
// Callers supply a measured/configured frequency and a maximum sample gap.
// Gaps beyond half a wrap cannot be inferred from counter samples alone.
class StmTimebase {
    uint32_t hz_ = 0;
    uint64_t maxGap_ = 0, last_ = 0, us_ = 0, fraction_ = 0;
    bool valid_ = false;
public:
    bool reset(uint32_t hz, uint64_t maxGapTicks, uint64_t initial) {
        valid_ = false;
        if (!hz || !maxGapTicks || maxGapTicks > stmMask / 2 || initial > stmMask) return false;
        hz_ = hz; maxGap_ = maxGapTicks; last_ = initial;
        us_ = fraction_ = 0; valid_ = true;
        return true;
    }
    std::optional<uint64_t> observe(uint64_t snapshot) {
        if (!valid_) return std::nullopt;
        if (snapshot > stmMask) { valid_ = false; return std::nullopt; }
        const uint64_t delta = (snapshot - last_) & stmMask;
        if (delta > maxGap_) { valid_ = false; return std::nullopt; }
        // Split before multiplication to keep every intermediate in uint64_t.
        constexpr uint64_t scale = 1000000;
        const uint64_t seconds = delta / hz_;
        const uint64_t remainder = (delta % hz_) * scale + fraction_;
        const uint64_t part = remainder / hz_;
        const uint64_t room = std::numeric_limits<uint64_t>::max() - us_;
        if (part > room || seconds > (room - part) / scale) {
            valid_ = false; return std::nullopt;
        }
        us_ += seconds * scale + part;
        fraction_ = remainder % hz_;
        last_ = snapshot;
        return us_;
    }
    bool valid() const { return valid_; }
};
} // namespace cp14

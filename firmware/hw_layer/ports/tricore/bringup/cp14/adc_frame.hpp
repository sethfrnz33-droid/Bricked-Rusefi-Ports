#pragma once
#include <array>
#include <cstdint>
#include <optional>

namespace bricked::tricore {
// Hardware-neutral ADC acquisition boundary. The board driver must provide a
// validated route mask and normalized samples, and serialize all access.
// No MMIO, pin assignments, scaling, ISR synchronization or output control.
struct AdcSample { uint16_t raw; uint8_t bits; uint64_t timeUs; };
using AdcMask = std::array<uint32_t,2>;
struct AdcFrame {
    std::array<AdcSample,48> samples{};
    AdcMask routes{};
    uint64_t startUs=0, endUs=0;
    std::optional<AdcSample> read(unsigned bank,unsigned channel) const {
        if(bank>=2 || channel>=(bank?16u:32u) || !(routes[bank]&(uint32_t{1}<<channel))) return {};
        return samples[bank?32+channel:channel];
    }
};
class AdcAcquisition {
    AdcFrame frame_{};
    AdcMask seen_{};
    uint64_t deadline_=0;
    bool active_=false;
public:
    bool begin(AdcMask routes,uint64_t start,uint64_t deadline) {
        active_=false; seen_={}; frame_={};
        if((routes[1]&0xffff0000u) || !(routes[0]|routes[1]) || deadline<start) return false;
        frame_.routes=routes; frame_.startUs=start; frame_.endUs=start;
        deadline_=deadline; active_=true; return true;
    }
    bool accept(unsigned bank,unsigned channel,AdcSample s,bool complete) {
        if(!active_) return false;
        if(bank>=2 || channel>=(bank?16u:32u) || !complete ||
           (s.bits!=8 && s.bits!=10 && s.bits!=12) || s.raw>=(1u<<s.bits) ||
           s.timeUs<frame_.startUs || s.timeUs>deadline_) { active_=false; return false; }
        const auto bit=uint32_t{1}<<channel;
        if(!(frame_.routes[bank]&bit) || (seen_[bank]&bit)) { active_=false; return false; }
        frame_.samples[bank?32+channel:channel]=s;
        seen_[bank]|=bit;
        if(s.timeUs>frame_.endUs) frame_.endUs=s.timeUs;
        return true;
    }
    // Publish only a complete acquisition, once, with explicit freshness bound.
    std::optional<AdcFrame> finish(uint64_t now,uint64_t maxAge) {
        const bool valid=active_ && seen_==frame_.routes && now>=frame_.endUs &&
            now<=deadline_ && now-frame_.startUs<=maxAge;
        active_=false;
        if(!valid) return {};
        return frame_;
    }
    void abort() { active_=false; }
};
}

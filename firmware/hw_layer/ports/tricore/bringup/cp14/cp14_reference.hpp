#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <string_view>

// Bosch CP14-1.1 HW12 reference, NOT validated HW14 board routing.
// Source: analysis/hardware/CP14-HW12-MCU-REFERENCE.md at 3684332.
// This is a host-side reference model; no register access or output control.
namespace cp14 {
struct AdcRoute { uint8_t module, input; std::string_view net; };
inline constexpr std::array<std::string_view,32> adc0 = {
    "NC","TAG4","TMOTK","NC","BTS","TRM_PE","NC","LSU1UA",
    "PWG2","LSU1RI","NC","TANS","BLS","TLAD","TLS","VCCP",
    "RDS","RDS","MEMRC","QPA","UBUFF1","UB2","UB1","LSU2UA",
    "LSU2RI","3V3ZYL4_6","ZME","DRV","UBR","TAG1","TAG2","TAG3"
};
inline constexpr std::array<std::string_view,16> adc1 = {
    "BTS","TRM_PE","NC","LSU1UA","TAG5","TEMP_INT","TMOTZ","TMOTK",
    "NC","PZYL1","PZYL2","PZYL3","PZYL4","PZYL5","PZYL6","NC"
};
constexpr std::optional<AdcRoute> route(unsigned module, unsigned input) {
    if (module == 0 && input < adc0.size()) return AdcRoute{0,static_cast<uint8_t>(input),adc0[input]};
    if (module == 1 && input < adc1.size()) return AdcRoute{1,static_cast<uint8_t>(input),adc1[input]};
    return std::nullopt;
}
// The four shared physical pins have separate ADC conversion paths.
// Never merge their readings or treat their timestamp/validity as interchangeable.
constexpr std::optional<AdcRoute> sharedInput(unsigned module, unsigned input) {
    if (module == 0 && input >= 4 && input <= 7) return route(1,input-4);
    if (module == 1 && input <= 3) return route(0,input+4);
    return std::nullopt;
}
struct PortPin { uint8_t port, bit; };
struct DigitalRoute { std::string_view net; PortPin pin; std::string_view ball; };
inline constexpr std::array<DigitalRoute,8> digital = {{
    {"NTR",{3,4},"C12"},{"NWDG",{2,10},"B3"},{"HFM",{8,0},"H2"},
    {"DFM",{8,1},"H1"},{"CAN0_RX",{6,8},"F4"},{"CAN0_TX",{6,9},"E4"},
    {"CAN1_RX",{6,10},"F2"},{"CAN1_TX",{6,11},"E2"}
}};
struct SerialDevice { std::string_view device; uint8_t ssc; std::optional<PortPin> select; std::string_view ball; };
inline constexpr std::array<SerialDevice,5> serial = {{
    {"CY372",0,std::nullopt,"AE14"},{"TLE6244X",1,PortPin{2,7},"B2"},
    {"TLE6232GP",1,PortPin{2,4},"D1"},{"CY320",1,PortPin{2,6},"B1"},
    {"CY150",1,PortPin{2,6},"B1"}
}};
// No voltage conversion until ADC mode, reference and board input network are known.
struct Sample { uint16_t raw; uint8_t resolution; uint64_t timestampUs; };
class ReferenceSamples {
    std::array<std::optional<Sample>,48> samples_{};
    static constexpr size_t index(unsigned module,unsigned input) { return module == 0 ? input : 32+input; }
public:
    bool ingest(unsigned module,unsigned input,Sample s) {
        const auto r = route(module,input);
        if (!r || r->net == "NC") return false;
        if (s.resolution != 8 && s.resolution != 10 && s.resolution != 12) return false;
        if (s.raw >= (1u << s.resolution)) return false;
        auto &slot = samples_[index(module,input)];
        if (slot && s.timestampUs < slot->timestampUs) return false;
        slot = s;
        return true;
    }
    std::optional<Sample> read(unsigned module,unsigned input,uint64_t nowUs,uint64_t maxAgeUs) const {
        if (!route(module,input)) return std::nullopt;
        const auto &s = samples_[index(module,input)];
        if (!s || nowUs < s->timestampUs || nowUs-s->timestampUs > maxAgeUs) return std::nullopt;
        return s;
    }
    void clear() { samples_.fill(std::nullopt); }
};
} // namespace cp14

#include "cp14_reference.hpp"
#include "stm_timebase.hpp"
#include "csa_layout.hpp"
extern "C" unsigned cp14_reference_probe(unsigned module, unsigned channel, unsigned raw) {
    cp14::ReferenceSamples samples;
    if (raw > 4095 || !samples.ingest(module, channel, {static_cast<uint16_t>(raw),12,100})) return 0xffffffffu;
    auto sample=samples.read(module,channel,100,0);
    return sample ? sample->raw : 0xffffffffu;
}
extern "C" uint64_t cp14_timebase_probe(uint32_t hz,uint64_t first,uint64_t second) {
    cp14::StmTimebase t;
    if (!t.reset(hz,1000000,first)) return UINT64_MAX;
    return t.observe(second).value_or(UINT64_MAX);
}
extern "C" unsigned cp14_csa_probe(uint32_t address) {
    const auto link=cp14::encodeCsa(address);
    return link ? cp14::decodeCsa(*link).value_or(0) : 0;
}

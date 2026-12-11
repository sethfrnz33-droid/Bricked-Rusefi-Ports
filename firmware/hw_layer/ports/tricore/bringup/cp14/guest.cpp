#include <stdint.h>
extern "C" unsigned cp14_reference_probe(unsigned,unsigned,unsigned);
extern "C" uint64_t cp14_timebase_probe(uint32_t,uint64_t,uint64_t);
extern "C" unsigned cp14_csa_probe(uint32_t);
extern "C" { volatile uint32_t results[12]; }
extern "C" __attribute__((noinline,noreturn)) void guest_done() { for (;;) asm volatile("nop"); }
extern "C" __attribute__((noreturn)) void guest_entry() {
    results[0]=cp14_reference_probe(0,16,1234);
    results[1]=cp14_reference_probe(1,6,4095);
    results[2]=cp14_reference_probe(0,0,1);
    results[3]=cp14_reference_probe(0,32,1);
    results[4]=cp14_reference_probe(1,6,4096);
    results[5]=static_cast<uint32_t>(cp14_timebase_probe(1000000,0,123456));
    results[6]=static_cast<uint32_t>(cp14_timebase_probe(75000000,0,750000));
    results[7]=static_cast<uint32_t>(cp14_timebase_probe(1000000,(uint64_t{1}<<56)-4,6));
    results[8]=static_cast<uint32_t>(cp14_timebase_probe(0,0,0));
    results[9]=cp14_csa_probe(0xd0000040);
    results[10]=cp14_csa_probe(0xd0400000);
    results[11]=0x43503134;
    guest_done();
}

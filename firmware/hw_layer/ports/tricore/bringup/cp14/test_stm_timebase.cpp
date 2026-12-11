#include "stm_timebase.hpp"
#include <array>
#include <cassert>
#include <iostream>
#include <random>
using namespace cp14;
int main() {
    unsigned checks = 0;
    auto check = [&](bool ok) { ++checks; assert(ok); };
    unsigned order = 0;
    const auto value = readStmSnapshot([&] { check(order++ == 0); return 0xffffffffu; },
        [&] { check(order++ == 1); return 0xab123456u; });
    check(value == 0x123456ffffffffULL);
    check(stmCapture(0xffffffffu, 0xffffffffu) == stmMask);
    StmTimebase t;
    check(!t.observe(0)); check(!t.reset(0, 100, 0));
    check(!t.reset(1000000, 0, 0)); check(!t.reset(1000000, stmMask, 0));
    check(!t.reset(1000000, 100, stmMask + 1));
    check(t.reset(1000000, 100, stmMask - 3));
    check(t.observe(0).value() == 4); check(t.observe(0).value() == 4);
    check(!t.observe(101)); check(!t.valid()); check(!t.observe(1));
    check(t.reset(1000000, 100, 10)); check(!t.observe(9));
    check(t.reset(1000000, 100, 0)); check(!t.observe(stmMask + 1));
    check(t.reset(1, stmMask / 2, 0)); check(!t.observe(stmMask / 2));
    std::mt19937_64 rng(1796);
    for (uint32_t hz : std::array<uint32_t,7>{1, 3, 32768, 1000000, 33333333, 75000000, 150000000}) {
        uint64_t start = stmMask - 1000, total = 0;
        check(t.reset(hz, 1000000, start));
        for (unsigned i=0; i<10000; ++i) {
            total += rng() % 1000001;
            const uint64_t expected = (total * 1000000) / hz;
            const auto observed = t.observe((start + total) & stmMask);
            check(observed && *observed == expected);
        }
    }
    std::cout << checks << " checks passed\n";
}

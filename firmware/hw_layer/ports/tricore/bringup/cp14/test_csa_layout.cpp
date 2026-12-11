#include "csa_layout.hpp"
#include <cassert>
#include <iostream>
using namespace cp14;
int main() {
    unsigned checks = 0;
    auto check = [&](bool ok) { ++checks; assert(ok); };
    // Exhaust all 20-bit pointer encodings, including null.
    for (uint32_t p = 1; p < 0x100000u; ++p) {
        const auto a = decodeCsa(p);
        check(a.has_value() && encodeCsa(*a) == p);
        check((*a & 63u) == 0);
    }
    check(!encodeCsa(0)); check(!decodeCsa(0));
    check(!decodeCsa(0x100000)); check(!decodeCsa(0xffffffff));
    check(!encodeCsa(0xd0000001)); check(!encodeCsa(0xd0400000));
    check(validCsaRange(0xd0000000, 64));
    check(validCsaRange(0xd03fffc0, 64));
    check(!validCsaRange(0xd03fffc0, 128));
    check(!validCsaRange(0xd0000000, 0));
    check(!validCsaRange(0xd0000000, 65));
    check(!validCsaRange(0xd0000001, 64));
    check(!validCsaRange(0xf03fffc0, 0xffffffff));
    check(!validCsaRange(0x003fffc0, 0x10000040));
    check(!validCsaRange(0xd0000040, 0x10000000));
    std::cout << checks << " checks passed\n";
}

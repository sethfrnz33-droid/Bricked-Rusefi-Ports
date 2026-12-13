/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once
#include <stdint.h>
namespace mpc5xx {
struct CanTiming {
    uint16_t divisor; // 1..256
    uint8_t prop, phase1, phase2, sjw; // lengths in TQ
    uint8_t ctrl1Timing, presdiv, ctrl2;
};
// Exact nominal bit rate only. Single sampling, caller-specified minimum
// propagation segment and SJW. No register access; no board clock default.
// Closest rational sample point, then most TQ, then largest phase1.
inline bool planCanTiming(uint32_t clockHz,uint32_t bitRate,uint16_t samplePermille,
                          uint8_t minProp,uint8_t sjw,CanTiming& out) {
    if(!clockHz||!bitRate||bitRate>1000000u||samplePermille==0||samplePermille>=1000||
       minProp<1||minProp>8||sjw<1||sjw>4||clockHz%bitRate) return false;
    const uint32_t clocks=clockHz/bitRate;
    if(clocks<10||clocks>6400) return false;
    unsigned bestErr=0,bestTq=0,bestP1=0;
    for(unsigned tq=8;tq<=25;++tq) {
        if(clocks%tq) continue;
        const unsigned d=clocks/tq;
        if(d>256) continue;
        for(unsigned p2=d==1?3:2;p2<=8;++p2) {
            if(p2<sjw||p2+1>=tq) continue;
            const unsigned before=tq-1-p2;
            if(before<p2) continue;
            for(unsigned prop=minProp;prop<=8;++prop) {
                if(before<=prop) continue;
                const unsigned p1=before-prop;
                if(p1<sjw||p1>8) continue;
                const unsigned a=1000*(tq-p2), b=samplePermille*tq;
                const unsigned err=a>b?a-b:b-a;
                if(bestTq && (err*bestTq>bestErr*tq ||
                    (err*bestTq==bestErr*tq && (tq<bestTq || (tq==bestTq&&p1<=bestP1))))) continue;
                bestErr=err;bestTq=tq;bestP1=p1;
                out.divisor=uint16_t(d);out.prop=uint8_t(prop);out.phase1=uint8_t(p1);
                out.phase2=uint8_t(p2);out.sjw=sjw;
                out.ctrl1Timing=uint8_t(prop-1);out.presdiv=uint8_t(d-1);
                out.ctrl2=uint8_t(((sjw-1)<<6)|((p1-1)<<3)|(p2-1));
            }
        }
    }
    return bestTq!=0;
}
}

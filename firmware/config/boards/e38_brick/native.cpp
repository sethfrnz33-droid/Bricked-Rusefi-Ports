#include "timebase.h"
extern "C" uint64_t mpc5xx_read_ticks() { return mpc5xx::ticks(mpc5xx::readTimebase()); }
extern "C" bool mpc5xx_interval_us(uint32_t delta, uint32_t hz, uint64_t* out) { return out && mpc5xx::intervalMicros(delta,hz,*out); }

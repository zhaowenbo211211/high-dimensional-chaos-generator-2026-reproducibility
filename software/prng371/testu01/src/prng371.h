#ifndef ND_PRNG371_H
#define ND_PRNG371_H
#include <stdint.h>
typedef struct { uint16_t x1,x2,x3,s0,s1,s2; uint32_t product; unsigned rot; uint64_t prev1,prev2; int initialized; } prng371_state;
void prng371_init(prng371_state *s, uint16_t a,uint16_t b,uint16_t c,uint16_t d);
uint64_t prng371_next(prng371_state *s);
#endif

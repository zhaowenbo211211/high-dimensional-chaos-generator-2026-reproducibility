#include "prng371.h"
#include <string.h>
static uint64_t rol64(uint64_t x,unsigned k){ return (x << k) | (x >> (64u-k)); }
void prng371_init(prng371_state *s,uint16_t a,uint16_t b,uint16_t c,uint16_t d){
 memset(s,0,sizeof(*s)); if(!(a|b|c|d)){a=1000;b=2000;c=3000;d=4000;}
 s->x1=a;s->x2=b;s->x3=c;s->s0=d;
}
uint64_t prng371_next(prng371_state *s){
 uint16_t n1=(uint16_t)(UINT32_C(371)*s->x1+UINT32_C(50)*s->s2);
 uint16_t n2=(uint16_t)(UINT32_C(373)*s->x2+UINT32_C(48)*s->s1);
 uint16_t n3=(uint16_t)(UINT32_C(375)*s->x3+UINT32_C(46)*s->s0);
 uint16_t z=(uint16_t)(s->x3+s->s0);
 uint16_t n4=(uint16_t)(UINT32_C(111)*s->x2+(s->product>>14));
 s->product=((uint32_t)z*(uint32_t)(uint16_t)~z)&UINT32_C(0x3fffffff);
 s->s2=s->s1;s->s1=s->s0;s->s0=n4;s->x1=n1;s->x2=n2;s->x3=n3;
 uint64_t u=((uint64_t)n4<<48)|((uint64_t)n3<<32)|((uint64_t)n2<<16)|n1;
 u=rol64(u,1u+s->rot);s->rot=(s->rot==14)?0:s->rot+1;
 uint64_t out=s->initialized?(u^rol64(s->prev1,17)^rol64(s->prev2,43)):u;
 s->prev2=s->prev1;s->prev1=u;s->initialized=1;return out;
}

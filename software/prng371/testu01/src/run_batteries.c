#define _POSIX_C_SOURCE 200809L
#include "prng371.h"
#include <unif01.h>
#include <bbattery.h>
#include <swrite.h>
#include <inttypes.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
static prng371_state state;
static uint64_t word;
static int high_pending;
static uint64_t requests;
static unsigned int next_bits(void){
 uint32_t v;
 if(!high_pending){word=prng371_next(&state);v=(uint32_t)word;high_pending=1;}
 else {v=(uint32_t)(word>>32);high_pending=0;}
 requests++;return (unsigned int)v;
}
static unsigned parse_seed(const char *s){char *end=NULL;errno=0;unsigned long v=strtoul(s,&end,10);if(errno||!s[0]||*end||v>65535){fprintf(stderr,"invalid seed\n");exit(2);}return (unsigned)v;}
int main(int argc,char **argv){
 if(argc!=6){fprintf(stderr,"usage: %s SmallCrush|Crush|BigCrush|dump32 s0 s1 s2 s3\n",argv[0]);return 2;}
 unsigned a=parse_seed(argv[2]),b=parse_seed(argv[3]),c=parse_seed(argv[4]),d=parse_seed(argv[5]);
 prng371_init(&state,(uint16_t)a,(uint16_t)b,(uint16_t)c,(uint16_t)d);
 for(unsigned i=0;i<2000;i++)(void)prng371_next(&state);
 if(!strcmp(argv[1],"dump32")){for(int i=0;i<200;i++)printf("%08x\n",next_bits());return 0;}
 if(strcmp(argv[1],"SmallCrush")&&strcmp(argv[1],"Crush")&&strcmp(argv[1],"BigCrush")){fprintf(stderr,"invalid battery\n");return 2;}
 setvbuf(stdout,NULL,_IOLBF,0);swrite_Basic=1;
 printf("ND_R1_TESTU01_BEGIN battery=%s seed=%u,%u,%u,%u warmup64=2000 ordering=low32_then_high32\n",argv[1],a,b,c,d);
 if(!(a|b|c|d))printf("NOTE all-zero seed follows original fallback to 1000,2000,3000,4000\n");
 unif01_Gen *g=unif01_CreateExternGenBits("PRNG-371 low32/high32",next_bits);
 if(!strcmp(argv[1],"SmallCrush"))bbattery_SmallCrush(g);else if(!strcmp(argv[1],"Crush"))bbattery_Crush(g);else bbattery_BigCrush(g);
 unif01_DeleteExternGenBits(g);printf("ND_R1_TESTU01_COMPLETE battery=%s bits32_calls=%" PRIu64 "\n",argv[1],requests);return 0;
}

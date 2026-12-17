#define _POSIX_C_SOURCE 200809L
#include "prng371.h"
#include <unif01.h>
#include <svaria.h>
#include <sres.h>
#include <swrite.h>
#include <gofw.h>
#include <stdint.h>
#include <stdio.h>
#include <inttypes.h>
static prng371_state state;
static uint64_t word, requests;
static int high_pending;
static unsigned int next_bits(void){uint32_t v;if(!high_pending){word=prng371_next(&state);v=(uint32_t)word;high_pending=1;}else{v=(uint32_t)(word>>32);high_pending=0;}requests++;return (unsigned int)v;}
int main(void){
 setvbuf(stdout,NULL,_IOLBF,0);swrite_Basic=1;
 prng371_init(&state,1000,2000,3000,4000);for(unsigned i=0;i<2000;i++)(void)prng371_next(&state);
 unif01_Gen *g=unif01_CreateExternGenBits("PRNG-371 low32/high32",next_bits);sres_Basic *res=sres_CreateBasic();
 printf("APPEARANCE_BEGIN seed=1000,2000,3000,4000 warmup64=2000 ordering=low32_then_high32\n");
 for(int i=1;i<=3;i++){
  uint64_t before=requests;printf("SEGMENT_START segment=%d half32_offset=%" PRIu64 " high_pending=%d\n",i,before,high_pending);
  svaria_AppearanceSpacings(g,res,1L,10000000L,1000000000L,27,3,15);
  printf("SEGMENT_RESULT segment=%d half32_start=%" PRIu64 " half32_end_exclusive=%" PRIu64 " high_pending=%d statistic=%.17g p=%.17g\n",i,before,requests,high_pending,res->sVal2[gofw_Mean],res->pVal2[gofw_Mean]);
 }
 sres_DeleteBasic(res);unif01_DeleteExternGenBits(g);printf("APPEARANCE_COMPLETE bits32_calls=%" PRIu64 "\n",requests);return 0;
}

#define main benchmark_timing_main
#include "benchmark.c"
#undef main
int main(void){uint8_t out[SIZE];init();encrypt(out);return fwrite(out,1,SIZE,stdout)==SIZE?0:1;}

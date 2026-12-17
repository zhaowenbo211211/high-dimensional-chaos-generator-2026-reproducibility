#define _POSIX_C_SOURCE 200809L
#include <time.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "prng371.h"
#include "image_data.h"
#define SIZE 16384
#define CHUNK 64
#define CAP 4096
static uint8_t *buffers; static uint64_t *words; static uint64_t checksum;
static uint64_t ns(void){struct timespec t;if(clock_gettime(CLOCK_MONOTONIC,&t))exit(2);return (uint64_t)t.tv_sec*1000000000ull+t.tv_nsec;}
static void init(void){prng371_init(1000,2000,3000,4000);}
static void encrypt(uint8_t *out){uint8_t k[CHUNK];for(int c=0;c<256;c++){prng371_generate_bytes(k,CHUNK);for(int i=0;i<CHUNK;i++)out[c*CHUNK+i]=image_data[c*CHUNK+i]^k[i];}}
static uint64_t batch(int mode,int n){uint64_t a,b,total=0;uint8_t k[CHUNK];
 if(mode==0||mode==1||mode==4){a=ns();for(int j=0;j<n;j++){init();if(mode==1)words[j]=prng371_next();if(mode==4)encrypt(buffers+(size_t)j*SIZE);}b=ns();total=b-a;}
 else if(mode==2){for(int j=0;j<n;j++){init();a=ns();for(int c=0;c<256;c++)prng371_generate_bytes(buffers+(size_t)j*SIZE+c*CHUNK,CHUNK);b=ns();total+=b-a;}}
 else {for(int j=0;j<n;j++){init();for(int c=0;c<256;c++){a=ns();prng371_generate_bytes(k,CHUNK);for(int i=0;i<CHUNK;i++)buffers[(size_t)j*SIZE+c*CHUNK+i]=image_data[c*CHUNK+i]^k[i];b=ns();total+=b-a;}}}
 for(int j=0;j<n;j++){if(mode==1)checksum^=words[j]+(uint64_t)j; if(mode>=2)checksum+=buffers[(size_t)j*SIZE+(j*127u)%SIZE];}return total;}
int main(void){buffers=malloc((size_t)CAP*SIZE);words=malloc(CAP*sizeof(*words));if(!buffers||!words)return 2;struct timespec res;clock_getres(CLOCK_MONOTONIC,&res);printf("# clock_resolution_ns,%llu\n",(unsigned long long)((uint64_t)res.tv_sec*1000000000ull+res.tv_nsec));for(int i=0;i<10000;i++){uint64_t a=ns(),b=ns();printf("# clock_pair_ns,%llu\n",(unsigned long long)(b-a));}
 puts("metric,batch,repetitions,operations_per_repetition,total_ns,ns_per_operation,checksum");const char *names[]={"initialization","first_usable_word","keystream_16384","block_64","complete_image"};
 for(int m=0;m<5;m++){int n=1;uint64_t t;do{t=batch(m,n);if(t>=50000000ull||n==CAP)break;n=n*2>CAP?CAP:n*2;}while(1);fprintf(stderr,"%s n=%d calibration_ns=%llu\n",names[m],n,(unsigned long long)t);for(int i=-5;i<30;i++){t=batch(m,n);int ops=m==3?256:1;printf("%s,%d,%d,%d,%llu,%.6f,%llu\n",names[m],i,n,ops,(unsigned long long)t,(double)t/(n*ops),(unsigned long long)checksum);fflush(stdout);}}
 free(words);free(buffers);return 0;}

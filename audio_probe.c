#include "main/pocket.h"
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static uint8_t image[CART_SIZE],ram[CART_SAVE];
static uint16_t fb[128*128];
int main(int argc,char**argv){
 FILE*f=fopen(argv[1],"rb");assert(f&&fread(image,1,sizeof image,f)==sizeof image);fclose(f);
 memset(ram,255,sizeof ram);assert(pocketInit(image,ram,fb));
 pocketAudio(argc==2);
 unsigned screen=0;
 long long total=0,edges=0,nonzero=0;int peak=0,last=0;
 for(int i=0;i<2400;i++){
  assert(pocketFrame(i==500||i==850?8:i>850&&i%60<5?1:0,!(i&1)));
  if(!(i&1))for(int x=0;x<128*115;x++)screen=screen*31+fb[x];
  int n=pocketBytes()/4;assert(n>0&&n<=268);
  for(int j=0;j<n;j++){
   int x=pocketPCM()[2*j];
   if(abs(x)>peak)peak=abs(x);
   nonzero+=x!=0;edges+=abs(x-last)>8000;last=x;
  }
  total+=n;
 }
 assert(argc==2?(peak>0&&nonzero>0):(!peak&&!nonzero));
 printf("screen=%08x ",screen);
 printf("frames=2400 samples=%lld peak=%d large_steps=%lld nonzero=%lld\n",total,peak,edges,nonzero);
 pocketClose();
}

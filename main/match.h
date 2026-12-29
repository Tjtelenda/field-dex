#pragma once
#include <stdbool.h>
#include "acoustic.h"
typedef struct {uint16_t id;uint8_t group;print_t p;} VoicePattern;
_Static_assert(sizeof(VoicePattern)==364,"pattern layout");
#if defined(ESP_PLATFORM)||defined(TEST_PACKED)
#include "voice_unpack.h"
#else
static const VoicePattern library[]={
#include "templates.inc"
#include "voice_variants.inc"
};
#endif
static int picks[3],scores[3];
static int magnitude(const print_t *p){
 int t=0;
 for(int i=0;i<STEPS;i++)for(int j=0;j<BINS;j++)t+=abs(p->x[i][j]);
 return t;
}
static bool (*trainingActive)(void);
static void (*trainingSample)(int16_t *,int);
static void (*trainingDraw)(int,int);
static void (*personalCompare)(const print_t *,int);
static void rankVoice(int id,int c){
  int k=0;
  while(k<3&&picks[k]!=id)k++;
  if(k==3){if(c>=scores[2])return;k=2;}
  else if(c>=scores[k])return;
  while(k&&c<scores[k-1]){scores[k]=scores[k-1];picks[k]=picks[k-1];k--;}
  picks[k]=id;scores[k]=c;
}
static int nearest(const int16_t *a,int n,int group){
 for(int k=0;k<3;k++){scores[k]=999999;picks[k]=0;}
 print_t x;if(!fingerprint(a,n,&x))return 0;
 int mag=magnitude(&x);
#if defined(ESP_PLATFORM)||defined(TEST_PACKED)
 for(int b=0;b<sizeof voiceIndex/sizeof *voiceIndex;b++){
  if(voiceIndex[b].group&&voiceIndex[b].group!=group)continue;
  int count=unpackVoice(b);if(!count){memset(picks,0,sizeof picks);return 0;}
  const VoicePattern *library=voiceRows;
#else
 {
  int count=sizeof library/sizeof *library;
#endif
 for(int i=0;i<count;i++){
  if(library[i].group&&library[i].group!=group)continue;
  // Absolute DTW alone makes low-contrast short words attract unrelated input.
  int c=cost(&x,&library[i].p)*11500/(1+mag+magnitude(&library[i].p));
  rankVoice(library[i].id,c);
 }
 }
 if(personalCompare)personalCompare(&x,group);
#ifdef REPORT
 printf("match %d score %d runner %d\n",picks[0],scores[0],scores[1]);
#endif
 return scores[0]<4100&&scores[0]*100<scores[1]*88?picks[0]:0;
}

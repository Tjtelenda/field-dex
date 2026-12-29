#pragma once
static int speechLevel(int16_t *pcm,int count,int *envelope){
 if(count<=0)return 0;
 int64_t sum=0;
 for(int i=0;i<count;i++)sum+=pcm[i];
 int dc=(int)(sum/count),peak=0;
 for(int i=0;i<count;i++){int v=abs(pcm[i]-dc);if(v>peak)peak=v;}
 int ref=peak;
 if(envelope){
  int decay=*envelope-*envelope/12;
  if(decay>ref)ref=decay;
  *envelope=ref;
 }
 // Attack immediately to avoid clipping. At most +24 dB for quiet speech.
 int gain=ref>=12000?1:ref<=750?16:12000/ref;
 for(int i=0;i<count;i++){
  int v=(pcm[i]-dc)*gain;
  pcm[i]=v>32767?32767:v<-32768?-32768:v;
 }
 return peak*gain;
}

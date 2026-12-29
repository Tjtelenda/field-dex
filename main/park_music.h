#pragma once
#if __has_include("owner_track.inc")
#include "owner_track.inc"
#define PARK_AVAILABLE 1
#else
#define PARK_AVAILABLE 0
#define PARK_START 0
#define PARK_INDEX 0
static const uint8_t parkTrack[]={0};
#endif
static struct {int predictor,index,position,gain;bool running,failed;unsigned writes;} music={.predictor=PARK_START,.index=PARK_INDEX};
static int musicSample(void){
 #include "ima.inc"
 if(music.position>=2*sizeof parkTrack){
  music.position=0;music.index=PARK_INDEX;music.predictor=PARK_START;
 }
 int i=music.position++,code=(parkTrack[i/2]>>(i%2?0:4))&15,u=steps[music.index];
 int d=(u>>3)+((code&4)?u:0)+((code&2)?u>>1:0)+((code&1)?u>>2:0);
 music.index=capi(music.index+shift[code&7],0,88);
 return music.predictor=capi(music.predictor+((code&8)?-d:d),-32768,32767);
}
static bool musicWanted(void){return PARK_AVAILABLE&&codec&&!quiet&&dexProfile.options[5]!=1&&!music.failed;}
static void musicStop(void){
 if(music.running)gpio_set_level(9,0);
 music.running=false;music.gain=0;
}
static bool musicPump(const int16_t *cry){
 if(!musicWanted()){musicStop();return false;}
 if(!music.running){
  music.running=true;esp_codec_dev_set_out_vol(codec,volume);gpio_set_level(9,1);WAIT(15);
 }
 int16_t buf[256];
 for(int j=0;j<128;j+=2){
  int a=music.predictor,b=musicSample();
  int target=cry?130:dexProfile.options[5]==2?2050:dexProfile.options[5]==3?540:1230;
  music.gain+=capi(target-music.gain,-6,2);
  for(int k=0;k<2;k++){
   int out=(k?b:(a+b)/2)*music.gain/1024+(cry?cry[j+k]/2:0);
   int mag=abs(out);if(mag>23500){int d=mag-23500;out=(out<0?-1:1)*(23500+9000*d/(9000+d));}
   buf[2*(j+k)]=buf[2*(j+k)+1]=out;
  }
 }
 if(esp_codec_dev_write(codec,buf,sizeof buf)){
  musicStop();music.failed=true;return false;
 }
 music.writes++;return true;
}

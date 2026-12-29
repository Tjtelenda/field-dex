#pragma once
#include "park_music.h"
// Pump one 8 ms buffer per main loop. The UI keeps sampling both keys.
static void gardenAudio(bool active){
 static int16_t *sample;
 static int cursor,area;
 static uint32_t tail;
 bool quiz=tr.mode==DETECT&&tr.scene==LIVE&&tr.clueKind==EAR_TEST;
 int surface=quiz?100+tr.target:garden.z;
 bool bed=active&&tr.mode==GARDEN&&tr.scene==BRIEF&&garden.z<8&&musicWanted();
 if(!bed)musicStop();
 if(!active||quiet||!codec||(!quiz&&garden.z>=8)||(sample&&area!=surface)){
  if(sample){gpio_set_level(9,0);free(sample);sample=NULL;musicStop();}
  garden.cry=0;tr.cryId=0;return;
 }
 if(!sample&&(quiz?tr.cryId:garden.cry)){
  int id=quiz?tr.cryId:garden.cry;garden.cry=0;tr.cryId=0;
  if(id<1||id>1025)return;
  sample=heap_caps_malloc(8960*sizeof(int16_t),MALLOC_CAP_SPIRAM);
  if(!sample)return;
  decode(id,sample);cursor=0;area=surface;
  if(!bed){esp_codec_dev_set_out_vol(codec,volume);gpio_set_level(9,1);WAIT(15);}
 }
 if(bed){
  bool ok=musicPump(sample?sample+cursor:NULL);
  if(sample){cursor+=128;if(!ok||cursor>=8960){free(sample);sample=NULL;}}
  return;
 }
 if(!sample)return;
 if(cursor==8960){
  if(now()-tail>=130){gpio_set_level(9,0);free(sample);sample=NULL;}
  return;
 }
 int16_t buf[256];
 for(int j=0;j<128;j++)buf[2*j]=buf[2*j+1]=sample[cursor+j]/2;
 if(esp_codec_dev_write(codec,buf,sizeof buf)){gpio_set_level(9,0);free(sample);sample=NULL;return;}
 cursor+=128;tail=now();
}

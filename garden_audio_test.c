#include <assert.h>
#include <stdlib.h>
#include "main/banks.h"
#include "main/screen.h"
#include "main/logic.h"
#include "main/expedition.h"
static int codec=1,on,count,fail;
static unsigned ticks;
#define MALLOC_CAP_SPIRAM 0
#define heap_caps_malloc(n,k) malloc(n)
#define WAIT(ms) ticks+=ms
#define now() ticks
#define esp_codec_dev_set_out_vol(c,v) ((void)0)
#define gpio_set_level(pin,val) on=val
static int esp_codec_dev_write(int c,int16_t *data,int size){
 assert(c&&on&&size==512);
 for(int j=0;j<256;j+=2)assert(data[j]==data[j+1]);
 count++;return fail;
}
#include "main/garden_audio.h"
int main(void){
 FILE *f=fopen("field.bin","rb");assert(f);
 uint8_t *data=malloc(ARCHIVE_SIZE);assert(fread(data,1,ARCHIVE_SIZE,f)==ARCHIVE_SIZE);fclose(f);rom=data;
 for(int i=1;i<=1025;i++){
  count=0;garden.cry=i;
  for(int j=0;j<70;j++){gardenAudio(true);ticks+=8;}
  assert(count==70&&on);ticks+=130;gardenAudio(true);assert(!on);
 }
 garden.cry=1;gardenAudio(true);gardenAudio(false);assert(!on);
 garden.cry=25;gardenAudio(true);quiet=true;gardenAudio(true);assert(!on);
 quiet=false;garden.cry=129;gardenAudio(true);garden.z++;gardenAudio(true);assert(!on);
 fail=1;garden.cry=963;gardenAudio(true);assert(!on);
 fail=0;count=0;tr.mode=GARDEN;tr.scene=BRIEF;garden.z=0;
 for(int i=0;i<30000;i++){gardenAudio(true);assert(on&&music.running&&music.position>0&&music.position<=sizeof parkTrack*2);}
 assert(count==30000&&music.gain==1230);
 garden.cry=25;for(int i=0;i<70;i++)gardenAudio(true);assert(music.gain==130);for(int n=0;n<10;n++)gardenAudio(true);assert(music.gain==1230);
 quiet=true;gardenAudio(true);assert(!on&&!music.running);quiet=false;
 dexProfile.options[5]=1;gardenAudio(true);assert(!on);garden.cry=25;gardenAudio(true);assert(on);gardenAudio(false);assert(!on);
 dexProfile.options[5]=0;gardenAudio(true);assert(on);gardenAudio(false);assert(!on);
 fail=1;gardenAudio(true);assert(!on&&music.failed);
 puts("PASS 240s continuous loop, cry duck, mute, separate music preference, exit and errors");
 free(data);puts("1025 cry buffers, stereo alignment, cancellation, mute, scene transition and codec fault OK");
}

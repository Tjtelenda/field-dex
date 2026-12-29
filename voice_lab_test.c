#define main ignore_test
#include "research_test.c"
#undef main
#include "main/trainer_card.h"
#include "main/match.h"
static uint32_t now(void){return simtime;}
#include "main/voice_gain.h"
#include "main/voice_studio.h"
static VoiceSector slots[VL_COUNT+1];
static int bad=-1;
static bool vlRead(int s,VoiceSector *p){assert(s>=0&&s<=VL_COUNT);*p=slots[s];return true;}
static bool vlErase(int s){assert(s>=0&&s<=VL_COUNT);memset(&slots[s],255,sizeof slots[s]);return true;}
static bool vlWrite(int s,const VoiceSector *p){
 assert(s>=0&&s<=VL_COUNT);memcpy(&slots[s],p,bad==s?435:sizeof *p);return bad!=s;
}
static void shot(void){render(3,NULL);assert(fwrite(display,1,sizeof display,shots)==sizeof display);}
static int16_t pcm[32000];
static void sampleVoice(int k){
 memset(pcm,0,sizeof pcm);
 for(int i=2500;i<18000;i++)pcm[i]=900*sin(i*.091+k*.01)+500*cos(i*.24);
 studioSample(pcm,22000);
}
#ifndef CONTEXT_TEST
int main(void){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();cardDraw=trainerCard;memset(slots,255,sizeof slots);studioInit();assert(vlReady&&!vlTotal);
 shots=fopen("private/studio.raw","wb");assert(shots);
 enter(94);openIndex();dexPress(true,1);dexPress(true,1);assert(homeCursor==HOME_VOICE);
 dexPress(false,1);assert(page==VOICE_LAB&&studio.id==94);
 dexPress(false,2);assert(page==HOME&&homeCursor==HOME_VOICE&&!vlTotal);
 enter(94);openIndex();dexPress(false,2);assert(page==QUICK);shot();dexPress(false,1);assert(page==VOICE_LAB&&studio.id==94);shot();
 studioPress(2);shot();studioSample(pcm,22000);assert(!studio.n);
 sampleVoice(0);assert(studio.n==1);studioArt(9,12);fwrite(display,1,sizeof display,shots);
 studioPress(1);assert(!studio.n&&!vlTotal);
 studioPress(2);sampleVoice(1);sampleVoice(2);shot();sampleVoice(3);assert(studio.state==VS_CONFIRM&&!vlKnown(94));shot();
 studioPress(2);assert(vlKnown(94)&&vlTotal==1);shot();assert(vlMount()&&vlKnown(94));
 assert(nearest(pcm,22000,1)==94);nearest(pcm,22000,2);assert(picks[0]!=94);
 studioPress(2);assert(studio.id==95);shot();studioPress(3);studio.action=2;studioPress(2);shot();
 int seq[]={1,0,2,5};for(int i=0;i<4;i++){for(int j=0;j<seq[i];j++)studioPress(1);studioPress(2);}
 assert(studio.id==1025&&studio.state==VS_RECORD);shot();studioPress(1);studio.action=4;studioPress(2);assert(studio.id==94);
 studioPress(2);shot();studioPress(1);assert(vlKnown(94));studioPress(2);studioPress(2);assert(!vlKnown(94)&&vlMount()&&!vlTotal);
 studio.action=5;studioPress(2);sampleVoice(0);shot();studioPress(3);studioPress(3);assert(page==QUICK);
 quickRow=1;dexPress(false,1);assert(page==CARD&&cardPage==19);progress.ranks[0]=3;
 dexPress(false,1);assert(page==15&&garden.depth==DECOR&&shelf.pick==7&&!shelf.confirm);decorBack();assert(page==CARD&&cardPage==19);
 dexPress(false,2);assert(page==QUICK);dexPress(false,2);assert(page==HOME);
 settingsOpen(HOME);settingRow=3;quiet=true;settingsPress(2);assert(quiet);
 print_t voices[3]={0};
 for(int i=1;i<=1025;i++){memcpy(&voices[1],&i,sizeof i);assert(vlSave(i,voices));}
 assert(vlMount()&&vlTotal==1025);
 for(int i=1;i<=1025;i++){int v;memcpy(&v,&slots[(i-1)/3].sample[(i-1)%3][1],sizeof v);assert(v==i&&vlKnown(i));}
 assert(!vlSave(1026,voices)&&!vlSave(0,voices));
 bad=VL_COUNT;assert(!vlSave(1,NULL));bad=-1;assert(vlMount()&&vlKnown(1));
 bad=0;assert(!vlSave(1,NULL));bad=-1;assert(vlMount()&&!vlKnown(1)&&vlKnown(2)&&vlTotal==1024);
 assert(vlClear()&&!vlTotal);assert(!vlKnown(1025));
 slots[14].crc=1;assert(!vlMount()&&!vlSave(42,voices));
 fclose(shots);puts("PASS 1025 IDs x 3 fingerprints, noise, retrial, persistent recognition, full delete, crash recovery, navigation, quick and relic shortcuts");
}
#endif

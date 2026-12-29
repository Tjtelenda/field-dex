#include "pocket.h"
#include <stdlib.h>
#include <setjmp.h>
#include "apu_wrap.h"
#define ENABLE_SOUND 1
static struct minigb_apu_ctx soundChip;
static uint8_t audio_read(uint16_t addr){return minigb_apu_audio_read(&soundChip,addr);}
static void audio_write(uint16_t addr,uint8_t v){minigb_apu_audio_write(&soundChip,addr,v);}
#include "peanut_gb.h"
static int16_t pcm[AUDIO_SAMPLES_TOTAL];
static bool synth=true;
void pocketAudio(bool enable){synth=enable;}
const int16_t *pocketPCM(void){return pcm;}
int pocketBytes(void){return AUDIO_SAMPLES_TOTAL*sizeof(int16_t);}
static const uint8_t *image;
static uint8_t *sram;
static uint16_t *display;
static struct gb_s *core;
static jmp_buf failed;
static uint8_t romRead(struct gb_s*g,uint_fast32_t a){return a<CART_SIZE?image[a]:255;}
static uint8_t ramRead(struct gb_s*g,uint_fast32_t a){return a<CART_SAVE?sram[a]:255;}
static void ramWrite(struct gb_s*g,uint_fast32_t a,uint8_t v){if(a<CART_SAVE)sram[a]=v;}
static void fault(struct gb_s*g,enum gb_error_e e,uint16_t a){longjmp(failed,1);}
// Apply the options initializer only in the private, verified RAM image.
// Existing SRAM, original files, installed cartridge and menu choices stay intact.
void pocketNewDefaults(uint8_t *imageCopy,const uint8_t *ram,bool yellow){
 for(unsigned i=0;i<CART_SAVE;i++)if(ram[i]!=255)return;
 unsigned offset=yellow?0x5cb7:0x5c05;
 if(imageCopy[offset]==3)imageCopy[offset]=1;
}
static bool drawing;
static uint8_t shades[160];
static void scan(struct gb_s*g,const uint8_t *p,uint_fast8_t row){
 if(!drawing||row>=144)return;
 // Integrate 5 source pixels over 4 output pixels in both axes.
 static const uint16_t tint[]={0xefda,0xdfb8,0xbf54,0xa710,0x966e,0x85ec,0x754b,0x64ca,0x5409,0x4368,0x32e7,0x2986,0x2125,0x18e5,0x10c4,0x08a3};
 int phase=row%5;
 if(!phase){for(int x=0;x<160;x++)shades[x]=p[x]&3;return;}
 int dy=(row/5)*4+phase-1;
 if(dy>=115)return;
 uint16_t *line=display+dy*128;
 for(int x=0;x<128;x++){
  int a=x+x/4,fx=x%4;
  int v=shades[a]*(5-phase)+(p[a]&3)*phase;
  int w=shades[a+1]*(5-phase)+(p[a+1]&3)*phase;
  line[x]=__builtin_bswap16(tint[(v*(4-fx)+w*(fx+1)+2)/5]);
 }
 for(int x=0;x<160;x++)shades[x]=p[x]&3;
}
void pocketClose(void){free(core);core=NULL;image=NULL;sram=NULL;display=NULL;}
bool pocketInit(const uint8_t *cart,uint8_t *ram,uint16_t *out){
 if(!cart||!ram||!out||(cart[0x147]!=19&&cart[0x147]!=27)||cart[0x148]!=5||cart[0x149]!=3)return false;
 pocketClose();synth=true;image=cart;sram=ram;display=out;
 core=calloc(1,sizeof *core);
 if(!core||setjmp(failed))return false;
 memset(&soundChip,0,sizeof soundChip);minigb_apu_audio_init(&soundChip);
 if(gb_init(core,romRead,ramRead,ramWrite,fault,NULL)!=GB_INIT_NO_ERROR)return false;
 gb_init_lcd(core,scan);
 return true;
}
bool pocketFrame(int buttons,bool draw){
 if(!core||setjmp(failed))return false;
 core->direct.joypad=~buttons;
 core->display.lcd_draw_line=draw?scan:NULL;
 drawing=draw;core->gb_frame=false;
 for(unsigned n=0;n<35000&&!core->gb_frame;n++)__gb_step_cpu(core);
 if(synth)minigb_apu_audio_callback(&soundChip,pcm);
 return core->gb_frame;
}
#ifdef SNAP
#include <stdio.h>
void snapshot(void){FILE*f=fopen("private/map","wb");fwrite(core->vram+0x1c00,1,1024,f);fwrite(core->oam,1,160,f);fclose(f);}
#endif
// Only active on a visible naming grid. Other menus may leave an old map in VRAM.
int pocketGrid(void){
 if(!core)return -1;
 unsigned ctrl=core->hram_io[0x40];
 if(!(ctrl&128))return -1;
 unsigned base=(ctrl&32)&&core->hram_io[0x4a]<144&&core->hram_io[0x4b]<=166?(ctrl&64?0x1c00:0x1800):(ctrl&8?0x1c00:0x1800);
 uint8_t *p=core->vram+base;
 uint8_t first=p[5*32+2];
 if(first!=128&&first!=160)return -1;
 for(int i=0;i<26;i++)if(p[(5+2*(i/9))*32+2+2*(i%9)]!=first+i)return -1;
 if(p[13*32+18]!=240)return -1;
 for(int i=0;i<45;i++)if(p[(5+2*(i/9))*32+1+2*(i%9)]==237)return i;
 if(p[15*32+1]==237)return 45;
 return -2;
}
// Store pointer-free state only, using the pinned core and target ABI.
enum {GB_FIRST=offsetof(struct gb_s,gb_bootrom_read)+sizeof(core->gb_bootrom_read),
 GB_BODY=offsetof(struct gb_s,display)-GB_FIRST,GB_PAL=offsetof(struct gb_s,display.bg_palette),
 GB_DISPLAY=offsetof(struct gb_s,direct)-GB_PAL,GB_TOTAL=GB_BODY+GB_DISPLAY+sizeof soundChip};
_Static_assert(GB_TOTAL<=SNAP_CAP,"snapshot size");
int pocketFreeze(uint8_t *dst){
 if(!core||!dst)return 0;
 memcpy(dst,(uint8_t*)core+GB_FIRST,GB_BODY);
 memcpy(dst+GB_BODY,(uint8_t*)core+GB_PAL,GB_DISPLAY);
 memcpy(dst+GB_BODY+GB_DISPLAY,&soundChip,sizeof soundChip);
 return GB_TOTAL;
}
bool pocketThaw(const uint8_t *src,int n){
 if(!core||n!=GB_TOTAL)return false;
 memcpy((uint8_t*)core+GB_FIRST,src,GB_BODY);
 memcpy((uint8_t*)core+GB_PAL,src+GB_BODY,GB_DISPLAY);
 memcpy(&soundChip,src+GB_BODY+GB_DISPLAY,sizeof soundChip);
 core->direct.joypad=255;
 return true;
}

// Check actual bedroom coordinates and the game's ITEM row, rather than
// awarding a lesson for pressing keys while a menu is still opening.
int pocketLessonState(void){
 if(!core||!image)return 0;
 int offset=image[0x147]==27?0x1360:0x1361;
 const uint8_t *p=core->wram+offset;
 if(p[-3]!=38||p[0]!=6||p[1]<3||p[1]>5)return 0;
 static const uint8_t item[]={136,147,132,140};
 return 1+(p[1]>3)+2*(!memcmp(core->vram+0x1c8c,item,4));
}

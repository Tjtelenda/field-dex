#pragma once
#include <sys/time.h>
#include "expedition.h"
#include "trail_art.h"
static const esp_partition_t *archivePart;
static bool jread(int slot,void *out,size_t n){
 return archivePart&&esp_partition_read(archivePart,0x3f0000+slot*512,out,n)==ESP_OK;
}
static bool jwrite(int slot,int off,const void *in,size_t n){
 return archivePart&&esp_partition_write(archivePart,0x3f0000+slot*512+off,in,n)==ESP_OK;
}
static bool jerase(int slot){
 return archivePart&&esp_partition_erase_range(archivePart,0x3f0000+slot*512,4096)==ESP_OK;
}
#include "journal.h"
static int64_t prevSec;
static void clockResearch(void){
 struct timeval tv;gettimeofday(&tv,NULL);
 if(prevSec&&tv.tv_sec>prevSec)idleGrowth(tv.tv_sec-prevSec);
 prevSec=tv.tv_sec;
}
enum {PAD_DEBOUNCE_MS=12,PAD_NEXT_MS=340,PAD_BACK_MS=1100};
typedef struct {uint32_t pressed,lastTick,lastDraw,lastKey;int sourceScene;bool waiting,down,immediate,blocked,left,redraw;} Pad;
static Pad keys;
static bool runningGame;
static void resetPad(uint32_t t){
 keys=(Pad){.blocked=true,.redraw=true,.lastTick=t,.lastDraw=t,.lastKey=t};
}
static bool researchFrame(uint32_t t){
 if(!runningGame){runningGame=true;campAt(GARDEN);resetPad(t);}
 bool r=button(),l=left_key();
 // A stuck left line must not prevent one-button use.
 static bool canUseLeft;
 if(!l)canUseLeft=true;
 if(!canUseLeft)l=false;
 // Defer an ordinary confirm only where R is not a timing-sensitive action.
 if(keys.waiting){
  if(l&&r){keys.waiting=false;keys.blocked=true;}
  else if(r&&t-keys.lastKey<245){
   keys.waiting=false;keys.blocked=true;optionsOpen();return true;
  }else if(l||t-keys.lastKey>=245){
   keys.waiting=false;keys.redraw=true;keys.lastTick=t;
   if(tr.scene==CAMP&&tr.mode==LEGENDS){checkpoint();runningGame=false;legendFrom=15;cardPage=19;page=CARD;return true;}
   if(tr.scene==CAMP&&tr.mode==RETURN){checkpoint();runningGame=false;return false;}
   inputResearch(true);
   if(page!=15||walkRequested||r||l){keys.blocked=true;return true;}
  }else{keys.lastTick=t;return true;}
 }
 if(keys.blocked){if(!r&&!l)keys.blocked=false;}
 // Do not allow overlapping releases to select a second item on the new screen.
 else if((r&&l)||(keys.down&&(keys.left?r:l))){
  keys.blocked=true;keys.down=false;keys.redraw=true;
 }
 else if(!keys.down&&(r||l)){
  if(tr.mode==GARDEN&&tr.scene==BRIEF)garden.tour=false;
  keys.down=true;keys.sourceScene=tr.scene;keys.left=l;keys.pressed=t;keys.lastKey=t;
  keys.immediate=tr.scene==LIVE&&((!l&&(tr.mode==RUN||tr.mode==FISH))||(tr.mode==SAFARI&&tr.stage));
  if(keys.immediate)inputResearch(false);
  keys.redraw=true;
 }else if(keys.down){
  uint32_t held=t-keys.pressed;
  // A shot or a timeout may already have opened Results while the key is held.
  if(keys.sourceScene!=tr.scene){
   keys.blocked=r||l;keys.down=false;keys.redraw=true;
  }else if(held>=PAD_BACK_MS){
   if(tr.scene==CAMP){checkpoint();runningGame=false;return false;}
   researchBack();keys.blocked=true;keys.down=false;keys.redraw=true;
  }else if(!(keys.left?l:r)){
   bool confirm=!keys.left&&(held<PAD_NEXT_MS||tr.scene!=LIVE);
   if(held>=PAD_DEBOUNCE_MS&&!keys.immediate&&keys.sourceScene==tr.scene){
    if(optionsOpen&&confirm&&held<245&&(tr.scene!=LIVE||tr.mode==PROF||tr.mode==DETECT)){
     keys.down=false;keys.waiting=true;keys.lastKey=keys.lastTick=t;return true;
    }
    if(tr.scene==CAMP&&tr.mode==LEGENDS&&confirm){
     checkpoint();runningGame=false;legendFrom=15;cardPage=19;page=CARD;return true;
    }
    if(tr.scene==CAMP&&tr.mode==RETURN&&confirm){checkpoint();runningGame=false;return false;}
    if(tr.scene==CAMP&&keys.left&&held>=PAD_NEXT_MS)campAt(campNext(tr.mode,true));
    else if(tr.scene==BRIEF&&tr.mode==QUEST&&!tr.stage&&keys.left&&held>=PAD_NEXT_MS)
     tr.sel=tr.sel<6?6:tr.sel<RANK_FIRST?RANK_FIRST:tr.sel<LEGEND_FIRST?LEGEND_FIRST:0;
    else if(tr.scene==LIVE&&keys.left&&(tr.mode==RUN||tr.mode==FISH))researchBack();
    else inputResearch(confirm);
   }
   keys.down=false;keys.lastKey=t;keys.redraw=true;
  }
 }
 for(int j=0;j<4&&t-keys.lastTick>=40;j++){keys.lastTick+=40;researchTick();}
 if(t-keys.lastTick>160)keys.lastTick=t;
 if(tr.scene!=LIVE&&pending)checkpoint();
 bool fast=(tr.mode==EGG&&tr.scene==BRIEF&&tr.stage==LAB_REVEAL)||(tr.mode==GARDEN&&tr.scene==BRIEF)|| (tr.scene==LIVE&&(tr.mode==RUN||tr.mode==FISH||tr.mode==BLITZ||tr.mode==SAFARI));
 uint32_t interval=tr.scene==CAMP?(t-keys.lastKey<6500?55:90):fast?(tr.mode==GARDEN?80:40):((t-keys.lastKey<6500||keys.down)?100:500);
 if(keys.redraw||t-keys.lastDraw>=interval){
  keys.lastDraw=t;keys.redraw=false;researchDraw();
  if(keys.down&&t-keys.pressed>=PAD_NEXT_MS){
   if(tr.scene==CAMP)footer(keys.left?"GROUP / HOLD EXIT":"OPEN / HOLD EXIT");
   else if(tr.scene==BRIEF&&tr.mode==QUEST&&!tr.stage&&keys.left)footer("GROUP / HOLD BACK");
   else if(tr.scene==LIVE)footer("HOLD TO PAUSE");
   else footer("HOLD TO GO BACK");
   rect(0,126,128,2,BG);rect(0,126,(t-keys.pressed)*128/PAD_BACK_MS,2,TEAL);
  }
  flush();
 }
 return true;
}

#pragma once
#include <stdint.h>
#include <stdbool.h>
static bool isYellow,isRed;
#define CART_NAME (isYellow?"POKEMON YELLOW":isRed?"POKEMON RED":"POKEMON BLUE")
#define CART_CRC 0xd6da8a1au
#define CART_ADDR 0xc30000u
#define CART_SIZE 1048576u
#define CART_SAVE 32768u
typedef struct { uint32_t tag,hash,len,crc; } CartHeader;
typedef struct {
 uint32_t at, chordAt; int last,dir,pulse,held,menu,choice;
 bool chord,skip,quit;
} PocketKeys;
// tap L rotates clockwise. Hold L pauses. R taps A or moves in the selected direction.
// Tap both for B. Hold both for Dex menu. Menu entries provide every Game Boy button.
static inline int pocketPoll(PocketKeys *s,int input,uint32_t ms){
 static const int map[]={64,16,128,32};
 static const int menu[]={0,8,4,2,1,64,16,128,32};
 if(input==3&&!s->chord){s->chord=true;s->chordAt=ms;s->pulse=0;}
 if(s->chord){
  s->last=0;
  if(input==3&&ms-s->chordAt>=850)s->quit=true;
  if(!input){
   s->chord=false;
   if(!s->quit){if(s->menu)s->menu=0;else{s->held=2;s->pulse=5;}}
  }
  return 0;
 }
 if(input&&!s->last){s->at=ms;s->skip=false;}
 if(input==1&&!s->menu&&ms-s->at>=440){
  s->skip=true;s->menu=1;s->choice=0;s->pulse=0;
 }
 if(!input&&s->last&&!s->skip&&ms-s->at>=15){
  if(s->menu){
   if(s->last==1)s->choice=(s->choice+1)%9;
   else{
    s->held=menu[s->choice];s->pulse=5;s->menu=0;
   }
  }else if(s->last==1)s->dir=(s->dir+1)%4;
  else if(ms-s->at<190){s->held=1;s->pulse=5;}
 }
 s->last=input;
 if(s->menu)return 0;
 if(input==2&&ms-s->at>=190)return map[s->dir];
 if(s->pulse){s->pulse--;return s->held;}
 return 0;
}
bool pocketInit(const uint8_t *cart,uint8_t *ram,uint16_t *out);
void pocketNewDefaults(uint8_t *,const uint8_t *,bool);
void pocketAudio(bool enable);
bool pocketFrame(int buttons,bool draw);
void pocketClose(void);
int pocketGrid(void);
typedef struct {
 int row,col,prev,taps,delay,action,missing;
 uint32_t down,up;
 bool letters,visible,ignore;
} CartType;
static inline int typePoll(CartType *k,PocketKeys *s,int input,uint32_t ms,int grid){
 if(!k->visible){
  if(grid<0)return 0;
  *k=(CartType){.visible=true,.ignore=input!=0};
  s->last=s->pulse=0;
 }
 if(grid<0){
  if(++k->missing>20){k->visible=false;s->skip=true;s->last=input;s->at=ms;}
  return 0;
 }
 k->missing=0;
 if(k->ignore){if(!input)k->ignore=false;return 0;}
 if(input&&!k->prev)k->down=ms;
 if(input==3)k->prev=3;
 if(k->prev==3&&input&&ms-k->down>850)s->quit=true;
 if(!input&&k->prev&&ms-k->down>=15){
  if(k->prev==3){k->action=2;k->taps=0;k->row=k->col=0;k->letters=false;}
  else if(k->prev==1){
   if(!k->action&&!k->taps){
    if(k->letters)k->col=(k->col+1)%9;
    else k->row=(k->row+1)%8;
   }
  }else if(k->letters){
   k->up=ms;
   if(++k->taps>=3){k->letters=false;k->col=k->taps=0;}
  }else if(k->row<5)k->letters=true;
  else{k->action=k->row==5?2:k->row==6?8:4;k->row=k->col=0;}
 }
 if(k->prev!=3||!input)k->prev=input;
 if(k->taps&&!input&&ms-k->up>=285){
  if(k->taps==1)k->action=1;
  else{k->letters=false;k->col=0;}
  k->taps=0;
 }
 if(k->delay){k->delay--;return 0;}
 int r=grid/9,c=grid%9;
 int dst=k->row<5?k->row:k->row==7?5:0;
 int move=0;
 if(k->action&&k->action!=1)move=k->action;
 else if(r!=dst)move=(dst>r)?128:64;
 else if(c!=k->col)move=((k->col-c+9)%9<=4)?16:32;
 else if(k->action)move=k->action;
 if(move){
  if(move==k->action){k->delay=11;k->action=0;k->letters=false;k->col=k->row=0;}
  else k->delay=4;
 }
 return move;
}
const int16_t *pocketPCM(void);
int pocketBytes(void);
#define SNAP_CAP 20480
int pocketFreeze(uint8_t *dst);
bool pocketThaw(const uint8_t *src,int n);
int pocketLessonState(void);

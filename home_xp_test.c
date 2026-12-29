#define main ignore_main
#include "research_test.c"
#undef main
#include "main/trainer_card.h"
#include "main/home_partner.h"
#include "main/panorama.h"
static void pic(void){render(4,NULL);fwrite(display,1,sizeof display,shots);}
static void left(void){dexPress(true,1);}
static void right(void){dexPress(false,1);}
static void back(void){dexPress(false,2);}
int main(){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();onboardingDone=1;showHomePartner=showCompanion;cardDraw=trainerCard;
 shots=fopen("private/xphome.raw","wb");assert(shots);openIndex();
 assert(arrive(nativeArea[25],25));colony.selected=1;
 Individual *p=partner();p->xp=lifeUnit(p)*12+13;
 assert(homeSlot()==1);pic();
 book.heat=eggNeed();assert(homeSlot()==0);pic();
 colony.walking=lifeID(p);p->steps=2456;assert(homeSlot()==1);pic();
 colony.walking=lifeID(&colony.egg);book.heat/=2;assert(!homeSlot());pic();
 colony.walking=0;colony.selected=0;assert(!homeSlot());pic();
 colony.selected=1;p->species=26;p->xp=lifeUnit(p)*29;p->flags|=RAISED_BIT;pic();
 p->species=25;p->xp=lifeUnit(p)*99;p->flags=0;pic();
 colony.selected=0;colony.egg.serial=0;assert(homeSlot()==-1);pic();
 fclose(shots);puts("PASS contextual home");
}

#define main unused_research_test
#include "research_test.c"
#undef main
static void resetRoster(void){
 memset(&colony,0,sizeof colony);memset(homeIndex,0,sizeof homeIndex);memset(attention,0,sizeof attention);
 colony.careAt=book.tides;
}
int main(void){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);
 rom=data;fb=display;initTest();
 for(int mode=0;mode<4;mode++)for(int j=1;j<=988;j++){
  int id=residents[j],z=nativeArea[id];resetRoster();assert(arrive(z,id));colony.selected=1;
  Individual *p=partner();int day=0,at30=0;unsigned first=0;
  while(!raised(p)&&lifeLevel(p)<100&&day<500){
   day++;book.tides+=1440;
   if(mode==1||mode==3)awardXP(p,60);
   if(mode!=3){
    for(int k=0;k<3;k++)carePartner(z,0,k);
    for(int i=1;i<=(mode==2?12:5);i++)partnerReward(DETECT,5+capi(i,0,6));
   }
   if(day==1)first=p->xp;
   if(!at30&&lifeLevel(p)>=30)at30=day;
  }
  assert(at30&&day<500);
  printf("%d %d %d %d %d %d %u\n",mode,id,fullyEvolved(p),lifeUnit(p),at30,day,first);
 }
}

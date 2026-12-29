#define main oldMain
#include "research_test.c"
#undef main
static FILE *out;
static void hit(int n){dexPress(n==0,n?n:1);}
static void snap(void){render(0,NULL);fwrite(display,1,sizeof display,out);}
int main(void){
 fb=display;rom=data;initTest();openIndex();
 out=fopen("private/quick.raw","wb");assert(out);
 dexProfile.options[5]=1;dexProfile.options[3]=0;loadPreferences();
 hit(2);assert(page==QUICK&&quickRow==0&&soundMode()==1);snap();
 hit(1);assert(quiet&&soundMode()==2);snap();
 hit(1);assert(!quiet&&soundMode()==0);snap();
 hit(1);assert(!quiet&&soundMode()==1);
 hit(0);int v=volume;hit(1);assert(volume!=v&&soundMode()==1);snap();
 assert(journalAppend());soundSet(2);assert(journalRead());loadPreferences();assert(soundMode()==1);
 act(1112);assert(soundMode()==0);act(1111);assert(soundMode()==2);
 hit(0);hit(0);assert(quickRow==3);snap();hit(1);assert(standby&&page==HOME);
 standby=false;hit(2);for(int i=0;i<4;i++)hit(0);snap();hit(1);assert(page==8&&powerFrom==QUICK);
 page=powerFrom;hit(0);assert(!quickRow);hit(2);assert(page==HOME);
 fclose(out);
}

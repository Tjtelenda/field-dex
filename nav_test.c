#define main old_main
#include "research_test.c"
#undef main
static int pos(void){return page==SETTINGS?settingRow:reader.pos;}
static int lists;
static void sweep(int n){
 assert(pos()==0&&scrollingList());
 for(int i=0;i<2*n;i++){
  ListHold h={.next=550};
  assert(!listAdvance(&h,15,true));
  assert(listAdvance(&h,18+i%65,true));
  assert(pos()==(i+1)%n);
  render(0,NULL);
 }
 ListHold h={.next=550};
 assert(!listAdvance(&h,549,false));
 for(int i=0;i<n+8;i++){
  assert(listAdvance(&h,550+i*175,false)==(i<n-1));
  assert(pos()==(i<n-1?i+1:n-1));
 }
 assert(!listAdvance(&h,40000,true)&&pos()==n-1);
 h=(ListHold){.next=550};assert(listAdvance(&h,60,true)&&pos()==0);lists++;
}
int main(void){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);
 fb=display;rom=data;initTest();settingsOpen(HOME);sweep(12);
 for(game=1;game<=53;game++)if(editions[game-1].n)for(int full=0;full<2;full++){
  for(int mark=0;mark<2;mark++){
   readerMarks.pos[game-1][full]=mark*16;readerMenu(full);sweep(menuSize());
  }
 }
 printf("PASS %d lists including fast taps, debounce, hold, final stop and explicit wrap\n",lists);
}

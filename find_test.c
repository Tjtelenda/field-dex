#define main old_main
#include "test.c"
#undef main
int main(void){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 char initial[11];strcpy(initial,trainerName);
 for(int id=1;id<=1025;id++){
  enter(1);dexPress(false,3);dexPress(false,1);assert(page==NAME_ENTRY);
  const unsigned char *p=(const unsigned char *)species_name(id);
  for(;*p;p++)if(isalpha(*p)){
   int i=toupper(*p)-'A';
   while(rowKey!=i/7)dexPress(true,1);
   dexPress(false,1);
   for(int j=0;j<i%7;j++)dexPress(true,1);
   dexPress(false,1);
  }
  while(rowKey!=5)dexPress(true,1);
  dexPress(false,1);assert(page==DEX_MATCH);
  for(int i=1;i<foundCount&&foundId!=id;i++)dexPress(true,1);
  render(0,NULL);dexPress(false,1);assert(page==0&&number==id&&!strcmp(initial,trainerName));
 }
 dexPress(false,3);dexPress(false,1);strcpy(draft,"ZZZ");rowKey=5;dexPress(false,1);
 assert(page==NAME_ENTRY&&rowKey==4&&!foundCount);render(0,NULL);
 strcpy(draft,"PI");rowKey=5;dexPress(false,1);assert(foundCount>1);
 int first=foundId;for(int i=0;i<foundCount;i++)dexPress(true,1);assert(foundId==first);
 dexPress(false,2);assert(page==NAME_ENTRY&&!strcmp(draft,"PI"));rowKey=6;dexPress(false,1);assert(page==7);
 puts("All 1025 keyboard lookups, partial, edit, cancel and zero hits passed");
}

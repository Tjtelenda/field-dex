#define main other_main
#include "research_test.c"
#undef main
#include "main/trainer_card.h"
static void snap(void){render(0,NULL);fwrite(display,1,sizeof display,shots);}
int main(){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();cardDraw=trainerCard;dexRaised=raisedSpecies;shots=fopen("private/pc.raw","wb");assert(shots);
 editName(true);snap();
 for(const char *s="AVERY";*s;s++){
  int i=*s-'A';
  for(int j=0;j<i/7;j++)dexPress(true,1);
  dexPress(false,1);
  for(int j=0;j<i%7;j++)dexPress(true,1);
  dexPress(false,1);
 }
 assert(!strcmp(draft,"AVERY"));
 for(int i=0;i<5;i++)dexPress(true,1);
 dexPress(false,1);assert(page==CARD);snap();
 dexPress(false,2);assert(page==NAME_ENTRY);typeName(3);assert(page==HOME);
 editName(true);for(int i=0;i<10;i++){typeName(2);typeName(2);}assert(rowKey==5);typeName(2);
 assert(!strcmp(trainerName,"AAAAAAAAAA")&&journalAppend());strcpy(trainerName,"TEST");assert(journalRead()&&!strcmp(trainerName,"AAAAAAAAAA"));
 assert(!validName("ABC ")&&!validName("J#")&&!validName("")&&validName("A B"));
 strcpy(trainerName,"AVERY");
 campAt(GARDEN);goBrief();garden.z=0;
 for(int i=1;i<=1025&&colony.used<4;i++)if(residentIndex(i)&&nativeArea[i]==0)assert(recruitResident(i));
 assert(colony.used==4&&population(0)==3);Individual *done=&colony.member[4];done->species=26;assert(nativeArea[26]==0);done->flags=RAISED_BIT|28;done->xp=29*(lifeTable[26][5]/4);done->bond=165;
 pcOpen();capture();gardenPress(true);assert(garden.depth==PC_DEPOSIT);capture();
 gardenPress(true);assert(garden.depth==PC_WITHDRAW);capture();gardenPress(true);assert(garden.depth==PC_CONFIRM);capture();
 gardenPress(true);assert(garden.depth==VISIT&&colony.home[0][0]==4);capture();
 garden.depth=GOALS;capture();trainerCard(2);fwrite(display,1,sizeof display,shots);
 fclose(shots);puts("Name entry via buttons, journal reload, PC full area and star screens passed");
}

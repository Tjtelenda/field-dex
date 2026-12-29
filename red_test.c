#define main prior
#include "research_test.c"
#undef main
#include "main/trainer_card.h"
static void shotRed(void){fwrite(display,1,sizeof display,shots);}
int main(){
 FILE*f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();shots=fopen("private/red.raw","wb");assert(shots);
 trainerCard(0);shotRed();campAt(RUN);capture();goBrief();capture();liveStart();capture();
 for(int i=0;i<4;i++){
  campAt(FISH);goBrief();liveStart();tr.age=i*3;capture();
 }
 for(int i=0;i<4;i++){campAt(SAFARI);goBrief();liveStart();tr.dir=i;capture();}
 for(int i=0;i<4;i++){if(i==3){tr.preview=0;teamCard();shotRed();continue;}header("RED");runTrainer(44,85,i,false);runTrainer(90,64,i,true);shotRed();}
 fclose(shots);
}

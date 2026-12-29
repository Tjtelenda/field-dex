#define main base_test
#include "research_test.c"
#undef main
static void checkCard(int captureFrame){
 Book b=book;League p=progress;Trip trip=tr;unsigned rng=rndState;
 researchDraw();
 assert(!memcmp(&book,&b,sizeof b)&&!memcmp(&progress,&p,sizeof p)&&!memcmp(&tr,&trip,sizeof trip)&&rng==rndState);
 assert(display[117*128+2]==__builtin_bswap16(TEAL));
 if(captureFrame)fwrite(display,1,sizeof display,shots);
}
int main(void){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();shots=fopen("private/reward_view.raw","wb");assert(shots);
 for(int m=0;m<6;m++){
  tr=(Trip){.mode=m,.scene=REPORT,.endPage=RESULT_CARD,.age=22,.passed=true,.score=120,.progress=13,.comboBest=8,.runTicks=1900,.quizDone=true,.oldCounts=1,.target=25};
  progress.board[m]=1;progress.seconds[0]=76;progress.clears[m][0]=1;book.badges[0]=3;
  checkCard(1);
  if(m==PROF){
   for(int i=0;i<6;i++)progress.board[i]=1;
   for(int i=JOB_CLEAR;i<ENDCARDS;i++){tr.endPage=i;checkCard(i==JOB_CLEAR||i==GYM||i==RANK_EARNED);}
  }
  for(int k=0;k<leagueChoices(m);k++){
   progress.tier[m]=k;
   for(int j=0;j<=8;j++){
    progress.board[m]=j;
    for(int i=RESULT_CARD;i<ENDCARDS;i++){tr.endPage=i;checkCard(0);}
   }
  }
 }
 campAt(QUEST);goBrief();
 for(int m=0;m<6;m++){
  tr.sel=RANK_FIRST+m;
  for(int r=1;r<=5;r++){
   tr.choice=r;
   for(int j=0;j<=4;j++){tr.stage=j;checkCard(m==0&&((r==3&&j==3)||(r==1&&j==2)));}
  }
 }
 tr.sel=6;tr.stage=5;
 for(int i=1;i<=5;i++){tr.choice=i;checkCard(i==3);}
 fclose(shots);
 puts("PASS all six result decks, ranks, prestige cards, no save/RNG side effects");
}

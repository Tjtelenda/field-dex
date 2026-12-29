#define main annual
#include "research_test.c"
#undef main
#include "main/trainer_card.h"
static void card(int n){
 page=CARD;cardPage=n;render(5,NULL);fwrite(display,1,sizeof display,shots);
}
int main(void){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();cardDraw=trainerCard;shots=fopen("private/honors.raw","wb");assert(shots);
 campAt(PROF);goBrief();capture();inputResearch(true);assert(tr.practice);
 for(int i=0;i<7;i++){tr.sel=tr.answer;inputResearch(true);inputResearch(true);}
 assert(studiedNow(PROF,0)==7&&!examReady(PROF,0));researchBack();capture();
 assert(journalAppend()&&journalRead()&&studiedNow(PROF,0)==7);
 campAt(BLITZ);goBrief();liveStart();quizAnswer(true);assert(!studiedNow(BLITZ,0));
 inputResearch(true);quizAnswer(false);assert(studiedNow(BLITZ,0)==1&&studiedNow(PROF,0)==7);
 campAt(PROF);goBrief();liveStart();
 for(int j=0;j<23;j++)studyAnswer();
 assert(examReady(PROF,0)&&!examReady(BLITZ,0)&&!examReady(PROF,1));
 campAt(PROF);goBrief();capture();inputResearch(true);assert(!tr.practice);capture();
 campAt(PROF);goBrief();tr.sel=4;inputResearch(true);assert(tr.practice);
 for(int i=0;i<6;i++)progress.board[i]=8;
 eggStore.uses=8;int coins=book.coins;
 campAt(QUEST);goBrief();tr.sel=6;boardInput(true);assert(tr.stage);boardInput(true);
 assert(progress.prestige==1&&eggStore.uses==9&&book.coins==coins+100&&!studiedNow(PROF,0)&&!studiedNow(BLITZ,0));
 assert(journalAppend()&&journalRead()&&progress.prestige==1&&eggStore.uses==9);
 card(0);card(16);dexPress(true,1);assert(cardPage==17);card(17);
 dexPress(false,1);assert(cardPage==1);
 for(int i=0;i<6;i++)progress.board[i]=8;
 eggStore.uses=1;campAt(QUEST);goBrief();tr.sel=6;boardInput(true);boardInput(true);
 assert(progress.prestige==2&&eggStore.uses==4&&incubatorRate()==4);
 assert(labEquip());book.heat=0;idleGrowth(60);assert(book.heat==4);
 assert(journalAppend()&&journalRead()&&book.heat==4&&progress.prestige==2);card(17);
 fclose(shots);puts("PASS practice partial save, timeout, mode switch, capstone gate, practice replay, prestige perks, Hall, 4x heat and reload");
}

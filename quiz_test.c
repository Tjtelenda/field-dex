#include <assert.h>
#include <stdlib.h>
#include "main/banks.h"
#include "main/screen.h"
#include "main/logic.h"
#include "main/expedition.h"
#include "main/trail_art.h"
#include "main/partner_quiz.h"
static uint8_t data[ARCHIVE_SIZE];
static uint16_t display[128*128];
int main(int argc,char **argv){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);
 fb=display;rom=data;researchInit(41);uint32_t state=rndState;
 FILE *shots=argc>1?fopen(argv[1],"wb"):NULL;
 const char *alphabet="ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-/.:#',>?+ ";
 for(int i=0;i<Q_STORIES;i++)for(int j=0;j<4;j++){
  const PartnerPrompt *p=&stories[i][j];
  for(int k=0;k<5;k++){
   const char *s=k<2?p->line[k]:p->answer[k-2];
   if(strlen(s)>(k<2?20:18)||strspn(s,alphabet)!=strlen(s)){puts(s);return 1;}
  }
  for(int k=0;k<3;k++)assert(p->trait[k]!=p->trait[(k+1)%3]);
 }
 int reached[Q_STORIES][4]={0},species[1026]={0},style[6]={0},eligible[1026]={0},outcomes=0;
 for(int i=0;i<442;i++)eligible[eggSpecies(i)]=1;
 int fit=0,base=0,near=0;
 for(int n=0;n<20000;n++){
  int seed=n;quizStart(seed);int used=0,id=0;
  for(int j=0;j<Q_ROUNDS;j++){
   assert(pq.round==j&&!id&&!pq.cursor);
   if(!(j&1)){assert(!(used&(1<<pq.arc)));used|=1<<pq.arc;}
   reached[pq.arc][pq.branch]++;
   for(int k=0;k<(n+j)%3;k++)assert(!quizPress(false));
   if(n<500)partnerQuizDraw(j*10);
   if(shots&&n==1)fwrite(display,1,sizeof display,shots);
   int a=(pq.cursor+pq.rotation)%3,arc=pq.arc;
   id=quizPress(true);
   if(!(j&1))assert(pq.arc==arc&&pq.branch==a+1);
  }
  assert(id&&eligible[id]&&quizPress(true)==id&&quizPress(false)==id);
  assert(*quizTrait()&&*quizAffinity());style[pq.style]++;
  if(!species[id]++)outcomes++;
  fit+=quizFit(id,false);base+=quizFit(eggSpecies(n%442),false);
  const uint8_t *r=record(id);int max=1;
  for(int j=0;j<6;j++)if(r[10+j]>max)max=r[10+j];
  near+=r[10+pq.style]*5>=4*max;
  if(n<500){
   quizStart(seed);
   for(int j=0;j<Q_ROUNDS;j++){
    for(int k=0;k<(n+j)%3;k++)quizPress(false);
    assert(quizPress(true)==(j==9?id:0));
   }
  }
 }
 if(shots)fclose(shots);
 for(int i=0;i<Q_STORIES;i++)for(int j=0;j<4;j++)assert(reached[i][j]);
 for(int j=0;j<6;j++)printf("%d ",style[j]);
 printf("styles, %d/442 distinct matches, fit %.2f vs %.2f random, %d near best stat\n",outcomes,fit/20000.,base/20000.,near);
 assert(rndState==state&&outcomes==442&&near==20000&&fit>base+200000);
}

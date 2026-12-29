// Host-only regression of the generated school games. No hardware access.
#define main old_main
#include "research_test.c"
#undef main
static uint64_t variants[50000];static int variantCount;
static int cmpVariant(const void *a,const void *b){uint64_t x=*(const uint64_t*)a,y=*(const uint64_t*)b;return (x>y)-(x<y);}
static void checkItem(int m){
 assert(tr.scene==LIVE&&tr.round<examLength()&&tr.sel==0);
 assert(tr.answer>=0&&tr.answer<3&&tr.answer==tr.quizOrder[tr.round%10]);
 assert(!book.filter||chart(tr.target)[18]==book.filter);
 for(int i=tr.quizBase;i<tr.round;i++)assert(tr.quizUsed[i]!=tr.target);
 if(tr.quizBase)assert(book.filter>=6&&book.filter<=8&&tr.round>=72&&tr.round-tr.quizBase>=20);
 assert(tr.quizUsed[tr.round]==tr.target);
 if(m==PROF){
  int a=tr.options[0],b=tr.options[1],c=tr.options[2];
  if(a>b){int t=a;a=b;b=t;}if(a>c){int t=a;a=c;c=t;}if(b>c){int t=b;b=c;c=t;}
  uint64_t key=((uint64_t)tr.kind*2+tr.stage)<<33;
  variants[variantCount++]=key|((uint64_t)a<<22)|((uint64_t)b<<11)|c;
 }
 for(int j=0;j<3;j++){
  int id=tr.options[j];
  for(int k=0;k<j;k++)assert(tr.options[k]!=id);
  if(m==BLITZ){
   assert(id>=0&&id<18);
   assert(blitzRight(tr.kind,chart(tr.target)[id])==(j==tr.answer));
  }else{
   assert(id>0&&id<=1025);
   assert(!book.filter||chart(id)[18]==book.filter);
   if(j==tr.answer)assert(id==tr.target);
   else if(m==DETECT)assert(!sameClue(tr.target,id));
   else{
    int target=schoolValue(tr.kind,tr.target),value=schoolValue(tr.kind,id);
    assert(tr.stage?value>target:value<target);
   }
  }
 }
}
static void setTest(int m,int tier,int wins,int *freq){
 int slots[3]={0},sub[4]={0},prev=-1,last=-1,n=schoolSize(tier);
 campAt(m);liveStart();assert(progress.tier[m]==tier);
 unsigned start=progress.clears[m][tier],plays=progress.rounds[m];
 for(int i=0;i<n;i++){
  assert(tr.round==i);checkItem(m);sub[schoolTier()]++;
  assert(tr.answer!=last||last!=prev);prev=last;last=tr.answer;
  if(plays==0&&i==10){
   int saved=tr.clock;researchBack();assert(tr.scene==PAUSE);
   for(int k=0;k<300;k++)researchTick();
   assert(tr.clock==saved&&tr.round==i);inputResearch(true);assert(tr.scene==LIVE);
  }
  slots[tr.answer]++;freq[tr.answer]++;
  if((i+plays)%40==0)researchDraw();
  int correct=(int)((i+plays)%n)<wins;
  tr.sel=(tr.answer+!correct)%3;inputResearch(true);
  assert(tr.quizRight==correct&&tr.scene==REPORT&&tr.quizDone==(i==n-1));
  if(i<n-1)assert(progress.rounds[m]==plays);
  if((i+plays)%40==0)researchDraw();
  inputResearch(i<n-1||plays%2);
 }
 if(tier==4){for(int i=0;i<4;i++)assert(sub[i]==25);}
 else if(!tier)assert(sub[0]==n);
 else{
  assert(sub[tier]==n*3/5);
  for(int i=0;i<tier;i++)assert(abs(sub[i]*tier-n*2/5)<tier);
 }
 for(int i=0;i<3;i++)assert(slots[i]>=n/3&&slots[i]<=(n+2)/3);
 assert(tr.endPage==RESULT_CARD&&tr.progress==wins&&tr.passed==(wins>=passScore(tier)));
 assert(progress.rounds[m]==plays+1&&progress.clears[m][tier]==start+(wins>=passScore(tier)));
 for(int n=0;n<16&&tr.scene==REPORT;n++){if(plays%60==0)researchDraw();inputResearch(true);}
 assert(tr.scene==CAMP&&tr.mode==m);
}
static uint32_t paper(int m,int tier,bool practice,bool correct){
 campAt(m);progress.tier[m]=tier;if(practice){goBrief();tr.sel=4;}
 uint32_t prior=rndState,h=37;
 liveStart();assert(tr.practice==practice);
 if(!practice)assert(prior==rndState);
 int n=practice?10:schoolSize(tier);
 assert(examLength()==n&&examTarget()==(practice?7:passScore(tier)));
 for(int i=0;i<n;i++){
  h=h*31u+tr.target;h=h*31u+tr.kind;h=h*31u+tr.clueKind;h=h*31u+tr.answer;h=h*31u+tr.stage;
  for(int j=0;j<3;j++)h=h*31u+tr.options[j];
  tr.sel=(tr.answer+!correct)%3;inputResearch(true);
  prior=rndState;inputResearch(true);
  if(!practice)assert(prior==rndState);
 }
 assert(tr.quizDone&&tr.endPage==RESULT_CARD);
 return h;
}
static void stable(void){
 initTest();
 for(int m=0;m<6;m++)if(schoolGame(m)){
  for(int tier=0;tier<5;tier++){
   progress.prestige=0;
   uint32_t orig=paper(m,tier,false,false);
   memset(book.dex,0xff,sizeof book.dex);dice(100);book.tides+=13;book.seed++;
   assert(orig==paper(m,tier,false,false));
   assert(orig==paper(m,tier,false,true));
   uint32_t second=paper(m,tier,false,false);
   assert(orig!=second);
   progress.prestige++;
   assert(second!=paper(m,tier,false,true));
   unsigned clears=progress.clears[m][tier];
   uint32_t a=paper(m,tier,true,true),b=paper(m,tier,true,true);
   assert(a!=b&&progress.clears[m][tier]==clears);
  }
 }
 puts("PASS deterministic exams, prestige refresh, mutable practice, independent PRNG and no practice unlock");
}
static void take(void){researchDraw();assert(fwrite(display,1,sizeof display,shots)==sizeof display);}
int main(void){
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 initTest();
 int modes[]={PROF,BLITZ,DETECT};
 for(int i=0;i<3;i++){
  int m=modes[i];
  for(int tier=0;tier<5;tier++){
   int freq[3]={0};
   const int scores[]={11,19,32,54,85},lengths[]={15,25,40,60,100};
   assert(passScore(tier)==scores[tier]&&schoolQuota(tier)==1&&schoolSize(tier)==lengths[tier]);
   progress.tier[m]=tier;
   for(int j=0;j<150;j++){
    if(tier<4)assert(leagueOpen(m,tier+1)==(j>1));
    book.filter=j%10;progress.prestige=j/10;quiet=j&1;
    setTest(m,tier,j==0?scores[tier]-1:j==1?scores[tier]:j%(lengths[tier]+1),freq);
   }
   for(int j=0;j<3;j++)assert(abs(freq[j]-lengths[tier]*50)<40);
   printf("%s %-7s %d/%d/%d\n",sign[m],leagueName(m,tier),freq[0],freq[1],freq[2]);fflush(stdout);
  }
 }
 qsort(variants,variantCount,sizeof variants[0],cmpVariant);
 int uniq=1;for(int i=1;i<variantCount;i++)uniq+=variants[i]!=variants[i-1];
 printf("Professor %d distinct out of %d questions excluding option order\n",uniq,variantCount);
 assert(uniq>variantCount*98/100);
 stable();initTest();campAt(BLITZ);book.blitzFree=false;liveStart();
 for(int i=0;i<examLength();i++){
  int limit=tr.limit;for(int k=0;k<limit;k++)researchTick();
  assert(tr.scene==REPORT&&!tr.progress&&!tr.quizRight);inputResearch(true);
 }
 assert(tr.quizDone&&!tr.passed&&tr.endPage==RESULT_CARD);
 initTest();for(int i=0;i<3;i++)for(int j=0;j<5;j++)progress.studied[i][j]=studyQuota(j);shots=fopen("private/school.raw","wb");assert(shots);
 campAt(PROF);goBrief();take();tr.sel=3;inputResearch(true);take();inputResearch(true);
 liveStart();take();tr.sel=tr.answer;inputResearch(true);take();inputResearch(true);
 for(int j=1;j<examLength();j++){tr.sel=(tr.answer+(j==3))%3;inputResearch(true);if(j==examLength()-1)take();inputResearch(true);}
 take();inputResearch(true);take();campAt(DETECT);liveStart();take();
 for(int j=0;j<4;j++)progress.clears[PROF][j]=progress.clears[BLITZ][j]=schoolQuota(j);
 for(int j=0;j<2;j++){
  int m=modes[j];progress.tier[m]=4;campAt(m);liveStart();
  for(int k=0;k<4;k++){
   if(k%2==0)take();
   tr.sel=tr.answer;inputResearch(true);
   if(k%2==0)take();
   inputResearch(true);
  }
 }
 for(int j=1;j<=4;j++){
  progress.tier[PROF]=j;campAt(PROF);goBrief();take();
  tr.sel=3;inputResearch(true);take();inputResearch(true);liveStart();
  for(int k=0;k<examLength();k++){
   tr.sel=(tr.answer+(k>=passScore(j)-1))%3;inputResearch(true);
   if(k==examLength()-1)take();inputResearch(true);
  }
  assert(!tr.passed);take();
 }
 fclose(shots);puts("PASS 108,000 generated questions, balanced slots, gates, lost and passed sets, all timers and tiers");
}

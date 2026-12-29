#pragma once
// Deal positions independently of subject and distractors. Extras rotate
// through all slots across 10-question blocks. The 5-question tail balances
// the preceding block. Never give three identical slots across a boundary.
enum { SCHOOL_BLOCK=10, SCHOOL_SORT=24, SCHOOL_CLASS=SCHOOL_SORT+4*18 };
// Fixed exams are a separate stream. Discoveries, mark totals, drops,
 // pause timing and other games must not change the next question.
static int schoolDice(int bound){
 uint32_t x=tr.quizSeed;
 x^=x<<13;x^=x>>17;x^=x<<5;tr.quizSeed=x;
 return bound>0?(int)(x%(uint32_t)bound):0;
}
static void schoolDeal(void){
 tr.seen=0;
 if(!tr.round){tr.quizExtra=schoolDice(3);tr.quizMix=schoolDice(4);}
 int n=capi(examLength()-tr.round,1,SCHOOL_BLOCK);
 int start=(tr.quizExtra+tr.round/SCHOOL_BLOCK)%3;
 int a=tr.round?tr.quizOrder[8]:-1,b=tr.round?tr.quizOrder[9]:-1;
 for(int retry=0;retry<32;retry++){
  bool fair=true;
  for(int i=0;i<n;i++)tr.quizOrder[i]=(i+start)%3;
  if(retry<31)for(int i=n-1;i>0;i--){
   int j=schoolDice(i+1);uint8_t x=tr.quizOrder[j];tr.quizOrder[j]=tr.quizOrder[i];tr.quizOrder[i]=x;
  }
  if(retry==31&&a==b&&b==tr.quizOrder[0]){
   uint8_t x=tr.quizOrder[1];tr.quizOrder[1]=tr.quizOrder[0];tr.quizOrder[0]=x;
  }
  int prev=a,last=b;
  for(int i=0;i<n;i++){
   if(prev==last&&last==tr.quizOrder[i])fair=false;
   prev=last;last=tr.quizOrder[i];
  }
  if(fair)break;
 }
 // Cumulative exams reserve 60% for the new course, and share the
 // remaining questions evenly among earlier levels. Mixed is equal parts.
 int tier=progress.tier[tr.mode];
 for(int i=0;i<n;i++){
  int k=schoolDice(i+1),subject=tier;
  if(tier==4)subject=(i+tr.round+tr.quizMix)%4;
  else if(!tr.practice&&tier>0&&i<n*2/5)subject=(i+tr.round*2/5+tr.quizMix)%tier;
  tr.quizTiers[i]=tr.quizTiers[k];tr.quizTiers[k]=subject;
 }
}
static int schoolTier(void){return tr.quizTiers[tr.round%SCHOOL_BLOCK];}
static bool asked(int id){
 for(int k=tr.quizBase;k<tr.round;k++)if(tr.quizUsed[k]==id)return true;
 return false;
}
static int schoolSubject(void){
 int id=1;
 for(int j=0;j<24;j++){
  id=1+schoolDice(1025);
  if((!book.filter||chart(id)[18]==book.filter)&&!asked(id))return id;
 }
 for(int cycle=0;cycle<2;cycle++){
  int found=0,pick=0;
  for(int i=1;i<=1025;i++){
   if((!book.filter||chart(i)[18]==book.filter)&&!asked(i)&&!schoolDice(++found))pick=i;
  }
  if(found)return pick;
  // Gen VI, VII and VIII have fewer than 100 species. Refill only when
  // completely exhausted and keep the last two blocks off the table.
  tr.quizBase=capi(tr.round-20,0,100);
 }
 return id;
}
static int schoolValue(int kind,int id){
 const uint8_t *r=record(id),*c=chart(id);
 if(kind<6)return r[10+kind];
 int n=0;
 switch(kind){
 case 6:return word(r+6);
 case 7:return word(r+8);
 case 8:for(int j=10;j<16;j++)n+=r[j];return n;
 case 9:return id;
 case 10:return r[11]+r[13];
 case 11:return r[12]+r[14];
 case 12:for(int j=0;j<18;j++)n+=c[j]>=4;return n;
 case 13:for(int j=0;j<18;j++)n+=c[j]==1||c[j]==2;return n;
 case 14:return c[18];
 case 15:return r[10]+r[15];
 case 16:return r[10]+r[12];
 case 17:return r[10]+r[14];
 case 18:return r[11]+r[15];
 case 19:return r[13]+r[15];
 case 20:for(int j=0;j<18;j++)n+=c[j]==0;return n;
 case 21:for(int j=0;j<18;j++)n+=c[j]==3;return n;
 case 22:for(int j=10;j<16;j++)if(r[j]>n)n=r[j];return n;
 case 23:for(int j=10;j<16;j++)if(!n||r[j]<n)n=r[j];return n;
 }
 if(kind>=SCHOOL_CLASS)return !strcmp((const char*)r+50,(const char*)record(kind-SCHOOL_CLASS)+50);
 int type=(kind-SCHOOL_SORT)%18;
 switch((kind-SCHOOL_SORT)/18){
 case 0:return r[3]==type||r[4]==type;
 case 1:return c[type]>=4;
 case 2:return c[type]==1||c[type]==2;
 default:return c[type]==0;
 }
}
static int schoolDraw(int lo,int count){return lo+schoolDice(count);}
static void scholar(int id,int tier){
 // One verified truth against two false alternatives, or three distinct
 // ordered values. Work within the chosen generation for *all* choices.
 int lo=1,hi=1025;
 if(book.filter){
  lo=id;hi=id;
  while(lo>1&&chart(lo-1)[18]==book.filter)lo--;
  while(hi<1025&&chart(hi+1)[18]==book.filter)hi++;
 }
 int count=hi-lo+1;
 static const uint8_t topics[][12]={
  {6,7,0,1,5,6,7,8,2,9,14,22},{0,1,2,3,4,5,9,14,8,12,22,23},
  {8,10,11,12,13,15,4,9,16,17,18,19},{12,13,10,11,8,15,20,21,22,23,18,19}
 };
 int kind=topics[tier][schoolDice(12)];
 if(kind==14&&book.filter)kind=9;
 if(!schoolDice(7))kind=SCHOOL_CLASS+id;
 else if(!schoolDice(3)){
  int test=schoolDice(tier+1);
  int q=SCHOOL_SORT+test*18+schoolDice(18);
  for(int j=0;j<18&&!schoolValue(q,id);j++)q=SCHOOL_SORT+test*18+(q-SCHOOL_SORT+1)%18;
  if(schoolValue(q,id))kind=q;
 }
 tr.kind=kind;tr.stage=kind<SCHOOL_SORT?schoolDice(2):0;
 int options[3]={id,id,id},best=-1;
 if(kind>=SCHOOL_SORT){
  // Pick alternatives independently of the winning slot.
  int n=1;
  for(int j=0;j<100&&n<3;j++){
   int k=schoolDraw(lo,count);
   if(!schoolValue(kind,k)&&k!=options[1]&&!sameClue(id,k))options[n++]=k;
  }
  if(n==3)best=0;
 }else{
  // Early comparisons are deliberately broad. Advanced ones prefer
  // similar values while retaining exactly one answer and no ties.
  for(int trial=0;trial<18;trial++){
   int a=id,b=schoolDraw(lo,count),c=schoolDraw(lo,count);
   int va=schoolValue(kind,a),vb=schoolValue(kind,b),vc=schoolValue(kind,c);
   if(va==vb||va==vc||vb==vc)continue;
   if((tr.stage?(va>vb||va>vc):(va<vb||va<vc)))continue;
   int gap=abs(va-vb)<abs(va-vc)?abs(va-vb):abs(va-vc);
   int score=tier==0?gap:tier==3?65536-gap:1;
   if(score>best){best=score;options[1]=b;options[2]=c;}
   if(tier==1||tier==2)break;
  }
 }
 if(best<0){
  // Anchor may itself be the lowest stat, or a generation may have too
  // few values. National numbers always have a legal strict ordering.
  int b=schoolDraw(lo,count);if(b==id)b=b==hi?lo:b+1;
  int c=schoolDraw(lo,count);while(c==id||c==b)c=c==hi?lo:c+1;
  int a=id,va=schoolValue(kind,a),vb=schoolValue(kind,b),vc=schoolValue(kind,c);
  if(kind>=SCHOOL_SORT||va==vb||vb==vc||va==vc){kind=tr.kind=9;va=a;vb=b;vc=c;}
  if(tr.stage?vb<va:vb>va){int x=a;a=b;b=x;va=vb;}
  if(tr.stage?vc<va:vc>va){int x=a;a=c;c=x;}
  options[0]=a;options[1]=b;options[2]=c;
 }
 int dir=1+schoolDice(2);
 for(int j=0;j<3;j++)tr.options[(tr.answer+dir*j)%3]=options[j];
 tr.target=options[0];
}
static bool blitzRight(int kind,int code){
 switch(kind){
 case 1:return code==1||code==2;
 case 2:return !code;
 case 3:return code==5;
 case 4:return code==1;
 case 5:return code==3;
 default:return code>=4;
 }
}
static void schoolBlitz(int id,int tier){
 const uint8_t *c=chart(id);
 static const uint8_t mix[][6]={{0,0,0,0,0,0},{0,1,0,1,0,1},{1,2,3,0,2,3},{4,3,5,2,4,3}};
 int choices[18],n=0;
 for(int j=0;j<7;j++){
  tr.kind=j==6?0:mix[tier][(schoolDice(6)+j)%6];n=0;
  for(int i=0;i<18;i++)if(blitzRight(tr.kind,c[i]))choices[n++]=i;
  if(n>0&&n<=16)break;
 }
 tr.options[tr.answer]=choices[schoolDice(n)];
 n=0;for(int i=0;i<18;i++)if(!blitzRight(tr.kind,c[i]))choices[n++]=i;
 for(int j=0;j<3;j++)if(j!=tr.answer){
  int ix=schoolDice(n);tr.options[j]=choices[ix];choices[ix]=choices[--n];
 }
 tr.limit=225-tier*35;tr.clock=tr.limit;
}
static void schoolDetect(int id,int tier){
 tr.clueKind=tr.round%3;
 if(tr.clueKind==EAR_TEST&&quiet)tr.clueKind=SILHOUETTE;
 if(tr.clueKind==SILHOUETTE&&nativeArea[id]>=8)tr.clueKind=FIELD_CLUES;
 tr.cryId=tr.clueKind==EAR_TEST?id:0;
 tr.snap=otherFamily(id);
 tr.track=-1;
 for(size_t i=0;i<sizeof ranges/sizeof *ranges;i++)if(ranges[i].species==id&&ranges[i].game==game){
  tr.track=spots[ranges[i].start][0];break;
 }
 tr.options[tr.answer]=id;
 for(int j=0;j<3;j++)if(j!=tr.answer){
  int best=-1,choice=0;
  for(int tries=0;tries<100;tries++){
   int k=1+schoolDice(1025);
   if(sameClue(k,id)||(j&&sameClue(tr.options[0],k))||(j==2&&sameClue(tr.options[1],k)))continue;
   if(chart(k)[18]!=chart(id)[18])continue;
   const uint8_t *a=record(k),*b=record(id);
   if(a[3]==b[3]&&a[4]==b[4]&&a[10]==b[10]&&a[15]==b[15])continue;
   int score=(a[3]==b[3]?4:0)+(a[4]==b[4]?1:0)+(abs(a[10]-b[10])<10)+(abs(a[15]-b[15])<10);
   if(!tier)score=8-score;
   if(score>best){choice=k;best=score;}
   if(tier==1)break;
  }
  if(!choice)for(int k=1;k<=1025;k++){
   if(chart(k)[18]!=chart(id)[18]||sameClue(k,id)||(j&&sameClue(tr.options[0],k))||(j==2&&sameClue(tr.options[1],k)))continue;
   choice=k;break;
  }
  tr.options[j]=choice;
 }
}
static void quizNext(void){
 tr.labPrize=0;tr.scene=LIVE;tr.age=0;tr.sel=0;tr.stamp=tr.prize=tr.medal=false;
 tr.good=tr.newFind=tr.record=tr.contract=false;tr.note=0;tr.quizRight=false;
 if(!tr.round){
  unsigned code=(uint32_t)progress.clears[tr.mode][progress.tier[tr.mode]]*0x9e3779b9u+(unsigned)progress.prestige*1024u+tr.mode*100u+progress.tier[tr.mode]*10u+book.filter;
  tr.quizSeed=tr.practice?(unsigned)dice(2147483647)+1u:birthMix(0x5b3f1401u+code);
  if(!tr.quizSeed)tr.quizSeed=1;
 }
 if(!(tr.round%SCHOOL_BLOCK))schoolDeal();
 int id=schoolSubject();
 tr.answer=tr.quizOrder[tr.round%10];tr.target=id;
 int tier=schoolTier();
 if(tr.mode==BLITZ)schoolBlitz(id,tier);
 else if(tr.mode==DETECT)schoolDetect(id,tier);
 else{
  scholar(id,tier);
  // If a comparison changed the winning species, avoid a repeated answer.
  if(asked(tr.target)){
   tr.answer=tr.quizOrder[tr.round%10];tr.target=id;
   tr.kind=SCHOOL_SORT+record(id)[3];tr.stage=0;
   tr.options[tr.answer]=id;
   int order=1+schoolDice(2),take=1;
   for(int k=1+schoolDice(1025),i=0;i<1025&&take<3;i++,k=k%1025+1){
    if((!book.filter||chart(k)[18]==book.filter)&&!schoolValue(tr.kind,k))tr.options[(tr.answer+order*take++)%3]=k;
   }
  }
 }
 tr.quizUsed[tr.round]=tr.target;tr.previous[tr.history++%SCHOOL_BLOCK]=tr.target;
}
static void quizAnswer(bool timeout){
 if(tr.practice&&!timeout)studyAnswer();
 tr.cryId=0;
 bool ok=!timeout&&tr.sel==tr.answer;tr.quizRight=ok;
 if(ok){
  tr.progress++;tr.seen|=1<<(tr.round%10);
  tr.combo++;if(tr.combo>tr.comboBest)tr.comboBest=tr.combo;
  int gain=(tr.mode==DETECT&&tr.age<100?15:10)+capi(tr.combo,1,15)+(tr.mode==BLITZ&&!book.blitzFree?tr.clock/18:0);
  tr.score+=teamScore(gain);
  rewards(tr.mode,5+capi(tr.combo,0,6),1,tr.target);
 }else tr.combo=0;
 tr.round++;tr.quizDone=tr.round>=examLength();
 finishTrip(tr.quizDone?tr.progress>=examTarget():ok);
}

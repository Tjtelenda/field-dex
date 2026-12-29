#pragma once
static void schoolHeading(bool reviewed){
 char title[28];int n=reviewed?tr.round:tr.round+1;
 const char *name=tr.mode==DETECT?"DETECT":tr.mode==PROF?"PROF":"TYPE LAB";
 if(reviewed)name=tr.quizRight?"CORRECT":"REVIEW";
 snprintf(title,sizeof title,"%s %d/%d",tr.practice&&!reviewed?"PRACTICE":name,n,examLength());
 header(title);
 int done=reviewed?(tr.round-1)%10+1:tr.round%10;
 for(int i=0;i<10;i++){
  int c=i<done?((tr.seen>>i)&1?TEAL:RED):i==done&&!reviewed?SUN:DIM;
  rect(4+i*12,15,12,3,BG);rect(4+i*12,15,10,2,c);
 }
}
static void professorAsk(void){
 static const char *const topic[]={"HP","ATTACK","DEFENSE","SP ATK","SP DEF","SPEED","HEIGHT","WEIGHT","STAT SUM","DEX NO.","ATK + SP ATK","DEF + SP DEF","WEAK COUNT","RESIST COUNT","GENERATION","HP + SPEED","HP + DEF","HP + SP DEF","ATK + SPEED","SP ATK + SPE","IMMUNITIES","1X TYPES","PEAK STAT","BASE MIN"};
 if(tr.kind==12||tr.kind==13||tr.kind==20||tr.kind==21){
  const char *label=tr.kind==12?"WEAKNESSES":tr.kind==13?"RESISTANCES":topic[tr.kind];
  pr(20,SUN,"%s %s?",tr.stage?"FEWEST":"MOST",label);
 }else if(tr.kind<SCHOOL_SORT)pr(20,SUN,"%s %s?",tr.stage?"LOWEST":"HIGHEST",topic[tr.kind]);
 else if(tr.kind>=SCHOOL_CLASS){
  const char *category=(const char*)record(tr.kind-SCHOOL_CLASS)+50;
  const char *suffix=strstr(category," Pokemon");
  if(strlen(category)>20&&suffix)pr(20,SUN,"%.*s PKMN?",(int)(suffix-category),category);
  else pr(20,SUN,"%.20s?",category);
 }else{
  static const char *const form[]={"TYPE","WEAK TO","RESISTS","IMMUNE TO"};
  int code=tr.kind-SCHOOL_SORT;
  if(code<18)pr(20,SUN,"%s TYPE?",types[code]);
  else pr(20,SUN,"%s %s?",form[code/18],types[code%18]);
 }
}
static const char *hitText(int code){
 static const char *const tags[]={"0X","1/4X","1/2X","1X","2X","4X"};
 return tags[code];
}
static void quizDraw(void){
 schoolHeading(false);
 if(tr.mode==DETECT)quizPrompt();
 else if(tr.mode==BLITZ){
  static const char *const ask[]={"SUPER EFFECTIVE?","RESISTED HIT?","NO EFFECT?","WHICH HITS 4X?","WHICH HITS 1/4X?","WHICH HITS 1X?"};
  const uint8_t *r=record(tr.target);
  fieldFront(tr.target,17,46-waveTri(tr.tick/5,2),29,24,false);
  text(35,19,quizName(tr.target),1,SUN);
  text(35,28,types[r[3]],1,IVORY);
  if(r[4]<18)text(35,37,types[r[4]],1,IVORY);
  pr(46,TEAL,"%s",ask[tr.kind]);
  if(!book.blitzFree)rect(6,55,116*tr.clock/tr.limit,3,tr.clock<tr.limit/3?RED:TEAL);
 }else{
  professorAsk();
  for(int i=0;i<3;i++){
   int x=23+41*i;
   if(tr.sel==i)rect(x-16,29,32,29,0x1271);
   fieldFront(tr.options[i],x,56-(tr.sel==i?waveTri(tr.tick/4,2):0),30,25,false);
  }
 }
 for(int i=0;i<3;i++){
  int y=60+i*18;
  rect(5,y,118,15,tr.sel==i?SUN:DIM);
  pr(y+4,tr.sel==i?BG:IVORY,"%.19s",tr.mode==BLITZ?types[tr.options[i]]:quizName(tr.options[i]));
 }
 keysBar("Next","Guess");
}
static void schoolFeedback(void){
 schoolHeading(true);
 if(tr.mode==PROF)professorAsk();
 else if(tr.mode==BLITZ)pr(20,SUN,"VS %.14s",quizName(tr.target));
 else pr(20,SUN,"GEN %d / NO. %04d",chart(tr.target)[18],tr.target);
 if(tr.mode==DETECT){
  fieldFront(tr.target,64,65-(tr.age<12?waveTri(tr.age,3):0),52,34,false);
  pr(69,IVORY,"%.18s",quizName(tr.target));
 }else{
  for(int i=0;i<3;i++){
   int id=tr.options[i],y=33+i*15;
   int color=tr.answer==i?TEAL:tr.sel==i&&!tr.quizRight&&(tr.mode!=BLITZ||tr.clock)?RED:IVORY;
   const char *name=tr.mode==BLITZ?types[id]:quizName(id);
   char b[28];
   if(tr.mode==BLITZ)snprintf(b,sizeof b,"%s",hitText(chart(tr.target)[id]));
   else{
    int v=schoolValue(tr.kind,id);
    if(tr.kind==6||tr.kind==7)snprintf(b,sizeof b,"%d.%d%s",v/10,v%10,tr.kind==6?"M":"KG");
    else if(tr.kind>=SCHOOL_SORT)snprintf(b,sizeof b,"%s",v?"YES":"NO");
    else snprintf(b,sizeof b,"%d",v);
   }
   if(tr.answer==i)rect(3,y-3,122,13,DIM);
   text(5,y,name,1,color);text(123-(int)strlen(b)*6,y,b,1,color);
  }
 }
 pr(83,IVORY,"RIGHT %d / %d",tr.progress,tr.round);
 int goal=examTarget(),left=examLength()-tr.round,need=goal-tr.progress;
 if(tr.practice){
  int tier=progress.tier[tr.mode];
  if(examReady(tr.mode,tier))pr(99,SUN,"EXAM READY");
  else pr(99,TEAL,"PREP %u / %d",studiedNow(tr.mode,tier),studyQuota(tier));
 }else if(tr.quizDone)pr(99,SUN,"PASS MARK %d/%d",goal,examLength());
 else if(need<=0)pr(99,TEAL,"PASS / %d LEFT",left);
 else if(need>left)pr(99,TEAL,"STUDY / %d LEFT",left);
 else pr(99,TEAL,"NEED %d / %d LEFT",need,left);
 if(tr.quizDone)keysBar("Results","Results");else keysBar("Camp","Next");
}

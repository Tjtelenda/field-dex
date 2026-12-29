#pragma once
/* Prevalidated, immutable team.bin. All offsets are relative, little-endian
 * and may be unaligned on the flash mapping. See team/pack.py. */
#include "team_pack.h"
enum {TM_VERSION,TM_MASK,TM_ROWS,TM_ROWS_DATA,TM_MOVES,TM_HISTORY,TM_PATCH,TM_TM_INDEX,
      TM_TM,TM_GYM_INDEX,TM_GYMS,TM_WILD_INDEX,TM_WILD,TM_WORDS,TM_MOVE_COUNT=920};
static uint32_t tm32(const uint8_t *p){return (uint32_t)word(p)|((uint32_t)word(p+2)<<16);}
static const uint8_t *tmTable(int k){return teamData+tm32(teamData+8+4*k);}
static const char *tmString(int k){return (const char*)tmTable(TM_WORDS)+k;}
static int tmGroup(void){return tmTable(TM_VERSION)[playing];}
static uint32_t tmMask(void){return 1u<<tmGroup();}
static const uint8_t *tmMeta(int id){return tmTable(TM_MOVES)+(id-1)*14;}
static const char *tmMove(int id){return tmString(word(tmMeta(id)));}
static bool tmAvailable(int id){
 return id>0&&id<=TM_MOVE_COUNT&&(tm32(tmMeta(id)+2)&tmMask());
}
static const uint8_t *tmStat(int id){
 const uint8_t *ix=tmTable(TM_HISTORY)+id*2,*p=tmTable(TM_PATCH),*end=p+word(ix+2);
 for(p+=word(ix);p<end;p+=10)if(tm32(p)&tmMask())return p+4;
 return tmMeta(id)+8;
}
static const char *tmMachine(int id){
 const uint8_t *ix=tmTable(TM_TM_INDEX)+id*2,*p=tmTable(TM_TM),*end=p+word(ix+2);
 for(p+=word(ix);p<end;p+=3)if(p[0]==tmGroup())return tmString(word(p+1));
 return "MACHINE";
}
typedef struct {const uint8_t *p,*end,*masks;uint32_t mask;int move,how,lv;} TmScan;
static TmScan tmLearn(int species){
 const uint8_t *q=tmTable(TM_ROWS)+4*species,*p=tmTable(TM_ROWS_DATA);
 return (TmScan){p+tm32(q),p+tm32(q+4),tmTable(TM_MASK),tmMask(),0,0,0};
}
static bool tmNext(TmScan *s){
 while(s->p<s->end){
  const uint8_t *p=s->p;
  int code=word(p),how=(code>>10)&15;
  s->p+=3+(how==1);
  if(!(tm32(s->masks+4*((p[2]<<2)|(code>>14)))&s->mask))continue;
  s->move=code&1023;s->how=how;s->lv=how==1?p[3]:0;
  return true;
 }
 return false;
}
static bool tmKnown(int i,int id){
 if(i<1||i>1025)return false;
 TmScan s=tmLearn(i);
 while(tmNext(&s)){
  if(!id||id==s.move)return true;
  if(s.move>id)break;
 }
 return false;
}
static void tmMethod(char *b,int how,int lv,int id){
 static const char *const names[]={"","LEVEL","EGG","TUTOR","MACHINE","STADIUM","LIGHT BALL","PURIFY","SHADOW","PURIFY","FORM","CUBE","TRAIN","REMINDER"};
 if(how==1&&lv)snprintf(b,22,"LEVEL %d",lv);
 else snprintf(b,22,"%s",how==1?"START / EVOLVE":how==4?tmMachine(id):names[how]);
}
static int tmGyms(void){
 const uint8_t *p=tmTable(TM_GYM_INDEX)+2*playing;
 return (word(p+2)-word(p))/35;
}
static const uint8_t *tmGym(int k){return tmTable(TM_GYMS)+word(tmTable(TM_GYM_INDEX)+2*playing)+35*k;}
static const char *tmLeader(int k){return tmString(word(tmGym(k)+2));}
static int tmBadge(int k){return tmGroup()==11?(k<3?0:k-2):k;}
static int tmStages(void){return playing==47?1:tmGyms()?tmBadge(tmGyms()-1)+1:0;}
static const uint8_t *tmHunt(int i){
 const uint8_t *p=tmTable(TM_WILD_INDEX)+2*playing;
 return tmTable(TM_WILD)+word(p+2*i);
}
typedef struct {uint16_t id,move[4];uint8_t level,reserved;} TeamSlot;
typedef struct {TeamSlot slots[6];uint8_t badges,stamp;} TeamRoster;
_Static_assert(sizeof(TeamRoster)*54<=4004,"team save capacity");
static TeamRoster tmParty;
static void tmStore(void){
 tmParty.stamp=1;
 memcpy(extras.team+playing*sizeof tmParty,&tmParty,sizeof tmParty);prefDirty=true;
}
static void tmLoad(void){
 memcpy(&tmParty,extras.team+playing*sizeof tmParty,sizeof tmParty);
 if(tmParty.stamp!=1)memset(&tmParty,0,sizeof tmParty);
 if(tmParty.badges>tmStages())tmParty.badges=0;
 for(int i=0;i<6;i++){
  TeamSlot *a=tmParty.slots+i;
  if(!tmKnown(a->id,0)){*a=(TeamSlot){0};continue;}
  if(a->level>100)a->level=0;
  for(int j=0;j<4;j++)if(a->move[j]&&!((playing==1||playing==2||playing==3)&&a->reserved==0xb1&&a->move[j]<=165)&&!tmKnown(a->id,a->move[j]))a->move[j]=0;
 }
}
static int tmSlotOf(int id){
 for(int k=0;k<6;k++)if(tmParty.slots[k].id==id)return k;
 return -1;
}
static bool tmFits(int move){return move>0&&tmMeta(move)[6]!=1&&eraType(playing,tmStat(move)[0]);}
static unsigned tmCoverage(int type,int skip){
 unsigned coverage=0;
 for(int i=0;i<6;i++){
  TeamSlot *a=tmParty.slots+i;
  if(i==skip||!a->id)continue;
  for(int j=0;j<4;j++)if(tmFits(a->move[j])&&eraSingle(eraGeneration(playing),tmStat(a->move[j])[0],type)>3){
   coverage++;break;
  }
 }
 return coverage;
}
static bool tmLevitates(int id);
static unsigned tmWeak(int type,int skip){
 unsigned weak=0;uint8_t m[18];
 for(int i=0;i<6;i++)if(i!=skip&&eraChart(playing,tmParty.slots[i].id,m)&&m[type]>3&&!(type==8&&tmLevitates(tmParty.slots[i].id)))weak++;
 return weak;
}
typedef struct {int id,move,power,score,how,lv,type,slot;const char *where;} TmChoice;
static bool tmLevitates(int id){
 if(eraGeneration(playing)<3||playing==39||playing==47)return false;
 switch(id){
 case 92:case 93:case 109:case 110:case 200:case 329:case 330:case 337:case 338:case 343:case 344:
 case 355:case 380:case 381:case 480:case 481:case 482:case 488:case 602:case 635:case 738:case 358:case 429:case 433:case 479:case 603:case 604:case 615:return true;
 case 94:return eraGeneration(playing)<7;
 default:return false;
 }
}
static int tmMoveScore(int move,const uint8_t *vs,int t1,int t2){
 if(!tmFits(move))return 0;
 const uint8_t *m=tmStat(move);int type=m[0];
 if(vs[type]<4||vs[type]>5||!m[1])return 0;
 // Avoid self-KO and fixed-damage moves in recommendations.
 switch(move){
 case 49:case 68:case 69:case 82:case 90:case 101:case 117:case 120:case 149:case 153:
 case 162:case 243:case 283:case 329:case 515:case 707:case 877:return 0;
 default:break;
 }
 return vs[type]*1000+(t1==type||t2==type?150:0)+m[1]*(m[2]?m[2]:100)/100;
}
static TmChoice tmBest(int id,int level,int slot,const uint8_t *vs,bool wild){
 TmChoice c={0};int a,b;
 if(excludedAttacker(id)||!eraSpecies(playing,id,&a,&b))return c;
 if(slot>=0)for(int i=0;i<4;i++){
  int j=tmParty.slots[slot].move[i],v=tmMoveScore(j,vs,a,b);
  if(v&&v+4000>c.score)c=(TmChoice){id,j,vs[tmStat(j)[0]],v+4000,0,0,tmStat(j)[0],slot,NULL};
 }
 if(c.id)return c;
 TmScan s=tmLearn(id);
 while(tmNext(&s)){
  if(s.how==1&&s.lv>level)continue;
  if(wild&&s.how!=1)continue;
  if(s.how!=1&&s.how!=3&&s.how!=4&&s.how!=13)continue;
  int v=tmMoveScore(s.move,vs,a,b);if(!v)continue;
  if(s.how==1)v+=300;
  if(v>c.score)c=(TmChoice){id,s.move,vs[tmStat(s.move)[0]],v,s.how,s.lv,tmStat(s.move)[0],slot,NULL};
 }
 return c;
}
typedef struct {uint8_t vs[18];int target,type,risk,level;bool defensive;} TmNeed;
static TmNeed tmTarget(int gym,int n){
 const uint8_t *p=tmGym(gym)+5+n*5;
 TmNeed v={.target=word(p),.type=p[3],.risk=p[4],.level=p[2]};
 eraMatch(playing,p[3],p[4],v.vs);
 if(tmLevitates(v.target))v.vs[8]=0;
 return v;
}
static TmNeed tmGap(int t,bool defense){
 TmNeed v={.type=t,.risk=255,.defensive=defense,.level=100};eraMatch(playing,t,t,v.vs);
 return v;
}
static int tmResistance(int id,TmNeed *v){
 uint8_t m[18];if(!eraChart(playing,id,m))return 255;
 if(tmLevitates(id))m[8]=0;
 return v->risk<18&&m[v->risk]>m[v->type]?m[v->risk]:m[v->type];
}
static TmChoice tmPartyPick(TmNeed *v){
 TmChoice best={0};
 for(int i=0;i<6;i++){
  TeamSlot *a=tmParty.slots+i;if(!a->id||excludedAttacker(a->id))continue;
  TmChoice c=tmBest(a->id,a->level?a->level:v->level,i,v->vs,false);
  if(!c.id)continue;
  int risk=tmResistance(c.id,v);
  if(risk>3)c.score-=1100;
  if(risk<3)c.score+=350;
  if(c.score>best.score)best=c;
 }
 return best;
}
static int tmReplacement(TmNeed *v){
 int score=-999,index=0;
 for(int i=0;i<6;i++){
  TeamSlot *a=tmParty.slots+i;
  if(!a->id)return i;
  int rank=tmResistance(a->id,v)*10;
  for(int t=0;t<18;t++)if(eraType(playing,t)&&tmCoverage(t,-1)&&!tmCoverage(t,i))rank-=4;
  if(rank>score){index=i;score=rank;}
 }
 return index;
}
enum {TM_PICKS=5};
static TmChoice tmOptions[TM_PICKS];
static int tmOut;
static int tmWild(TmNeed *v){
 int n=0;tmOut=tmReplacement(v);
 const uint8_t *end=tmHunt(1);
 for(const uint8_t *p=tmHunt(0);p<end;p+=5){
  int id=word(p);if(p[2]>tmParty.badges||tmSlotOf(id)>=0||excludedAttacker(id)||!tmKnown(id,0))continue;
  int risk=tmResistance(id,v);
  if(v->defensive&&risk>=3)continue;
  TmChoice c=tmBest(id,v->level,-1,v->vs,true);
  if(!c.id){
   if(!v->defensive)continue;
   c=(TmChoice){.id=id,.slot=-1};
  }
  if(risk>3)c.score-=1050;
  if(risk<3)c.score+=300*(3-risk);
  c.where=tmString(word(p+3));
  int k=0;while(k<n&&tmOptions[k].score>=c.score)k++;
  if(k>=TM_PICKS)continue;
  if(n<TM_PICKS)n++;
  for(int j=n-1;j>k;j--)tmOptions[j]=tmOptions[j-1];
  tmOptions[k]=c;
 }
 return n;
}

#pragma once
// The renderer cannot roll a reward, change friendship, or consume the game
// RNG. Cues use the simulation frame and the same partner slots in idle/visit.
enum { PAL_SOLO,PAL_GREET,PAL_CHASE,PAL_NAP,PAL_GIFT,PAL_FOLLOW,PAL_PAIR };
typedef struct {int a,b,phase,kind;int x[3],foot[3];} PalScene;
static PalScene palScene(int z,int n,int t){
 PalScene scene={0};
 if(n<2||garden.wait||garden.depth>VISIT)return scene;
 int first=(t/220+z)%n;
 if(wlAwaySlot(z,first))first=(first+1)%n;
 int second=(first+1)%n;
 if(wlAwaySlot(z,second))second=(second+1)%n;
 if(first==second||wlAwaySlot(z,first)||wlAwaySlot(z,second))return scene;
 if(garden.depth==VISIT&&(garden.focus==first||garden.focus==second))return scene;
 int minute=t%220;
 if(minute>=145)return scene;
 Individual *one=atHome(z,first),*two=atHome(z,second);
 int score=palScore(colony.home[z][first],colony.home[z][second]);
 int na=natureOf(one),nb=natureOf(two);
 // Rotate scenes even in the presence of a favourite. Limit naps to
 // residents who can settle on the ground or seabed.
 int choice=(t/(220*n)+z+first)%7,kind=PAL_GREET;
 if((na==PAL_TIMID||nb==PAL_TIMID)&&score<6&&choice%2)return scene;
 bool resting=(ways[one->species]==0||ways[one->species]==3)&&(ways[two->species]==0||ways[two->species]==3);
 if(score>=36&&choice==0)kind=PAL_GIFT;
 else if(resting&&score>=12&&(choice==1||((dayPart()==3||na==PAL_LAZY||nb==PAL_LAZY)&&choice>=5)))kind=PAL_NAP;
 else if(choice==2&&one->born!=two->born&&book.tides-(one->born>two->born?one->born:two->born)<60){
  if(one->born>two->born){int v=first;first=second;second=v;}
  kind=PAL_FOLLOW;
 }else if(choice==3||choice==4||na==PAL_PLAYFUL||nb==PAL_PLAYFUL)kind=PAL_CHASE;
 if((t/(220*n))%3==1||choice==6)kind=PAL_PAIR;
 scene.a=first;scene.b=second;scene.kind=kind;scene.phase=minute;return scene;
}
static int palPose(PalScene *s,int k,int z,int count,int t,int *x,int *foot,int *frame){
 Individual *p=atHome(z,k);
 if(!p->species)return -1;
 int nature=natureOf(p),motion=ways[p->species],phase=(t+(int)(p->serial%470))%470;
 bool ground=motion==0||motion==3;
 int symbol=-1;
 if(s->kind&&(k==s->a||k==s->b)){
  int u=s->phase,other=k==s->a?s->b:s->a,side=other>k?1:-1;
  int reach=capi(u<72?u:144-u,0,32);
  bool adjacent=abs(other-k)==1;
  if(s->kind==PAL_PAIR){
   SafariPair pair=safariPair(z,s->a,s->b);
   int beat=(u+(k==s->a?0:12))%24;
   if(pair.kind==MOOD_GRUMP){
    *x-=side*reach/6;
    if(u>32&&u<110){*x+=(u/3)%3-1;symbol=k==s->a?7:8;}
   }else{
    if(adjacent)*x+=side*reach/6;
    if(u>25&&u<120){
     if(pair.kind==MOOD_SHELTER){*frame=t/24%2;symbol=3;}
     else if(pair.kind==MOOD_MIRROR){*frame=(u/8)%4;symbol=6;}
     else{
      if(ground&&motion==0)*foot-=waveTri(beat,6);
      if(pair.kind==MOOD_RACE){*x+=side*(waveTri(u,8)-4);*frame=2+u/4%2;}
      if(beat<17)symbol=pair.kind==MOOD_SPARK?3:pair.kind==MOOD_RACE?1:5;
     }
    }
   }
  }else if(s->kind==PAL_CHASE||s->kind==PAL_FOLLOW){
   int delay=k==s->b?14:0;
   int dx=waveTri(24+u-delay,24)-12;
   *x+=dx*reach/32;
   if(ground){*frame=2+(u/4)%2;if(motion==0&&s->kind==PAL_CHASE)*foot-=waveTri(u+delay,4);}
   if(u>75&&u<100)symbol=k==s->a?5:3;
  }else{
   if(adjacent)*x+=side*reach/5;
   if(u>28&&u<114){
    if(s->kind==PAL_NAP){*frame=t/28%2;symbol=2;}
    else if(s->kind==PAL_GIFT)symbol=k==s->a?0:u>65?3:6;
    else if(u<67||k==s->b)symbol=k==s->a?5:3;
   }
  }
 }else if(ground&&(nature==PAL_LAZY?phase<200:phase>=360&&phase<435)){
  int home=palPlace(p)-1;
  *x+=home*waveTri(phase/4,8);
  *frame=t/30%2;symbol=2;
 }else if(nature==PAL_CURIOUS&&phase<135){
  *x+=(*x>64?1:-1)*waveTri(phase,12)/2;symbol=6;
 }else if(nature==PAL_SOCIAL&&phase<110)symbol=3;
 else if(nature==PAL_PLAYFUL&&phase<150){
  if(!motion)*foot-=waveTri(phase,6);
  *frame=2+t/4%2;symbol=5;
 }else if(nature==PAL_TIMID&&phase<125){
  *x+=(*x<64?-1:1)*waveTri(phase/4,8);*frame=t/20%2;
 }else if(nature==PAL_ADVENTURE&&phase<145){
  *x+=waveTri(phase,18)-9;*frame=2+t/4%2;
 }else if(nature==PAL_HUNGRY&&phase<82)symbol=0;
 if(z==4&&ground)*x=capi(*x,meadowX(k,count,-5),meadowX(k,count,5));
 return symbol;
}
static void palParcel(const PalScene *s){
 if(s->kind!=PAL_GIFT||s->phase<40||s->phase>100)return;
 int u=s->phase-40;
 int x=s->x[s->a]+(s->x[s->b]-s->x[s->a])*u/60;
 int y=s->foot[s->a]+(s->foot[s->b]-s->foot[s->a])*u/60-10-u*(60-u)/36;
 rect(x-5,y-4,11,10,BG);rect(x-4,y-3,9,8,RED);rect(x-5,y-2,11,2,SUN);rect(x-1,y-4,3,9,SUN);
 rect(x-4,y-6,3,2,SUN);rect(x+2,y-6,3,2,SUN);
}

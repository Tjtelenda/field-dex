#define main base_main
#include "research_test.c"
#undef main
#include "main/team_pack.h"
static uint8_t const *teamData;
#include "main/team.h"
static void teamShot(void){
 render(0,NULL);fwrite(display,1,sizeof display,shots);
}
static void tmRight(int pane){assert(tmui.v.view==pane);teamKey(2);}
static void tmEnter(const char *s){
 assert(tmui.v.view==T_FIND);strcpy(draft,s);rowKey=5;letterKey=-1;teamKey(2);
}
static void tmSelect(int v,int pos){
 assert(tmui.v.view==v&&pos<tmui.v.n);
 while(tmui.v.pos!=pos)teamKey(1);
 teamKey(2);
}
static void packChecks(void){
 int editions=0,leaders=0,wild=0,rows=0;
 for(int i=1;i<=53;i++){
  chooseTitle(i);if(!tmGroup())continue;
  editions++;tmLoad();int count=0;leaders+=tmGyms();
  for(int id=1;id<=1025;id++){
   TmScan s=tmLearn(id);int last=0,n=0;
   while(tmNext(&s)){
    assert(s.move>=last&&tmAvailable(s.move)&&s.how>0&&s.how<=13&&s.lv<=100);
    const uint8_t *stat=tmStat(s.move);
    assert(*tmMove(s.move)&&*tmString(word(stat+4)));
    assert(stat[0]<18||stat[0]==255);
    char b[24];tmMethod(b,s.how,s.lv,s.move);assert(*b);
    last=s.move;n++;
   }
   if(n)count++;
   assert(n<1026);rows+=n;
  }
  int spots=(tmHunt(1)-tmHunt(0))/5;
  wild+=spots;
  printf("%2d %-18s %d species, %d spots, %d leaders\n",i,games[i-1].name,count,spots,tmGyms());
  for(int k=0;k<tmGyms();k++){
   assert(tmGym(k)[4]&&tmGym(k)[4]<=6);teamVoice(word(tmGym(k)));assert(tmui.v.view==T_ENEMY);
   for(int j=0;j<tmGym(k)[4];j++){
    TmNeed v=tmTarget(k,j);
    assert(v.target>=1&&v.target<=1025&&v.level&&v.level<=100&&v.type<18&&(v.risk==255||v.risk<18));
    assert(v.vs[0]!=255);
    tmParty.badges=tmBadge(k);
    int n=tmWild(&v);
    for(int t=0;t<n;t++){
     TmChoice c=tmOptions[t];assert(c.id&&c.power>=4&&c.move&&!excludedAttacker(c.id)&&*c.where&&c.lv<=v.level&&tmKnown(c.id,c.move));
    }
   }
  }
 }
 assert(editions==38&&leaders==316&&wild==2686&&rows==1016379);printf("%d editions %d leaders %d wild %d rows\n",editions,leaders,wild,rows);
}
static void uiChecks(void){
 chooseTitle(10);teamOpen(0);assert(bank()==11&&tmStat(85)[1]==95&&tmKnown(25,85)&&!tmKnown(1025,0));
 teamShot();tmRight(T_MENU);tmRight(T_SLOTS);teamShot();tmEnter("ZZZ");assert(tmui.note);tmEnter("PIKA");teamShot();
 tmRight(T_MATCHES);teamShot();tmRight(T_SET);assert(tmMember()->id==25);teamShot();
 tmRight(T_SLOTS);tmRight(T_MEMBER);tmRight(T_MOVES);tmRight(T_MOVESLOT);tmEnter("THUNDERB");
 assert(tmui.ids[0]==85);teamShot();tmRight(T_LIST);teamShot();tmRight(T_DETAILS);teamShot();teamKey(3);
 tmSelect(T_DETAILS,1);teamShot();tmRight(T_LEARNERS);teamShot();teamKey(3);teamKey(3);tmSelect(T_DETAILS,2);assert(tmMember()->move[0]==85);teamShot();
 tmBack();tmSelect(T_MEMBER,1);tmSelect(T_LEVEL,35);assert(tmMember()->level==35);assert(tmCoverage(2,-1)==1&&tmWeak(8,-1)==1);
 tmBack();tmBack();tmSelect(T_MENU,1);teamKey(1);teamKey(1);teamShot();
 tmStore();assert(journalAppend());memset(extras.team,0,sizeof extras.team);assert(journalRead());chooseTitle(10);tmLoad();assert(tmParty.slots[0].id==25);
 teamOpen(1);teamShot();tmSelect(T_GYMS,1);teamShot();tmRight(T_ENEMY);assert(tmui.best.id==25&&tmui.best.move==85&&tmui.best.how==0);teamShot();
 act(9015);assert(tmui.v.view==T_ENEMY&&!strcmp(tmLeader(tmui.leader),"SABRINA"));tmParty.badges=5;teamShot();tmRight(T_ENEMY);teamShot();tmRight(T_PLAN);teamShot();
 chooseTitle(40);teamOpen(0);assert(!tmParty.slots[0].id&&tmStat(85)[1]==90);
 chooseTitle(10);teamOpen(2);assert(tmParty.slots[0].level==35);tmSelect(T_MOVE_HOME,2);tmEnter("PIK");tmRight(T_MATCHES);tmBack();assert(tmui.v.view==T_MATCHES&&tmui.ids[0]==25);
 teamVoice(9087);assert(tmui.v.view==T_GYMS&&tmui.note);
}
int main(void){
 static uint8_t pack[TEAM_SIZE];
 FILE *f=fopen("field.bin","rb");assert(f&&fread(data,1,sizeof data,f)==sizeof data);fclose(f);rom=data;fb=display;
 f=fopen("dist/team.bin","rb");assert(f&&fread(pack,1,sizeof pack,f)==sizeof pack);fclose(f);
 setbuf(stdout,NULL);initTest();drawTeam=teamDraw;keyTeam=teamKey;openTeam=teamOpen;invokeTeam=teamVoice;
 teamOpen(0);assert(tmui.v.view==T_MISSING);teamData=pack;teamOpen(0);assert(tmui.v.view==T_GAMES);teamKey(2);
 packChecks();shots=fopen("private/team.raw","wb");assert(shots);uiChecks();fclose(shots);
 for(int i=0;i<20000;i++){
  if(page!=TEAM_VIEW||!(i%100))teamOpen(rand()%3);
  assert(tmui.v.n>0&&tmui.v.pos>=0&&(tmui.v.view==T_GAMES||tmui.v.pos<tmui.v.n));
  teamKey(rand()%3+1);render(i,NULL);
 }
 puts("TEAM TEST OK");
}

#pragma once
static void labNest(int t,int shell,bool boosted,bool ready){
 int accent=coat[(shell-1)&7];
 int x=64+(ready&&t%32<12?waveTri(t,4)-2:0);
 for(int i=0;i<8;i++){
  int h=(i*11+t/2)%36;int xx=26+i*11;
  if(xx<45||xx>82)twinkle(xx,74-h,1+(h<7),blend565(BG,boosted?TEAL:accent,29-h/2));
 }
 for(int j=0;j<7;j++){
  int w=32-abs(3-j)*3;
  rect(64-w,71+j,2*w,1,j==4?accent:j==5?TEAL:DIM);
 }
 if(boosted){
  for(int d=-1;d<=1;d+=2){
   rect(63+d*26,37,3,33,0x22b2);rect(63+d*26,36+waveTri(t,27),3,7,TEAL);
   rect(60+d*26,33,9,4,TEAL);rect(60+d*26,69,9,4,TEAL);
  }
 }
 if(ready)eggHop(x,71,2,t);else eggSprite(x,71,2,t);
 // The pedestal retains each shell's identity without tinting the artwork.
 for(int k=0;k<6;k++)rect(47+k*6,74,4,2,((shell-1)>>k)&1?IVORY:accent);
 if(ready){twinkle(42,44,1+waveTri(t/2,3),SUN);twinkle(84,57,1+waveTri(t/3,3),IVORY);}
}
static void labReveal(void){
 int a=tr.age,t=tr.tick,id=tr.catchId;
 bool shiny=hatchedShiny();
 int glow=shiny?SUN:TEAL;
 header(a<38?"HATCH LAB":shiny?"SHINY HATCH":"WELCOME");
 for(int y=17;y<91;y+=2)rect(0,y,128,2,blend565(0x1010,glow,capi(10-abs(54-y)/4,0,10)));
 if(a<42){
  int shake=a<10?0:(waveTri(a,4)-2)*(a<19?1:2);
  int d=capi(a-24,0,18);
  if(a<10)eggHop(64,72,2,a);
  else if(a<19)eggPoseDraw(64+shake,74,3,0,0);
  else eggPoseDraw(64+shake,81,3,15+(a&1),d);
  if(a>=24){
   int radius=capi(d*4,0,22);
   if(a>32)radius=capi((39-a)*3,0,22);
   orb(64,58,radius,blend565(IVORY,glow,d));
   if(radius>2)orb(64,56,radius-2,0xffff);
   for(int k=0;k<12;k++){
    int x=64+(k%2?1:-1)*(d*(k%3+2));
    int y=52+(k%6-3)*d/2+d*d/14;
    if(x>2&&x<125&&y>=20&&y<=86)twinkle(x,y,1+(k+d)%3,k%3?IVORY:glow);
   }
  }
 }
 if(a>=32&&frame_start[id]){
  const uint8_t *p=frames_data+frame_start[id]-1;
  int zoom=5;
  for(int q=0;q<2;q++){
   const uint8_t *f=p+38+word(p+30+q*2);
   zoom=capi(zoom,1,87/f[0]);zoom=capi(zoom,1,59/f[1]);
  }
  int rise=capi(a-32,0,12);
  int bounce=rise*(12-rise)/4;
  int size=capi(1+rise/2,1,zoom);
  rect(36,82,56,3,0x18a9);
  const uint8_t *pose=p+38+word(p+30+2*((t/8)&1));
  int floor=capi(81-bounce,17+pose[1]*size,81);
  residentTint(id,64,floor,(t/8)&1,size,shiny);
  for(int j=0;j<14;j++){
   int travel=capi(a-32,0,15),dir=(j&1)?1:-1;
   int x=64+dir*travel*(3+(j%3))/1;
   int y=57-((j*17+t/2)%55)+24;
   if(x<4||x>124)continue;
   twinkle(x,y,waveTri(t/2+j,3),j%2?IVORY:glow);
  }
 }
 if(a<38)pr(99,SUN,"%s",a<15?"IT'S MOVING":"THE SHELL OPENS");
 else {pr(99,shiny?SUN:IVORY,"%.20s",species_name(id));editionTag(127,20,id);}
 keysBar("Replay",a<LAB_READY_AT?"Skip":hatchNaming?"Name":"Home");
}
static void labDraw(void){
 int t=tr.tick;
 if(tr.stage==LAB_REVEAL||tr.stage==LAB_EXTERNAL){labReveal();return;}
 if(tr.stage==LAB_BOOST){
  header("EGG INCUBATOR");labNest(t,book.egg,true,false);
  pr(20,TEAL,"%d USES LEFT",eggStore.uses);
  pr(82,SUN,"%dX HEAT + WALK",incubatorRate());
  pr(99,IVORY,"USE ONE CHARGE?");
  keysBar("Cancel","Equip");return;
 }
 bool picker=tr.stage==LAB_PICK;
 int i=picker?tr.sel:eggStore.active;
 header(picker?"HATCH LAB":"ACTIVE EGG");
 if(i==8){
  pr(29,TEAL,"%d / 8 EGGS",labCount());pr(47,SUN,"%d BOOST USES",eggStore.uses);
  pr(67,IVORY,"PLAY FOR SUPPLIES");pr(93,SUN,"RETURN TO CAMP");keysBar("Next","Camp");return;
 }
 int heat=labHeat(i),goal=labNeed(labEgg(i)->species);
 bool ready=heat>=goal,boost=eggStore.boost[i]==1,away=wlAway(&colony.egg);
 if(picker){
  for(int k=0;k<8;k++){
   int x=9+k*14;Individual *e=labEgg(k);
   if(k==i)rect(x-2,19,13,11,SUN);
   if(e->serial)eggIcon(x,20);else rect(x,21,9,7,DIM);
   if(e->serial&&labHeat(k)>=labNeed(e->species))twinkle(x+8,21,2,TEAL);
   if(k==eggStore.active)rect(x,31,9,1,TEAL);
  }
 }else pr(21,TEAL,"%d USES / %d FRUIT",eggStore.uses,book.berry);
 labNest(t,labShell(i),boost,ready);
 if(picker){
  int rate=boost?incubatorRate():1,mins=(goal-heat+rate-1)/rate;
  gauge(10,81,108,heat,goal,ready?SUN:TEAL);
  if(away)pr(97,SUN,"%s",i==eggStore.active?"ON A WALK":"RETURN WALK FIRST");
  else if(ready)pr(97,SUN,"%s",colony.used+unclaimedGuests()>=MAX_PARTNERS?"ROOM RESERVED":"READY TO HATCH");
  else pr(97,IVORY,"%s / %dH %02dM",boost?(incubatorRate()==4?"4X":"3X"):i==eggStore.active?"ACTIVE":"EGG",mins/60,mins%60);
  keysBar("Next",away?i==eggStore.active?"Sync":"Locked":ready?"Hatch":"Choose");
 }else{
  const char *action=tr.cursor==2?"EGG TRAY":away?"RETURN WALK":ready?"HATCH NOW":tr.cursor==1?"FEED / 1 FRUIT":eggCanWalk()?"WALK SYNC":eggStore.uses?"EQUIP INCUBATOR":"NO USES / NEXT";
  gauge(10,81,108,heat,goal,TEAL);pr(97,SUN,"%s",action);
  keysBar("Next","Select");
 }
}

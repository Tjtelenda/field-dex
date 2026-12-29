#pragma once
static int homeSlot(void){
 int slot=colony.selected;
 bool away=wlTraining(),egg=away&&wlAway(&colony.egg);
 if(away&&!egg){
  for(slot=colony.used;slot>0&&!wlAway(&colony.member[slot]);slot--);
 }else if(egg||(colony.egg.serial&&book.heat>=eggNeed())||!partnerSpecies())slot=0;
 return slot?slot:colony.egg.serial?0:-1;
}
static void showCompanion(int t){
 int slot=homeSlot();
 bool away=wlTraining();
 if(slot<0){
  char s[32];
  raisedStar(17,30);text(47,20,"TEAM RECORD",1,TEAL);
  snprintf(s,sizeof s,"%d RAISED",raisedCount());text(47,31,s,1,IVORY);
  snprintf(s,sizeof s,"RANK %d",rankNo());text(47,42,s,1,SUN);
  return;
 }
 const Individual *p=slot?&colony.member[slot]:&colony.egg;
 char label[28];
 rect(4,19,38,37,0x1149);
 if(slot){
  int id=p->species;
  if(id&&id<=1025&&frame_start[id]){
   const uint8_t *base=frames_data+frame_start[id]-1;
   int phase=(t/3)&1;const uint8_t *a=base+38+word(base+30+phase*2);
   if(a[0]<=36&&a[1]<=34)residentTint(id,23,51,phase,(a[0]<=17&&a[1]<=16)?2:1,p->flags&1);
   else miniature(id,7,21);
  }
 }else{eggSprite(23,52,2,t*2);if(book.heat>=eggNeed())twinkle(36,25,2,SUN);}
 if(slot){
  snprintf(label,sizeof label,"%s L%d",away?"WATCH":"PARTNER",lifeLevel(p));
  text(47,20,label,1,TEAL);
  snprintf(label,sizeof label,"%.13s",memberName(slot));text(47,31,label,1,IVORY);
  if(raised(p))raisedStar(5,20);
  if(away&&lifeNext(p)){
   unsigned cap=(fullyEvolved(p)?RAISE_LEVEL-1:99)*lifeUnit(p);
   unsigned amount=p->xp<cap?cap-p->xp:0;
   if(amount>tripXP())amount=tripXP();
   snprintf(label,sizeof label,"+%u TRIP XP",amount);
  }
  else if(raised(p)||!lifeNext(p))snprintf(label,sizeof label,"%s",raised(p)?"RAISED":"MAX LEVEL");
  else snprintf(label,sizeof label,"%d XP TO NEXT",lifeNext(p));
  text(47,41,label,1,SUN);
  int w=73*lifeProgress(p)/lifeUnit(p);
  rect(47,50,75,6,DIM);rect(48,51,73,4,0x1107);
  rect(48,51,w,4,0x2cff);rect(48,51,w,1,0x9f1f);
  for(int i=1;i<8;i++)rect(48+i*73/8,51,1,4,DIM);
 }else{
  text(47,20,away?"ON WATCH":"HATCH LAB",1,TEAL);
  int val=capi(book.heat*100/eggNeed(),0,100);
  text(47,31,val==100?(away?"SYNC TO HATCH":"HATCH READY"):away?"TRAVEL HEAT":eggBoosted()?"INCUBATING":"WARMING EGG",1,IVORY);
  if(val==100)snprintf(label,sizeof label,"%s",away?"RETURN EGG":"OPEN LAB");
  else snprintf(label,sizeof label,"HATCH %d/100",val);
  text(47,42,label,1,SUN);
  rect(47,52,75,3,DIM);rect(47,52,75*val/100,3,TEAL);
 }
}

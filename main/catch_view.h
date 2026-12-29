#pragma once
static void catchMeasure(int y,const char *label,uint32_t value,bool mass,int color){
 char buf[24];
 text(6,y,label,1,TEAL);
 snprintf(buf,sizeof buf,"%u.%03u %s",(unsigned)(value/1000),(unsigned)(value%1000),mass?"KG":"M");
 text(122-(int)strlen(buf)*6,y,buf,1,color);
}
static void specimen(int species){
 rect(4,19,120,52,0x098e);
 for(int i=0;i<24;i++){
  int h=i%5==0?5:2;
  rect(5+i*5,70-h,1,h,TEAL);
 }
 if(frame_start[species]&&runner_start[species]){
  const uint8_t *pal=frames_data+frame_start[species]-1;
  const uint8_t *p=runner_pixels+runner_start[species]-1;
  const uint8_t *a=p+8+word(p+2*((tr.tick/7)&3));
  int w=a[0],h=a[1],scale=800;
  for(int f=0;f<4;f++){
   const uint8_t *b=p+8+word(p+2*f);
   scale=capi(scale,1,4400/b[1]);scale=capi(scale,1,11200/b[0]);
  }
  int width=w*scale/100,height=h*scale/100;
  for(int j=0;j<height;j++)for(int k=0;k<width;k++){
   int i=((2*j+1)*h/(2*height))*w+(2*k+1)*w/(2*width);
   int pair=a[2+i/2],ix=i&1?pair&15:pair>>4;
   if(ix)rect(64-width/2+k,43-height/2+j,1,1,word(pal+2*ix-2));
  }
 }else encounter(species,64,64,tr.tick,2);
}
static void catchReport(void){
 int id=shoalDex[tr.catchId];
 if(!tr.sel){
  header(tr.catchId>=FISH_REGULAR?"RARE CATCH":tr.newFind?"FIRST CATCH":"LANDED");
  pierLanding();rect(0,92,128,23,BG);pr(94,SUN,"%.18s",species_name(id));
  if(tr.prize||tr.stamp||tr.contract)pr(105,TEAL,"%s",tr.prize?"TOUR COMPLETE":tr.stamp?"LEG COMPLETE":"CONTRACT CLEAR");
  else pr(105,IVORY,"SCORE %d%s",tr.score,tr.newFind?" / +1 FRUIT":"");
  keysBar("Camp","Details");return;
 }
 header(species_name(id));specimen(id);
 catchMeasure(75,"SIZE",fishMM,false,recordLength?SUN:IVORY);
 catchMeasure(87,"MASS",fishGrams,true,recordMass?SUN:IVORY);
 pr(102,SUN,"%s",lakeLength&&lakeMass?"TWO OVERALL BESTS":lakeLength?"LONGEST OVERALL":lakeMass?"HEAVIEST OVERALL":recordMass||recordLength?"NEW SPECIES BEST":"LOGGED / JOURNAL");
 keysBar("Camp","Results");
}
static void catchJournal(int i){
 if(!i){
  header("TIDE RECORDS");
  CatchRecord a=catchLongest(),b=catchHeaviest();
  if(a.species){
   pr(22,SUN,"%.17s",species_name(a.species));catchMeasure(35,"LONGEST",a.mm,false,IVORY);
   rect(6,50,116,1,DIM);pr(59,SUN,"%.17s",species_name(b.species));catchMeasure(72,"HEAVIEST",b.grams,true,IVORY);
   int total=0;for(int j=0;j<FISH_COUNT;j++)total+=catchBest(shoalDex[j]).mm!=0;
   pr(97,TEAL,"%d/%d MEASURED",total,FISH_COUNT);
  }else{pr(41,SUN,"NO MEASUREMENTS");pr(65,IVORY,"PLAY TIDE LINE");}
 }else{
  int slot=i-1,id=shoalDex[slot];
  CatchRecord r=catchBest(id);
  bool known=r.mm||(slot<FISH_REGULAR&&(book.net[slot/8]&(1u<<(slot%8))));
  header(known?species_name(id):slot>=FISH_REGULAR?"RARE SIGNAL":"UNSEEN");
  if(known)specimen(id);
  else{pr(34,SUN,"? ? ?");pr(56,TEAL,"%s",zone[slot<FISH_REGULAR?slot/6:slot-FISH_REGULAR]);}
  if(r.mm){catchMeasure(75,"LONGEST",r.mm,false,SUN);catchMeasure(87,"HEAVIEST",r.grams,true,SUN);}
  else pr(79,IVORY,"%s",known?"CATCH TO MEASURE":"NOT CAUGHT");
  pr(102,TEAL,"TIDE LOG %d/%d",i,FISH_COUNT);
 }
 keysBar("Next","Page");
}

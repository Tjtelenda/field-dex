static void watchInk(void *ctx,int x,int y,int w,int h,int c){static_cast<Surface*>(ctx)->rect(x,y,w,h,c);}
static void partnerArt(Surface& s,const WlEntry& it,int foot,int tick,int size){
 if(it.egg){
  auto p=eggFrames[(tick/6)%5];int w=*p++,h=*p++,scale=size/15;
  static const int ink[]={0,0,5,13,4,3,11,10,4,12};
  for(int j=0;j<h;j++)for(int i=0;i<w;i++){
   auto c=*p++;if(c)s.rect(64+(i-w/2)*scale,foot+(j-h)*scale,scale,scale,ink[c]);
  }
 }else if(it.species){
  travelActor(s,it.species,64,foot,it.shiny,size);
  if(it.shiny){s.rect(88,foot-22,1,9,6);s.rect(84,foot-18,9,1,6);}
 }
}

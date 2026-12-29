#pragma once
// Two adjacent 128 px displays, watch on the left. One clock per acknowledged
// exchange. No animations on review, retry or local-only recall.
enum {FLY_OUT=1,FLY_IN=2,FLY_SWAP=3,FLY_MS=2440};
typedef void (*InkRect)(void*,int,int,int,int,int);
static inline unsigned flightLength(int flow){return flow==FLY_SWAP?2*FLY_MS:flow?FLY_MS:0;}
// 12 x 12 ball from the owner's FireRed/LeafGreen opening sheet (270,983).
static void capsule(void *s,InkRect box,int cx,int cy,int gap,int rotation){
 static const char *const tile[]={
 "    KKKK    ",
 "  KKRRRRKK  ",
 " KROHOORRDK ",
 " KOHWHOORRK ",
 "KROOHOOORRDK",
 "KOOOOKKRRRDK",
 "KKOOKWSKRDKK",
 "KWKKKSSKKKSK",
 " KWWWKKSSSK ",
 " KSWWWSSSSK ",
 "  KKSSSSKK  ",
 "    KKKK    "};
 for(int j=0;j<12;j++)for(int i=0;i<12;i++){
  char c=tile[j][i];if(c==' ')continue;
  int x=i,y=j;
  for(int n=0;n<rotation;n++){int a=x;x=11-y;y=a;}
  int color=c=='K'?0:c=='R'?7:c=='D'?8:c=='O'?7:c=='H'?6:c=='S'?4:13;
  int top=j<6||(j<8&&i>=5&&i<=6);
  box(s,cx+2*x-12,cy+2*y-12+(top?-gap:gap),2,2,color);
 }
}
typedef struct {bool returning,actor,sender;int foot,phase;} Flight;
static Flight flightFrame(void *s,InkRect box,bool watch,int flow,unsigned ms){
 bool back=flow==FLY_IN||(flow==FLY_SWAP&&ms<FLY_MS);
 bool sender=watch==back;
 int f=ms%FLY_MS/40;
 Flight out={back,false,sender,80,f};
 for(int j=0;j<18;j++){
  int x=(j*57+(back?128-f*2:f*2))%128;
  box(s,x,35+(j*37)%51,1+(j%4),1,j%3?2:3);
 }
 for(int i=0;i<4;i++)box(s,37+i*3,80+i,54-i*6,1,i==0?10:2);
 if(f<10&&sender){out.actor=true;out.foot=79-f/4;}
 if(f>=10&&f<16&&sender) capsule(s,box,64,63,2*(15-f),0);
 if(f>=16&&f<=36){
  int k=f-16,x=64+128*k/20,y=64-k*(20-k)/4;
  if(!back)x=256-x;
  x-=watch?0:128;
  for(int i=1;i<=4;i++)box(s,x+(back?-1:1)*(12+5*i),y+i,4,2,i<3?6:10);
  capsule(s,box,x,y,0,(back?k/2:12-k/2)%4);
 }
 if(!sender&&f>36&&f<=43) capsule(s,box,64,64,(f-36)*2,0);
 if((sender&&f>=7&&f<=12)||(!sender&&f>=39&&f<=52)){
  int n=sender?12-f:f-39;
  int v=n<5?n*3:0;
  if(v){box(s,64-v,64-v,2*v,2*v,13);box(s,42,63,44,2,13);}
  for(int i=0;i<8;i++){
   static const int dx[]={0,2,3,2,0,-2,-3,-2},dy[]={-3,-2,0,2,3,2,0,-2};
   int x=64+dx[i]*(n+2),y=62+dy[i]*(n+2)/2;
   box(s,x-2,y,5,1,6);box(s,x,y-2,1,5,13);
  }
 }
 if(!sender&&f>=44){out.actor=true;out.foot=80-(f<54?(f-44)*(54-f)/3:0);}
 return out;
}

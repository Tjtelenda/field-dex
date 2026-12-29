#pragma once
// A continuous opaque core crosses the join. Drifting rounded lobes on
// three depth planes extend into both views. All slopes use integer pixels.
static void puff(int cx,int cy,int rx,int ry,int strength,int layer){
 const int palette[][4]={{0x6519,0x861c,0xb6ff,0xdfff},{0x74f9,0x9e5c,0xcf5e,0xefff},{0x965b,0xb6fe,0xe79f,0xfffe}};
 int half=0;
 for(int y=ry;y>=0;y--){
  while(half<rx&&(half+1)*(half+1)*ry*ry<=rx*rx*(ry*ry-y*y))half++;
  for(int side=-1;side<=1;side+=2){
   int row=cy+y*side;if(row<0||row>127)continue;
   uint16_t *line=fb+row*128;
   for(int ix=-half;ix<=half;ix++){
    int x=cx+ix;if(x<0||x>127)continue;
    int a=ix<0?-ix:ix;
    int band=(side*y*10/ry+ix*3/rx);
    int col=palette[layer][band<-5?3:band<5?2:band<9?1:0];
    if(a==half&&band>0)col=palette[layer][0];
    int opacity=a+2>half?strength*2/3:strength;
    line[x]=__builtin_bswap16(opacity==32?col:blend565(__builtin_bswap16(line[x]),col,opacity));
   }
  }
 }
}
static void cloudPass(int split,int t,int z){
 if(split<=0||split>=128)return;
 int edge=split<64?split:128-split;
 int span=edge<36?edge:36;
 for(int y=0;y<128;y++){
  int w=2+span/4;
  rect(split-w,y,w*2,1,0xb6fe);
 }
 for(int layer=0;layer<3;layer++){
  int phase=t/(layer==0?5:3)+z*19;
  for(int k=6;k>=-1;k--){
   unsigned seed=(k+4)*37u+z*31u+layer*71u;
   int arc=waveTri(phase+k*4,11)-5+(k-3)*8;
   int y=k*25+waveTri(phase+k*3,6)-3;
   if(layer==0){
    puff(split+arc*span/36,y,(46+seed%18)*span/36+2,27,13,0);
   }else if(layer==1){
    puff(split+arc*span/36,y,4+(35+seed%10)*span/36,22+seed%8,32,1);
   }else{
    int x=split+(arc+(k%2?19:-19))*span/36;
    puff(x,y+7,3+(15+seed%7)*span/36,14+seed%9,30,2);
    puff(x+span/3,y+16,2+span/3,11,27,2);
   }
  }
 }
}

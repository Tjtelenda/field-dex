#pragma once
// Set by cartridge metadata, independent of the offline guide selection.
static int installedEdition;
static bool linkOnly(int id){
 static const uint8_t red[]={27,28,37,38,52,53,69,70,71,126,127};
 static const uint8_t blue[]={23,24,43,44,45,56,57,58,59,123,125};
 static const uint8_t yellow[]={13,14,15,23,24,26,52,53,109,110,124,125,126};
 if(!installedEdition||id<1||id>151)return false;
 if(id==65||id==68||id==76||id==94)return true;
 if(installedEdition==3)return memchr(yellow,id,sizeof yellow)!=NULL;
 return installedEdition==1?memchr(red,id,sizeof red)!=NULL:memchr(blue,id,sizeof blue)!=NULL;
}
static const char* gameAvailability(int id){
 if(!installedEdition||id<1||id>151)return NULL;
 return id==151?"EVENT":linkOnly(id)?"LINK":"IN GAME";
}
static void editionTag(int right,int y,int id){
 const char*s=gameAvailability(id);if(!s)return;
 int width=6*(int)strlen(s)+5,x=right-width;
 rect(x,y,width,11,linkOnly(id)?0x228f:id==151?0x7192:0x2429);
 rect(x,y,2,11,linkOnly(id)?SUN:TEAL);text(x+3,y+2,s,1,IVORY);
}

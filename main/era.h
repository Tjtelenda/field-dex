#pragma once
#include <stdbool.h>
#include <stdint.h>
// Base forms, standard type effectiveness. Data: PokeAPI versions, version_groups,
// pokemon_types_past, type_efficacy_past. No roster, ability or move-specific rules.
static inline int eraGeneration(int gameId){
 static const uint8_t gen[]={9,1,1,1,2,2,2,3,3,3,3,3,4,4,4,4,4,5,5,3,3,5,5,6,6,6,6,
  7,7,7,7,7,7,8,8,8,8,8,8,8,9,9,9,9,1,1,1,9,9,9,8,8,9,9};
 return (unsigned)gameId<sizeof(gen)?gen[gameId]:0;
}
static inline bool eraType(int gameId,int t){
 int g=eraGeneration(gameId);
 return g && (unsigned)t<(g==1?15u:g<6?17u:18u);
}
static inline bool eraSpecies(int gameId,int id,int *a,int *b){
 *a=*b=255;
 if(id<1||id>1025)return false;
 int g=eraGeneration(gameId);
 *a=record(id)[3];*b=record(id)[4];
 if(!g||chart(id)[18]>g)return false;
 if(g==1&&(id==81||id==82))*b=255;
 if(g<6){
  if(*a==17)*a=0;
  if(*b==17)*b=255;
 }
 return true;
}
// Use existing ROM's pure-type modern charts as reference even for early games.
static inline int eraSingle(int g,int atk,int def){
 static const uint16_t pure[]={19,4,7,25,114,361,56,23,27,641,63,10,185,200,147,197,379,35};
 if(g==1){
  if((atk==7&&def==11)||(atk==11&&def==7))return 4;
  if(atk==13&&def==10)return 0;
  if(atk==5&&def==1)return 3;
 }
 if(g<6&&def==16&&(atk==13||atk==15))return 2;
 return chart(pure[def])[atk];
}
// Codes 0 immune, 1 double resist, 2 resist, 3 neutral, 4 weak, 5 double weak.
// 255 marks an unavailable type. Only index out[0..17].
static inline bool eraMatch(int gameId,int a,int b,uint8_t *out){
 if(b==255)b=a;
 int g=eraGeneration(gameId);
 bool ok=eraType(gameId,a)&&eraType(gameId,b);
 for(int i=0;i<18;i++){
  if(!ok||!eraType(gameId,i)){out[i]=255;continue;}
  int x=eraSingle(g,i,a),y=a==b?3:eraSingle(g,i,b);
  out[i]=x&&y?x+y-3:0;
 }
 return ok;
}
static inline bool eraChart(int gameId,int id,uint8_t *out){
 int a,b;
 if(!eraSpecies(gameId,id,&a,&b))a=255;
 return eraMatch(gameId,a,b,out);
}
static inline const char *eraWeakLabel(int gameId,int v){
 return v==5?(gameId==39?"2.5X":"4X"):v==4?"2X":"";
}

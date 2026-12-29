#pragma once
enum {DEX_MATCH=30};
static int foundId,foundCount,foundPos;
static bool prefixOf(int id){
 const unsigned char *s=(const unsigned char*)species_name(id);
 for(const char *p=draft;*p;p++){
  if(*p==' '||*p=='-')continue;
  while(*s&&!isalpha(*s))s++;
  if(!*s||toupper(*s++)!=*p)return false;
 }
 return true;
}
static void finishSearch(const char *s){
 if(!s){page=7;return;}
 foundCount=foundPos=foundId=0;
 if(strspn(s," -")!=strlen(s))for(int i=1;i<=1025;i++)if(prefixOf(i)){
  if(!foundCount)foundId=i;
  foundCount++;
 }
 if(foundCount)page=DEX_MATCH;
 else rowKey=4;
}
static void drawMatches(void){
 char line[24];header("DEX SEARCH");
 snprintf(line,sizeof line,"%d / %d",foundPos+1,foundCount);text(-1,21,line,1,TEAL);
 miniature(foundId,48,34);
 snprintf(line,sizeof line,"#%04d",foundId);text(-1,72,line,1,SUN);
 text(-1,84,species_name(foundId),1,IVORY);
 text(-1,101,"2R EDIT",1,TEAL);
 keysBar(foundCount>1?"Next":"Edit","Open");
}

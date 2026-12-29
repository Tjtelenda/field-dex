#pragma once
enum {NAME_ENTRY=20,NAME_SIZE=10};
static char trainerName[NAME_SIZE+1]="AVERY",draft[19];
static int rowKey,letterKey;
static const char *const keyRows[]={"ABCDEFG","HIJKLMN","OPQRSTU","VWXYZ- "};
static bool validName(const char *s){
 int n=0;while(n<=NAME_SIZE&&s[n]){
  if(!strchr("ABCDEFGHIJKLMNOPQRSTUVWXYZ- ",s[n]))return false;
  n++;
 }
 return n>0&&n<=NAME_SIZE&&s[0]!=' '&&s[n-1]!=' ';
}
static bool nameForPartner;
static void (*finishName)(const char *);
static void editName(bool fresh){
 nameForPartner=false;finishName=NULL;
 snprintf(draft,sizeof draft,"%s",fresh?"":trainerName);
 rowKey=0;letterKey=-1;page=NAME_ENTRY;
}
static void leaveName(void){if(finishName)finishName(NULL);else openIndex();}
#include "dex_find.h"
static void typeName(int count){
 int n=strlen(draft);bool find=finishName==finishSearch;int limit=find?18:NAME_SIZE;
 if(count>=3){if(letterKey>=0)letterKey=-1;else leaveName();return;}
 if(count==1){if(letterKey<0)rowKey=(rowKey+1)%7;else letterKey=(letterKey+1)%7;return;}
 if(letterKey>=0){
  char c=keyRows[rowKey][letterKey];
  if(n<limit&&(c!=' '||(n&&draft[n-1]!=' '))){if(find)foundCount=-1;draft[n]=c;draft[n+1]=0;}
  letterKey=-1;rowKey=strlen(draft)==limit?5:0;
 }else if(rowKey<4){if(n<limit)letterKey=0;else rowKey=4;}
 else if(rowKey==4){if(n)draft[n-1]=0;if(find)foundCount=-1;}
 else if(rowKey==5){
  if(n&&draft[n-1]==' ')draft[n-1]=0;
  if((find&&*draft)||validName(draft)){if(finishName){finishName(draft);return;}strcpy(trainerName,draft);prefDirty=true;page=CARD;cardPage=0;}
  else rowKey=0;
 }else leaveName();
}
static void drawName(void){
 bool find=finishName==finishSearch;
 header(find?"DEX SEARCH":nameForPartner?"NICKNAME":"TRAINER NAME");
 text(-1,22,*draft?draft:find?"TYPE FIRST LETTERS":"CHOOSE A NAME",1,SUN);
 for(int i=0;i<4;i++){
  int y=37+13*i;
  if(i==rowKey&&letterKey<0)rect(6,y-2,116,11,TEAL);
  for(int k=0;k<7;k++){
   int x=13+16*k;char c[2]={keyRows[i][k],0};
   if(i==rowKey&&letterKey==k)rect(x-4,y-2,13,11,SUN);
   if(*c==' ')rect(x,y+6,5,1,i==rowKey&&(letterKey<0||letterKey==k)?BG:IVORY);
   else text(x,y,c,1,i==rowKey&&(letterKey<0||letterKey==k)?BG:IVORY);
  }
 }
 const char *actions[]={"DEL",find?"FIND":"DONE","EXIT"};
 for(int j=0;j<3;j++){bool on=rowKey==4+j;if(on)rect(4+j*41,90,37,12,SUN);text(11+j*41,93,actions[j],1,on?BG:IVORY);}
 text(-1,105,letterKey>=0?"3X R BACK TO ROWS":find?(*draft&&!foundCount?"NO MATCH - EDIT":"FIRST LETTERS OK"):"LAST KEY IS SPACE",1,TEAL);
 keysBar(letterKey<0?"Next":"Letter",letterKey<0&&rowKey<4?"Row":"Select");
}

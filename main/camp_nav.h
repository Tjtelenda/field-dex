#pragma once
// Keep persisted activity IDs stable. Only presentation order changes.
static const uint8_t parkOrder[]={GARDEN,EGG,WALK, RUN,FISH,SAFARI, DETECT,BLITZ,PROF, TOUR,QUEST,TOOLS,ATLAS,LEGENDS, RETURN};
static const uint8_t groupFirst[]={0,3,6,9,14,15};
static const char *const groupName[]={"CARE","OUTDOORS","QUIZZES","PROGRESS","HOME"};
_Static_assert(sizeof parkOrder==STATIONS,"one row per activity");
static int campIndex(int mode){
 for(int i=0;i<STATIONS;i++)if(parkOrder[i]==mode)return i;
 return 0;
}
static int campGroup(int pos){
 for(int i=0;i<5;i++)if(pos<groupFirst[i+1])return i;
 return 0;
}
static int campNext(int mode,bool jump){
 int pos=campIndex(mode);
 return parkOrder[(jump?groupFirst[campGroup(pos)+1]:pos+1)%STATIONS];
}

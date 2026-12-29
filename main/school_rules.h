#pragma once
// Mixed keeps the same pass mark when its question source changes.
static int passScore(int tier){
 static const uint8_t need[]={11,19,32,54,85};
 return (unsigned)tier<sizeof need?need[tier]:need[0];
}
static int schoolSize(int tier){
 static const uint8_t sizes[]={15,25,40,60,100};
 return (unsigned)tier<sizeof sizes?sizes[tier]:sizes[0];
}
static int examLength(void){return tr.practice?10:schoolSize(progress.tier[tr.mode]);}
static int examTarget(void){return tr.practice?7:passScore(progress.tier[tr.mode]);}

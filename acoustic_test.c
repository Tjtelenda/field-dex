#include <stdio.h>
#include <assert.h>
#define REPORT
#include "main/match.h"
int main(){
 { 
 #include "main/probe.inc"
 assert(nearest(example,sizeof example/2,1)==25);
 }
 {
 #include "main/question.inc"
 assert(nearest(example,sizeof example/2,1)==2025);
 }
 int16_t zeros[12000]={0};assert(!nearest(zeros,12000,1));
 return 0;
}

#pragma once
static int prominentArea(uint32_t elapsed){
 return ((elapsed/10000)+((panoramaTile&&panoramaOffset(elapsed)>=64)?1:0))%8;
}
// A wake shortcut must not abandon a paused run or a long exam.
static bool idleResumeGame(void){
 return page==15&&runningGame&&tr.mode<6&&(tr.scene==PAUSE||tr.scene==LIVE||
        (tr.scene==REPORT&&schoolGame(tr.mode)&&!tr.endPage));
}
static bool enterIdleArea(bool left,bool right,int area){
 if(idleResumeGame()||left||!right||area<0||area>=8||!onboardingDone)return false;
 fromLegend=false;if(dropTakes)dropTakes();
 if(storyHome)storyHome();
 runningGame=true;campAt(GARDEN);goBrief();garden.z=area;garden.tour=false;garden.depth=VISIT;garden.focus=0;page=15;
 if(habitatEvent(area))exploreSign();
 return true;
}

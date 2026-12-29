#define main oldMain
#include "research_test.c"
#undef main
int main(void){
 fb=display;rom=data;initTest();
 act(8010);assert(lastGame==9&&lastStep==3&&playing==9);
 page=7;choice=13;clicks(2);assert(page==SETTINGS);clicks(2);assert(page==13);clicks(1);clicks(2);assert(playing==10&&page==SETTINGS&&prefDirty);
 assert(journalAppend());playing=game=lastGame=lastStep=0;assert(journalRead());
 assert(playing==10&&game==10&&lastGame==9&&lastStep==3);
 act(6001);assert(page==13&&gameCursor==10);clicks(2);assert(page==READER);
 clicks(1);clicks(2);assert(reader.mode==READ_PAGE&&!reader.full);clicks(2);
 int saved=bookmark(false);assert(saved&&journalAppend());
 memset(&readerMarks,0,sizeof readerMarks);assert(journalRead());act(6001);clicks(2);clicks(2);
 assert(reader.mode==READ_PAGE&&bookmark(false)==saved&&lastGame==9&&lastStep==3);
 puts("Settings, save and reload, resume and new inquiry OK");
}

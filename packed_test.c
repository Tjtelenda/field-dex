#define TEST_PACKED
#include <string.h>
#define main acousticMain
#include "acoustic_test.c"
#undef main
int main(void){
 static const VoicePattern source[]={
 #include "main/templates.inc"
 #include "main/voice_variants.inc"
 };
 int pos=0;
 for(int b=0;b<sizeof voiceIndex/sizeof *voiceIndex;b++){
  int n=unpackVoice(b);assert(n&&pos+n<=sizeof source/sizeof *source);
  assert(!memcmp(source+pos,voiceRows,n*sizeof *source));pos+=n;
 }
 assert(pos==2839);puts("2839 original voice patterns match");
 acousticMain();return 0;
}

#include <stdlib.h>
#include <assert.h>
#include "main/banks.h"
#include "main/screen.h"
#include "main/signature.h"
int main(){
 static uint16_t display[16384];fb=display;
 assert(audible(0,0)&&!audible(1,0)&&!audible(0,1));
 FILE *f=fopen("ident.raw","wb");assert(f);
 for(int off=0;off<2;off++){
  int peak=0;
  for(int i=0;i<framesFor(off);i++){
   int16_t a[FXS*2];signature(off,i);cue(off,i,a);
   for(int j=0;j<2*FXS;j+=2){
    assert(a[j]==a[j+1]);if(abs(a[j])>peak)peak=abs(a[j]);
    int n=i*FXS+j/2;
    if(off?((n>=360*16&&n<410*16)||n>=630*16):((n>=1600&&n<1840)||(n>=3440&&n<3680)||(n>=5280&&n<5520)||(n>=11920&&n<12400)||n>=1895*16))assert(!a[j]);
   }
   fwrite(display,1,sizeof display,f);fwrite(a,1,sizeof a,f);
  }
  assert(peak>1500&&peak<5200);
  if(off)for(int j=0;j<16384;j++)assert(!display[j]);
  printf("%d frames verified, peak %d\n",framesFor(off),peak);
 }
 fclose(f);
}

#pragma once
// Reset learned names as well as game data. Leave graphics and the app untouched.
_Static_assert(CBASE+COLONY_BLOCKS*CSTRIDE==JBASE&&JBASE+JLEN==0x400000,"save bounds");
static bool eraseProfile(void){
#ifdef ESP_PLATFORM
 if(!archivePart||archivePart->size!=JBASE+JLEN)return false;
 if(!vlClear())return false;
 if(esp_partition_erase_range(archivePart,JBASE,JLEN)!=ESP_OK||
    esp_partition_erase_range(archivePart,CBASE,JBASE-CBASE)!=ESP_OK)return false;
 uint8_t chunk[512];
 for(int pos=CBASE;pos<JBASE+JLEN;pos+=sizeof chunk){
  if(esp_partition_read(archivePart,pos,chunk,sizeof chunk)!=ESP_OK)return false;
  for(int j=0;j<sizeof chunk;j++)if(chunk[j]!=255)return false;
 }
#else
 memset(flashmem,255,sizeof flashmem);memset(lifeFlash,255,sizeof lifeFlash);
#endif
 return true;
}
static void resetDialog(void){
 if(extras.trade.visitors||extras.trade.visitorsY||extras.trade.visitorsR){header("RETURN VISITORS");text(-1,55,"PARTNER STATION FIRST",1,SUN);flush();WAIT(2000);return;}
 bool armed=false,confirmed=false,prev=false;
 uint32_t start=now(),press=start;
 while(now()-start<15000&&!left_key()){
  bool r=button();
  if(r&&!prev)press=now();
  if(!r&&prev){
   if(armed)break;
   if(now()-press>=30)armed=true;
  }
  int pct=armed&&r?(now()-press)/30:0;
  header("ERASE AND RESET");
  text(-1,30,"TRAINER + PARTNERS",1,IVORY);
  text(-1,45,"EGGS + VOICE LAB",1,IVORY);
  text(-1,60,"ALL SAVES LOST",1,SUN);
  text(-1,80,armed?"HOLD R 3 SECONDS":"CANNOT UNDO",1,TEAL);
  rect(4,97,pct>100?120:pct*120/100,4,SUN);
  keysBar("Cancel",armed?"Hold":"Next");flush();
  if(pct>=100){confirmed=true;break;}
  prev=r;WAIT(20);
 }
 while(left_key()||button()){if(left_key())confirmed=false;WAIT(10);}
 if(!confirmed)return;
 header("RESETTING");text(-1,58,"KEEP POWER ON",1,SUN);flush();
 bool ok=eraseProfile();
 if(!ok){header("ERASE FAILED");text(-1,58,"CHECK STORAGE",1,SUN);flush();WAIT(3000);}
#ifdef ESP_PLATFORM
 esp_restart();
#endif
}

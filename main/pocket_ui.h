#pragma once
#include "pocket.h"
static uint32_t cartCRC(uint32_t c,const void *p,int n){return esp_rom_crc32_le(c,p,n);}
static bool cartRead(uint32_t a,void*p,int n){return esp_flash_read(esp_flash_default_chip,p,a,n)==ESP_OK;}
#include "pocket_store_fwd.h"
static bool cartWrite(uint32_t a,const void*p,int n){
 if(a<0xcb0000||a+n>0xcf0000||a<RAM_BASE||a+n>RAM_BASE+0x20000)return false;
 return esp_flash_write(esp_flash_default_chip,p,a,n)==ESP_OK;
}
static bool cartErase(uint32_t a,int n){
 return (a==RAM_BASE||a==RAM_BASE+65536)&&n==65536&&esp_flash_erase_region(esp_flash_default_chip,a,n)==ESP_OK;
}

#include "pocket_store.h"
static int cartEdition(void){
 CartHeader h;
 if(!cartRead(CART_ADDR,&h,sizeof h)||h.tag!=CART_TAG||!h.len||h.len>0x80000-sizeof h)return 0;
 return h.hash==0x7d527d62?3:h.hash==0x9f7fdd53?1:h.hash==CART_CRC?2:0;
}
static bool pocketInflate(uint8_t *dst){
 CartHeader h;
 if(!cartRead(CART_ADDR,&h,sizeof h)||h.tag!=CART_TAG||(h.hash!=CART_CRC&&h.hash!=0x7d527d62&&h.hash!=0x9f7fdd53)||h.len>0x80000-sizeof h||!h.len)return false;
 isYellow=h.hash==0x7d527d62;isRed=h.hash==0x9f7fdd53;
 uint8_t *buf=(uint8_t*)voiceRows;
 tinfl_init(unpacker);
 size_t from=0,to=0;
 uint32_t crc=0;
 while(from<h.len){
  size_t n=h.len-from>4096?4096:h.len-from;
  if(!cartRead(CART_ADDR+sizeof h+from,buf,n))return false;
  crc=cartCRC(crc,buf,n);
  size_t in=n,out=CART_SIZE-to;
  tinfl_status st=tinfl_decompress(unpacker,buf,&in,dst,dst+to,&out,TINFL_FLAG_USING_NON_WRAPPING_OUTPUT_BUF|(from+n<h.len?TINFL_FLAG_HAS_MORE_INPUT:0));
  from+=in;to+=out;
  if(in!=n||st!=(from==h.len?TINFL_STATUS_DONE:TINFL_STATUS_NEEDS_MORE_INPUT))return false;
  if(!(from%32768))WAIT(1);
 }
 return crc==h.crc&&to==CART_SIZE&&cartCRC(0,dst,CART_SIZE)==ACTIVE_CRC;
}
#include "cart_sleep.h"
#include "cart_menu.h"
#include "trade_view.h"
static void pocketMenu(int choice){
 const char *item[]={"Resume","Start","Select","B / Back","A / Confirm","Tap Up","Tap Right","Tap Down","Tap Left"};
 header("GAME BOY");
 for(int i=0;i<5;i++){
  int p=(choice+7+i)%9,y=24+i*15;
  rect(4,y-3,120,14,i==2?SUN:DIM);
  text(10,y,item[p],1,i==2?BG:IVORY);
 }
 text(-1,102,"HOLD BOTH / DEX MENU",1,TEAL);keysBar("Next","Pick");flush();
}
// Submit only the pixel payload asynchronously. The following non-rendered
// frame can run while DMA reads fb. Always fence before any UI redraw.
static spi_transaction_t gamePixels;
static bool pixelsPending;
static void gameFence(void){
 if(!pixelsPending)return;
 spi_transaction_t *done=NULL;
 ESP_ERROR_CHECK(spi_device_get_trans_result(lcd,&done,portMAX_DELAY));
 pixelsPending=false;
}
static void gamePresent(void){
 uint8_t xy[]={0,0,0,127};
 cmd(0x2a);send_bytes(true,xy,4);cmd(0x2b);send_bytes(true,xy,4);cmd(0x2c);
 gpio_set_level(7,1);
 gamePixels=(spi_transaction_t){.length=32768*8,.tx_buffer=fb};
 pixelsPending=spi_device_queue_trans(lcd,&gamePixels,0)==ESP_OK;
 if(!pixelsPending)send_bytes(true,fb,32768);
}
static const char *playPocket(void){
 uint8_t *cart=heap_caps_malloc(CART_SIZE,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
 uint8_t *ram=heap_caps_malloc(CART_SAVE,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
 const char *msg="LOW MEMORY";
 quickPoint=heap_caps_malloc(SNAP_CAP,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
 if(!cart||!ram||!quickPoint)goto done;
 footer("LOADING CARTRIDGE");flush();
 if(!pocketInflate(cart)){msg="CHECK CARTRIDGE";goto done;}
 cartRelease();
picker:
 if(!pocketRestore(ram)){msg="CHECK GAME SAVE";goto done;}
 bool resume=pocketSlot>=0&&readPoint(RAM_BASE+65536*pocketSlot,pocketSeq);
 cartLevel=0; // Discard legacy resume volume. ROM audio is opt-in each launch.
 bool automatic=resume&&matchTicket(wakingGame,ACTIVE_CRC,pocketSeq);
 wakingGame=(SleepTicket){0};
 int selected=automatic?1:cartPicker(resume);
 if(selected==2){tradeView(cart,ram,resume);goto picker;}
 if(selected<0){msg=NULL;goto done;}
 if(!selected&&pocketSlot<0)pocketNewDefaults(cart,ram,isYellow);
 if(!pocketInit(cart,ram,fb)){msg="CORE ERROR";goto done;}
 if(selected&&!pocketThaw(quickPoint,quickSize)){msg="OLD RESUME / RESET";goto done;}
 bool amp=false,saved=false;
 msg=NULL;
 PocketKeys pad={0};CartType typ={0};
 const char *heading[]={"UP","RIGHT","DOWN","LEFT"};
 int64_t due=esp_timer_get_time();
 int lastDraw=-2;unsigned shown=0;
 int frames=0;uint32_t activity=now(),changed=0,gameHash=cartCRC(0,ram+8192,8192);
 while(!pad.quit){
  uint32_t ms=now();int keys=left_key()+button()*2;
  if(keys==3)gameFence();
  if(keys)activity=ms;
  bool usb=dockUpdate(ms,usb_serial_jtag_is_connected());
  if(ms-activity>=(usb?300000:idleLimit(false,batteryPercent()))){
   if(!cartFreeze(ram))msg="RESUME SAVE FAILED";
   break;
  }
  int wasMenu=pad.menu,prev=pad.choice;
  if(keys==3&&!saved){
   if(amp){gpio_set_level(9,0);amp=false;}
   uint32_t elapsed=cartHold();
   activity=now();due=esp_timer_get_time();
   pad.last=pad.pulse=0;pad.skip=false;
   if(elapsed>=850)pad.quit=true;
   else if(elapsed>=15){
    if(pad.menu)pad.menu=0;
    else if(typ.visible){typ.action=2;typ.taps=typ.row=typ.col=typ.prev=0;typ.letters=false;}
    else{pad.held=2;pad.pulse=5;}
   }
   wasMenu=1;prev=-1;keys=0;ms=activity;
  }
  int grid=pocketGrid();
  int mask=pad.quit?0:(grid>=0||typ.visible)?typePoll(&typ,&pad,keys,ms,grid):pocketPoll(&pad,keys,ms);
  if(pad.quit||saved){
   gameFence();
   gpio_set_level(9,0);amp=false;
   int dest=cartOverlay(ram,saved);saved=false;
   if(dest==1){pocketClose();goto picker;}
   if(dest==2)break;
   if(dest==3&&!suspendGame()){footer("SLEEP UNAVAILABLE");flush();WAIT(900);}
   pad=(PocketKeys){.dir=pad.dir};typ=(CartType){0};
   wasMenu=1;activity=now();due=esp_timer_get_time();
  }
  if(pad.menu){
   gameFence();
   if(amp){gpio_set_level(9,0);amp=false;}
   if(!wasMenu||prev!=pad.choice)pocketMenu(pad.choice);
   WAIT(12);due=esp_timer_get_time();continue;
  }
  bool draw=wasMenu||frames-lastDraw>=2;
  if(draw){gameFence();lastDraw=frames;shown++;}
  pocketAudio(codec&&cartLevel&&!quiet);
  if(!pocketFrame(mask,draw)){msg="GAME STOPPED";break;}
  if(codec&&cartLevel&&!quiet){
   if(!amp){esp_codec_dev_set_out_vol(codec,volume*cartLevel/5);gpio_set_level(9,1);amp=true;}
   if(esp_codec_dev_write(codec,(void*)pocketPCM(),pocketBytes())!=ESP_OK){gpio_set_level(9,0);amp=false;cartLevel=0;}
  }
  if(draw){
   if(typ.visible){
    const char *pick=typ.letters?"Type":typ.row<5?"Row":typ.row==5?"Delete":typ.row==6?"Done":"Case";
    keysBar(typ.letters?"Letter":"Next",pick);
   }else{
   rect(0,115,128,13,BG);text(3,118,"L",1,TEAL);text(15,118,heading[pad.dir],1,IVORY);
   text(53,118,"HOLD R GO",1,TEAL);text(111,118,"A",1,IVORY);text(120,118,"R",1,SUN);}
   gamePresent();
  }
  if(++frames%60==0){
   uint32_t c=cartCRC(0,ram+8192,8192);
   if(c!=gameHash){gameHash=c;changed=ms?ms:1;}
   else if(changed&&ms-changed>=2500){
    unsigned sum=0;for(int i=0x2598;i<=0x3523;i++)sum+=ram[i];
    if((sum&255)==255&&ram[0x2f2c]>=1&&ram[0x2f2c]<=6){
     if(!pocketCommit(ram)){msg="SAVE WRITE ERROR";break;}
     saved=true;
    }
    changed=0;
   }
   batteryPoll(ms);
  }
  // The blocking I2S writer is the audio clock. Avoid sleeping again.
  if(amp&&cartLevel&&!quiet){
   due=esp_timer_get_time();
   if(!(frames%8))WAIT(1);
   continue;
  }
  due+=16743;int64_t left=due-esp_timer_get_time();
  if(left>1000)WAIT((uint32_t)(left/1000));else{if(left<-50000)due=esp_timer_get_time();WAIT(1);}
 }
 printf("FIELD POCKET FRAMES %d SHOWN %u\n",frames,shown);
done:
 gameFence();
 gpio_set_level(9,0);
 if(codec)esp_codec_dev_set_out_vol(codec,volume);
 free(quickPoint);quickPoint=NULL;
 pocketClose();free(cart);free(ram);
 while(left_key()||button())WAIT(12);
 return msg;
}
static void refreshSavedGuide(void){
 lastJourney=(Journey){0};
 int ed=cartEdition();if(!ed)return;
 uint8_t*s=heap_caps_malloc(CART_SAVE,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
 if(!s)return;
 isYellow=ed==3;isRed=ed==1;
 if(pocketRestore(s)&&pocketSlot>=0)lastJourney=journeyRead(ed,s);
 free(s);
}
static bool importCart(void){
 uint8_t *cart=heap_caps_malloc(CART_SIZE,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
 uint8_t *ram=heap_caps_malloc(CART_SAVE,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
 bool ok=cart&&ram&&pocketInflate(cart)&&((playing==3)==isYellow)&&pocketRestore(ram)&&pocketSlot>=0&&partyParse(ram,cart+(isYellow?0x410b1:266276));
 free(ram);free(cart);return ok;
}
// USB self-test only. All emulated SRAM changes are discarded. Never read a player's save into the probe.
static void pocketCheck(void){
 uint8_t *cart=heap_caps_malloc(CART_SIZE,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
 uint8_t *ram=heap_caps_malloc(CART_SAVE,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
 int ok=cart&&ram&&pocketInflate(cart);
 if(ok){memset(ram,255,CART_SAVE);ok=pocketInit(cart,ram,fb);}
 uint32_t start=now();int n=0;
 if(ok)for(;n<32;n++){if(!pocketFrame(0,(n&1)==0))break;if(!(n%8))WAIT(1);}
 printf("FIELD EDITION %d VERIFIED %d\n",cartEdition(),ok);
 printf("FIELD CARTRIDGE %d FRAMES %d MS %u\n",ok,n,(unsigned)(now()-start));
 pocketClose();free(ram);free(cart);
}
#include "room.h"
static void playLesson(void){
 cartRelease();
 uint8_t*image=heap_caps_malloc(CART_SIZE,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
 uint8_t*scratch=heap_caps_malloc(CART_SAVE,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
 footer("PRACTICE / LOADING");flush();
 int outcome=image&&scratch&&pocketInflate(image)?roomPractice(image,scratch):TRY_MISS;
 pocketClose();free(scratch);free(image);cartRelease();
 if(outcome==TRY_NONE)trialFinish();else trial.state=outcome;
}

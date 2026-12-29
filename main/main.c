#include <stdlib.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/spi_master.h"
#include "driver/gpio.h"
#include "driver/usb_serial_jtag.h"
#include "dock.h"
#include "driver/rtc_io.h"
#include "driver/i2c.h"
#include "driver/i2s_std.h"
#include "esp_sleep.h"
#include "esp_system.h"
#include "esp_timer.h"
#include "esp_random.h"
#include "esp_flash.h"
#include "esp_partition.h"
#include "esp_rom_crc.h"
#include "esp_codec_dev.h"
#include "esp_codec_dev_defaults.h"
#include "esp_mn_models.h"
#include "esp_mn_speech_commands.h"
#include "model_path.h"
#include <string.h>
#include "kit_art.h"
#include "banks.h"
#include "screen.h"
#include "logic.h"
#include "signature.h"
#include "match.h"
#define WAIT(n) vTaskDelay(pdMS_TO_TICKS(n))
static uint32_t now(void){return esp_timer_get_time()/1000;}
static bool left_key(void){return gpio_get_level(1)==0;}
static bool button(void){return gpio_get_level(42)==0;}
static spi_device_handle_t lcd;
static void send_bytes(bool data,const void *p,int n){
 gpio_set_level(7,data);
 spi_transaction_t t={.length=n*8,.tx_buffer=p};
 ESP_ERROR_CHECK(spi_device_polling_transmit(lcd,&t));
}
static void cmd(uint8_t c){send_bytes(false,&c,1);}
static void reg(uint8_t c,uint8_t val){cmd(c);send_bytes(true,&val,1);}
static void flush(void){
 uint8_t xy[]={0,0,0,127};cmd(0x2a);send_bytes(true,xy,4);cmd(0x2b);send_bytes(true,xy,4);
 cmd(0x2c);send_bytes(true,fb,32768);
}
#include "research_port.h"
#include "walk_adapter.h"
#include "home_hold.h"
#include "trainer_card.h"
#include "home_partner.h"
#include "story.h"
#include "panorama.h"
#include "idle_visit.h"
static void panel(void){
 rtc_gpio_hold_dis(GPIO_NUM_10);rtc_gpio_deinit(1);
 rtc_gpio_init(10);rtc_gpio_set_direction(10,RTC_GPIO_MODE_OUTPUT_ONLY);rtc_gpio_set_level(10,1);
 gpio_config_t cfg={.pin_bit_mask=(1ULL<<42)|(1ULL<<1),.mode=GPIO_MODE_INPUT,.pull_up_en=1};
 ESP_ERROR_CHECK(gpio_config(&cfg));
 cfg=(gpio_config_t){.pin_bit_mask=(1ULL<<3)|(1ULL<<7)|(1ULL<<18)|(1ULL<<9),.mode=GPIO_MODE_OUTPUT};
 ESP_ERROR_CHECK(gpio_config(&cfg));gpio_set_level(9,0);gpio_set_level(3,0);
 fb=heap_caps_malloc(32768,MALLOC_CAP_DMA|MALLOC_CAP_INTERNAL);assert(fb);
 spi_bus_config_t bus={.mosi_io_num=17,.miso_io_num=-1,.sclk_io_num=16,.quadwp_io_num=-1,.quadhd_io_num=-1,.max_transfer_sz=32768};
 ESP_ERROR_CHECK(spi_bus_initialize(SPI2_HOST,&bus,SPI_DMA_CH_AUTO));
 spi_device_interface_config_t dev={.clock_speed_hz=20000000,.mode=0,.spics_io_num=15,.queue_size=1};
 ESP_ERROR_CHECK(spi_bus_add_device(SPI2_HOST,&dev,&lcd));
 gpio_set_level(18,0);WAIT(25);gpio_set_level(18,1);WAIT(125);
 cmd(1);WAIT(130);cmd(0x11);WAIT(130);reg(0x3a,5);reg(0x36,0x68);cmd(0x20);cmd(0x13);cmd(0x29);
 signature(false,0);flush();gpio_set_level(3,1);puts("FIELD PANEL OK");
}
static esp_codec_dev_handle_t codec;
static i2s_chan_handle_t tx,rx;
static bool init_audio(void){
 i2c_config_t b={.mode=I2C_MODE_MASTER,.sda_io_num=5,.scl_io_num=4,.sda_pullup_en=GPIO_PULLUP_ENABLE,.scl_pullup_en=GPIO_PULLUP_ENABLE,.master.clk_speed=100000};
 if(i2c_param_config(I2C_NUM_0,&b)!=ESP_OK||i2c_driver_install(I2C_NUM_0,I2C_MODE_MASTER,0,0,0)!=ESP_OK)return false;
 i2s_chan_config_t ch=I2S_CHANNEL_DEFAULT_CONFIG(I2S_NUM_0,I2S_ROLE_MASTER);
 ch.auto_clear=true;
 if(i2s_new_channel(&ch,&tx,&rx)!=ESP_OK)return false;
 i2s_std_config_t config={.clk_cfg=I2S_STD_CLK_DEFAULT_CONFIG(16000),
 .slot_cfg=I2S_STD_PHILIPS_SLOT_DEFAULT_CONFIG(I2S_DATA_BIT_WIDTH_16BIT,I2S_SLOT_MODE_STEREO),
 .gpio_cfg={.mclk=6,.bclk=14,.ws=12,.dout=11,.din=13}};
 if(i2s_channel_init_std_mode(tx,&config)||i2s_channel_init_std_mode(rx,&config))return false;
 i2s_channel_enable(tx);i2s_channel_enable(rx);
 audio_codec_i2s_cfg_t i2s={.rx_handle=rx,.tx_handle=tx};
 audio_codec_i2c_cfg_t i2c={.addr=ES8311_CODEC_DEFAULT_ADDR,.port=0};
 es8311_codec_cfg_t es={.codec_mode=ESP_CODEC_DEV_WORK_MODE_BOTH,.ctrl_if=audio_codec_new_i2c_ctrl(&i2c),
 .gpio_if=audio_codec_new_gpio(),.pa_pin=-1,.use_mclk=true,.no_dac_ref=true};
 if(!es.ctrl_if||!es.gpio_if)return false;
 esp_codec_dev_cfg_t conf={.dev_type=ESP_CODEC_DEV_TYPE_IN_OUT,.codec_if=es8311_codec_new(&es),.data_if=audio_codec_new_i2s_data(&i2s)};
 if(!conf.codec_if||!conf.data_if)return false;
 codec=esp_codec_dev_new(&conf);
 if(!codec)return false;
 esp_codec_dev_sample_info_t fs={.sample_rate=16000,.channel=2,.bits_per_sample=16};
 if(esp_codec_dev_open(codec,&fs)!=0){codec=NULL;return false;}
 esp_codec_dev_set_in_gain(codec,30);
 esp_codec_dev_set_out_vol(codec,volume);
 return i2s_channel_disable(rx)==ESP_OK;
}
static void ident(bool off,bool sound){
 int16_t pcm[2*FXS];
 bool enabled=sound&&codec&&audible(soundMode()!=0,!off&&button());
 if(enabled){
  esp_codec_dev_set_out_vol(codec,volume>32?32:volume);
  gpio_set_level(9,1);WAIT(15);
 }
 uint32_t start=now();
 for(int i=0;i<framesFor(off);i++){
  signature(off,i);flush();
  if(enabled){
   cue(off,i,pcm);
   if(esp_codec_dev_write(codec,pcm,sizeof pcm)!=ESP_OK){
    gpio_set_level(9,0);enabled=false;
   }
  }
  int remain=(i+1)*40-(int)(now()-start);
  if(remain>0)WAIT(remain);
 }
 if(enabled)WAIT(40);
 gpio_set_level(9,0);
 if(!off)WAIT(850);
 printf("FIELD IDENT %s AUDIO %d\n",off?"OFF":"ON",enabled);
}
#include "garden_audio.h"
static void play(void){
 if(!codec||quiet){notify=quiet?"SOUND OFF":"AUDIO UNAVAILABLE";return;}
 int16_t *clip=heap_caps_malloc(17920,MALLOC_CAP_SPIRAM);
 if(!clip){notify="AUDIO MEMORY";return;}
 decode(number,clip);render(0,"PLAYING CRY");flush();
 esp_codec_dev_set_out_vol(codec,volume);
 int16_t buf[512];gpio_set_level(9,1);WAIT(15);
 for(int i=0;i<8960;i+=256){
  for(int j=0;j<256;j++)buf[2*j]=buf[2*j+1]=clip[i+j];
  if(esp_codec_dev_write(codec,buf,sizeof buf)){notify="OUTPUT ERROR";break;}
 }
 WAIT(130);gpio_set_level(9,0);free(clip);
}
static const esp_mn_iface_t *mn;
static model_iface_data_t *model;
static int ids[401],installed,loaded;
static uint32_t animAt;
static void animate(void){
 uint32_t t=now();if(t-animAt>=60){animAt=t;stripe(2+t/60);flush();}
}
static bool load_bank(void){
 if(!model)return false;
 if(bank()==loaded)return true;
 stripe(1);flush();loaded=installed=0;mn->clean(model);esp_mn_commands_clear();
 int bad=0;
 for(int i=0;i<sizeof(vocabulary)/sizeof(*vocabulary);i++){
  if(vocabulary[i].bank!=bank())continue;
  if(installed>=399)return false;
  char phrase[64];snprintf(phrase,sizeof phrase,"%s",vocabulary[i].text);
  if(esp_mn_commands_add(installed+1,phrase)!=ESP_OK){bad++;continue;}
  ids[++installed]=vocabulary[i].id;
  if((installed%4)==0){animate();WAIT(1);}
 }
 esp_mn_error_t *e=esp_mn_commands_update();
 printf("FIELD BANK %d WORDS %d ERRORS %d\n",bank(),installed,bad+(e?e->num:0));
 if(!installed||e)return false;
 loaded=bank();mn->clean(model);return true;
}
static bool init_model(void){
 const esp_partition_t *part=NULL;
 if(esp_partition_register_external(esp_flash_default_chip,0xd00000,0x300000,"speech",ESP_PARTITION_TYPE_DATA,0x41,&part))return false;
 srmodel_list_t *models=esp_srmodel_init("speech");if(!models)return false;
 char *name=esp_srmodel_filter(models,"mn7","en");
 if(!name||!(mn=esp_mn_handle_from_name(name)))return false;
 model=mn->create(name,6000);
 if(!model||mn->get_samp_rate(model)!=16000||esp_mn_commands_alloc(mn,model)!=ESP_OK)return false;
 mn->set_det_threshold(model,0.35f);
 if(dexProfile.version==1){
  int prev=page;page=TEAM_VIEW;load_bank();page=prev;
 }
 return load_bank();
}
// Synthetic, read-only decoding check. Never calls the microphone or applies commands.
static void probe(const int16_t *example,int size,int expect){
 int n=mn->get_samp_chunksize(model);
 if(n<=0||n>2048)return;
 int16_t *frame=calloc(n,sizeof(*frame));if(!frame)return;
 int result=0;
 mn->clean(model);
 for(int off=-3200;off<size+32000;off+=n){
  for(int j=0;j<n;j++)frame[j]=(off+j<0||off+j>=size)?0:example[off+j];
  if(mn->detect(model,frame)==ESP_MN_STATE_DETECTED){
   esp_mn_results_t *r=mn->get_results(model);
   if(r&&r->num&&r->command_id[0]>0&&r->command_id[0]<=installed)result=ids[r->command_id[0]];
   break;
  }
  animate();WAIT(1);
 }
 mn->clean(model);free(frame);
 if(!result)result=nearest(example,size,bank());
 printf("FIELD SYNTH ID %d EXPECT %d\n",result,expect);
}
static void soundcheck(void){
 { 
 #include "probe.inc"
 probe(example,sizeof example/2,25);
 }
 {
 #include "question.inc"
 probe(example,sizeof example/2,2025);
 }
}
// Gain is confined to recognition. Do not alter playback, codec settings, or
// room-noise gating. Re-evaluate the whole utterance for the template matcher.
static int speechLevel(int16_t *pcm,int count,int *envelope){
 if(count<=0)return 0;
 int64_t sum=0;
 for(int i=0;i<count;i++)sum+=pcm[i];
 int dc=(int)(sum/count),peak=0;
 for(int i=0;i<count;i++){int v=abs(pcm[i]-dc);if(v>peak)peak=v;}
 int ref=peak;
 if(envelope){
  int decay=*envelope-*envelope/12;
  if(decay>ref)ref=decay;
  *envelope=ref;
 }
 // Attack immediately to avoid clipping. At most +24 dB for quiet speech.
 int gain=ref>=12000?1:ref<=750?16:12000/ref;
 for(int i=0;i<count;i++){
  int v=(pcm[i]-dc)*gain;
  pcm[i]=v>32767?32767:v<-32768?-32768:v;
 }
 return peak*gain;
}
static void voiceOption(int id){
 if(id<=0||optionCount>=3)return;
 for(int k=0;k<optionCount;k++)if(optionsId[k]==id)return;
 optionsId[optionCount++]=id;
}
static int listen(void){
 if(bothKeys())return -2;
 if(!codec||!loaded){notify="VOICE OFFLINE";return 0;}
 int n=mn->get_samp_chunksize(model);if(n<=0||n>2048)return 0;
 int16_t *a=heap_caps_calloc(n*2,sizeof(int16_t),MALLOC_CAP_SPIRAM);
 int16_t *capture=heap_caps_malloc(160000,MALLOC_CAP_SPIRAM);
 if(!a||!capture){free(capture);free(a);notify="LOW MEMORY";return 0;}
 gpio_set_level(9,0);mn->clean(model);uint32_t start=now(),last=0;
 int result=0,tail=0,frames=0,samples=0,channel=-1,envelope=0;
 int votes[ESP_MN_RESULT_MAX_NUM]={0},found=0,detectedAt=-1;
 float confidence=0;
 size_t got=0;
 if(i2s_channel_enable(rx)!=ESP_OK){free(capture);free(a);notify="MIC START ERROR";return 0;}
 for(int k=0;k<16;k++)if(i2s_channel_read(rx,a,4*n,&got,0)!=ESP_OK||got==0)break;
 bool training=trainingActive&&trainingActive();
 if(training)trainingDraw(0,0);else scan(0,0);
 flush();
 while(now()-start<5800){
  if(bothKeys()){result=-2;break;}
  int peak=0;
  if(!tail&&button()&&now()-start<4800&&samples+n<=80000){
   if(i2s_channel_read(rx,a,4*n,&got,220)!=ESP_OK||got!=4*n){notify="MIC ERROR";break;}
   // Lock once to a populated codec slot. Ignore constant DC on an unused slot.
   if(channel<0){
    int span[2]={0};
    for(int j=0;j<2;j++){
     int lo=a[j],hi=a[j];
     for(int i=1;i<n;i++){int v=a[2*i+j];if(v<lo)lo=v;if(v>hi)hi=v;}
     span[j]=hi-lo;
    }
    if(span[0]>=48||span[1]>=48)channel=span[1]>span[0]*2?1:0;
   }
   for(int i=0;i<n;i++)a[i]=a[2*i+(channel>0)];
   frames++;memcpy(capture+samples,a,n*2);samples+=n;
   peak=speechLevel(a,n,&envelope);
  }else{
   if(training||!frames||found||++tail*n>12800)break;
   memset(a,0,n*2);
  }
  if(!tail&&now()-last>=100){last=now();if(training)trainingDraw(frames,peak>15500?14:peak/1100);else scan(frames,peak>15500?14:peak/1100);flush();}
  // Do not cut off the utterance on a partial or early network hit.
  if(training||found)continue;
  esp_mn_state_t state=mn->detect(model,a);
  if(state==ESP_MN_STATE_DETECTED){
   esp_mn_results_t *r=mn->get_results(model);
   if(r)for(int k=0;k<r->num&&k<ESP_MN_RESULT_MAX_NUM;k++){
    int cmd=r->command_id[k];if(cmd<=0||cmd>installed)continue;
    if(!found){confidence=r->prob[k];detectedAt=samples;}
    votes[found++]=ids[cmd];
   }
  }
  if(state==ESP_MN_STATE_TIMEOUT)mn->clean(model);
  if(tail)WAIT(1);
 }
 i2s_channel_disable(rx);memset(a,0,n*4);free(a);mn->clean(model);
 if(training){
  if(!notify&&result!=-2)trainingSample(capture,samples);
  memset(capture,0,samples*2);free(capture);return result;
 }
 if(!notify&&result!=-2){
  speechLevel(capture,samples,NULL);
  if(bank()==11){
   result=0;optionCount=optionIndex=0;
   if(found&&confidence>=.70f)result=votes[0];
   else if(found){
    for(int i=0;i<found;i++)voiceOption(votes[i]);
    if(optionCount){page=14;result=-1;}
   }
  }else{
  result=nearest(capture,samples,bank());
  // Silence/flat noise produces no fingerprint. Score a complete utterance
  // before accepting any network result. Disagreement goes to the chooser.
  if(!result&&picks[0]){
   int reliable=found&&confidence>=.72f&&detectedAt+4800>=samples;
   if(reliable&&votes[0]==picks[0])result=picks[0];
   else{
    optionCount=optionIndex=0;
    if(reliable)voiceOption(votes[0]);
    if(scores[0]<6400)voiceOption(picks[0]);
    if(found&&detectedAt+4800>=samples)voiceOption(votes[0]);
    if(scores[0]<6400)for(int k=1;k<3;k++)if(scores[k]<scores[0]+1500)voiceOption(picks[k]);
    for(int k=1;k<found;k++)voiceOption(votes[k]);
    if(optionCount>=2){page=14;result=-1;}
    else if(optionCount==1&&(reliable||(scores[0]<4600&&scores[1]>scores[0]+1800)))result=optionsId[0];
   }
  }
 }
 }
 memset(capture,0,samples*2);free(capture);
 if(!result&&!notify)notify="RETRY / CHECK GEN";
 printf("FIELD LISTEN %s\n",result<0?"CHOICES":result?"MATCH":"MISS");
 return result;
}
static bool archive(void){
 const esp_partition_t *p=NULL;const void *base=NULL;esp_partition_mmap_handle_t map;
 if(esp_partition_register_external(esp_flash_default_chip,0x830000,0x400000,"field",ESP_PARTITION_TYPE_DATA,0x42,&p))return false;
 if(esp_partition_mmap(p,0,ARCHIVE_SIZE,ESP_PARTITION_MMAP_DATA,&base,&map))return false;
 archivePart=p;rom=base;return esp_rom_crc32_le(0,rom,ARCHIVE_SIZE)==ARCHIVE_CRC;
}
static bool off_hold(bool left){
 uint32_t start=now();
 while(left?left_key():button()){
  if(bothKeys())return true; // cancel shutdown and route the chord
  int pct=shutdown_progress(now()-start);
  power_screen(pct);flush();
  if(pct>=100){
   footer("RELEASE TO POWER OFF");flush();
   while(left?left_key():button()){if(bothKeys())return true;WAIT(15);}
   WAIT(75);
   if(left_key()||button())return false;
   // Configure the RTC wake source before releasing the battery latch.
   if(esp_sleep_enable_ext0_wakeup(GPIO_NUM_1,0)!=ESP_OK)return false;
   if(prefDirty){pending=true;prefDirty=false;}checkpoint();
   if(storageFault){footer("SAVE FAILED");flush();WAIT(1200);return false;}
   ident(true,true);
   rtc_gpio_init(1);rtc_gpio_set_direction(1,RTC_GPIO_MODE_INPUT_ONLY);
   rtc_gpio_pulldown_dis(1);rtc_gpio_pullup_en(1);
   gpio_set_level(9,0);
   if(codec)esp_codec_dev_close(codec);
   gpio_set_level(3,0);cmd(0x28);cmd(0x10);WAIT(125);
   gpio_hold_en(GPIO_NUM_3);gpio_hold_en(GPIO_NUM_9);gpio_deep_sleep_hold_en();
   rtc_gpio_set_level(10,0);rtc_gpio_hold_dis(10);
   esp_deep_sleep_start();
  }
  WAIT(25);
 }
 return false;
}
#include "voice_studio.h"
#include "reset.h"
#include "tour.h"
#include "context.h"
#include "favorites.h"
#include "team_pack.h"
static const uint8_t *teamData;
#include "team.h"
#include "pocket_ui.h"
void app_main(void){
 takeTicket();
 resetAction=resetDialog;showHomePartner=showCompanion;
 gpio_deep_sleep_hold_dis();gpio_hold_dis(GPIO_NUM_3);gpio_hold_dis(GPIO_NUM_9);
 panel();srand(esp_random());
 colonyMemory=heap_caps_calloc(1,sizeof(Colony),MALLOC_CAP_SPIRAM);
 if(!profileInit()||!extrasInit()||!voiceBuffers()||!colonyMemory||!mountKitArt()||!archive()){footer("ASSET ERROR");flush();puts("FIELD ASSET FAIL");return;}
 puts("FIELD ASSETS OK");
 {
  int rows=0;
  for(int k=0;k<sizeof voiceIndex/sizeof voiceIndex[0];k++){rows+=unpackVoice(k);if(k%10==0)WAIT(1);}
  printf("FIELD PATTERNS %d\n",rows);
 }
 dexRaised=raisedSpecies;cardDraw=trainerCard;companionPages=partnerPages;batteryInit();storageFault=!journalRead();loadPreferences();panoramaInit();researchInit(esp_random());clockResearch();
 printf("FIELD SETTINGS MUTE %d VOLUME %d MUSIC %d\n",quiet,volume,dexProfile.options[5]);
 printf("FIELD JOURNAL %d\n",!storageFault);
 studioInit();setupInfoTour();setupContext();setupPins();
 _Static_assert(TEAM_SIZE<=0xa9000,"team pack size");
 teamData=kitArt+0x357000;
 if(esp_rom_crc32_le(0,teamData,TEAM_SIZE)!=TEAM_CRC)teamData=NULL;
 printf("FIELD TEAM %d\n",!!teamData);
 refreshJourney=refreshSavedGuide;readParty=importCart;drawTeam=teamDraw;keyTeam=teamKey;openTeam=teamOpen;invokeTeam=teamVoice;
 bool audio=init_audio();printf("FIELD CODEC %d\n",audio);
 if(!wakingGame.magic)ident(false,audio);
 bool voice=init_model();printf("FIELD VOICE %d\n",voice);
 if(voice&&!wakingGame.magic)soundcheck();
 installedEdition=cartEdition();if(!wakingGame.magic&&usb_serial_jtag_is_connected())pocketCheck();
 openIndex();setupStory();loggedCount=indexed(1);masterCount=indexed(3);
 if(!audio||!voice)notify="BROWSE ONLY";else notify=NULL;
 uint32_t bootReady=now();bool dockReported=false;
 uint32_t active=now(),downAt=0,lastUp=0,painted=0;int taps=0;
 bool was=false,consumed=false,dirty=true,leftArmed=false;
 if(wakingGame.magic){
  launchCart=!storageFault&&onboardingDone&&installedEdition;
  if(!launchCart)wakingGame=(SleepTicket){0};
 }
 puts("FIELD READY");
 while(1){
  uint32_t t=now();bool b=button();
  clockResearch();
  if(launchPractice){launchPractice=false;playLesson();dirty=true;active=now();was=consumed=leftArmed=false;taps=0;continue;}
  if(launchCart){launchCart=false;checkpoint();notify=playPocket();page=HOME;dirty=true;active=now();was=consumed=leftArmed=false;taps=0;continue;}
  if(!storageFault&&!onboardingDone&&page!=STORY&&page!=NAME_ENTRY&&page!=8){storyStart();dirty=true;}
  if(prefDirty&&t-active>(page==READER?15000:1500)&&!b&&!was){pending=true;prefDirty=false;checkpoint();if(storageFault){notify="SAVE FAILED";dirty=true;}}
  if(batteryPoll(t)||(!dockReported&&t-bootReady>=34000)){
   printf("FIELD CELL RAW %d EST %d PIN %d\n",batteryRaw(),batteryPercent(),batterySignal());
   if(page!=15&&!was){render(0,notify);flush();}
  }
  bool docked=dockUpdate(t,usb_serial_jtag_is_connected());
  if(usbHost!=docked){usbHost=docked;if(page==HOME)dirty=true;}
  if(!dockReported&&t-bootReady>=34000){
   printf("FIELD DOCK %d AFTER IDLE\n",usbHost);dockReported=true;
  }
  static bool linking=false;
  uint32_t elapsed=t-(page==15?keys.lastKey:active);
  if(page==APP_MENU&&ctxFrom==15&&elapsed>=idleLimit(docked,batteryPercent())){ctxHelp=-1;ctxKey(3);active=t;continue;}
  if(!standby&&!dirty&&!linking&&!walkRequested&&!quickWalk&&!b&&!was&&!taps&&!left_key()&&
     (page!=15||(runningGame&&!keys.down))&&elapsed>=idleLimit(docked,batteryPercent())){
   if(page==15){
    gardenAudio(false);
    if(tr.scene==LIVE)researchBack();
   }
   if(prefDirty){pending=true;prefDirty=false;}
   checkpoint();
   uint32_t begin=now(),frames=0,audioAt=music.writes;int shown=-1;bool tourLogged=false;
   while(!left_key()&&!button()&&showTour(docked,batteryPercent(),elapsed)){
    uint32_t start=now();
    clockResearch();batteryPoll(start);
    panoramaDraw(start-begin);shown=prominentArea(start-begin);
    keysBar("Wake",idleResumeGame()?"Game":onboardingDone?(habitatEvent(shown)?"Explore":"Visit"):"Wake");
    rect(40,115,42,13,BG);
    for(int j=0;j<8;j++)rect(42+j*5,120,3,j==shown?5:3,j==shown?SUN:DIM);
    flush();frames++;
    if(!tourLogged&&start-begin>=12000){printf("FIELD MUSIC %u BLOCKS ERROR %d\n",(unsigned)(music.writes-audioAt),(int)music.failed);printf("FIELD TOUR %lu FRAMES %lu MS\n",(unsigned long)frames,(unsigned long)(start-begin));tourLogged=true;}
    if(pending&&book.tides%15==0)checkpoint();
    uint32_t frame=(start-begin)%10000<2000?100:45;
    while(!button()&&!left_key()&&now()-start<frame){if(!musicPump(NULL))WAIT(10);}
    docked=dockUpdate(now(),usb_serial_jtag_is_connected());
    elapsed=now()-(page==15?keys.lastKey:active);
   }
   bool wakeL=left_key(),wakeR=button();
   musicStop();
   if(wakeL||wakeR){
    enterIdleArea(wakeL,wakeR,shown);
    while(button()||left_key())WAIT(10);
    if(page==15)resetPad(now());
    active=now();dirty=true;leftArmed=false;continue;
   }
   standby=true;
  }
  if(page==15&&!standby){
   if(quickWalk){
    quickWalk=false;runningGame=true;campAt(WALK);resetPad(t);walkRequested=true;
   }
   if(walkRequested){
    walkRequested=false;gardenAudio(false);checkpoint();
    linking=wlStart(t);
    if(!linking){wlStop();resetPad(now());}
   }
   if(linking){
    if(wlLocalPanel()&&bothKeys()){wlStop();linking=false;goto handleHome;}
    if(homeWalkMask(left_key(),button())){walkPanel.released=false;walkPanel.last=t;}
    if(!wlFrame(t)){linking=false;resetPad(now());active=now();}
    WAIT(8);continue;
   }
   if(bothKeys())goto handleHome;
   dirty=false;notify=NULL;taps=0;was=false;
   if(!researchFrame(t)){
    gardenAudio(false);
    fromLegend=false;openIndex();homeCursor=1;homeIcon=number;loggedCount=indexed(1);masterCount=indexed(3);
    active=now();dirty=true;leftArmed=false;
    while(button()){if(left_key())goto handleHome;WAIT(10);}
    continue;
   }
   if(page!=15){gardenAudio(false);if(page==APP_MENU){was=button();consumed=was;}if(page==CARD)runningGame=false;active=now();dirty=true;leftArmed=false;continue;}
   gardenAudio(((tr.mode==GARDEN&&tr.scene==BRIEF)||(tr.mode==DETECT&&tr.scene==LIVE))&&!standby);
   if(!standby){

    WAIT(4);continue;
   }
   if(tr.scene==LIVE)researchBack();
   standby=true;dirty=false;active=t;b=false;
  }
  if(bothKeys())goto handleHome;
  if(!left_key())leftArmed=true;
  if(page!=15&&leftArmed&&left_key()&&!b&&!was&&taps){
   notify=NULL;if(dexPress(false,taps))play();taps=0;dirty=true;active=now();continue;
  }
  if(page!=15&&leftArmed&&left_key()&&!b&&!was){
   leftArmed=false;
   if(page==8){if(off_hold(true))goto handleHome;page=powerFrom;}
   else {
    uint32_t press=now();
    if(scrollingList()){
     ListHold hold={.next=550};
     while(left_key()){
      if(button())goto handleHome;
      if(listAdvance(&hold,now()-press,false)){render(0,NULL);flush();}
      WAIT(10);
     }
     listAdvance(&hold,now()-press,true);
     active=now();dirty=true;taps=0;continue;
    }
    while(left_key()&&now()-press<2000){if(button())goto handleHome;WAIT(10);}
    if(left_key()){
     powerFrom=page;notify=NULL;page=8;power_screen(0);footer("RELEASE THEN HOLD");flush();
     while(left_key()){if(button())goto handleHome;WAIT(10);}WAIT(60);
    }else if(now()-press>=25){
     notify=NULL;if(dexPress(true,1))play();
    }
   }
   dirty=true;active=now();taps=0;continue;
  }
  if(page==8&&b){
   if(off_hold(false))goto handleHome;
   page=powerFrom;dirty=true;active=now();taps=0;was=false;continue;
  }
  if(page==8&&t-active>10000){page=powerFrom;dirty=true;active=now();}
  trialClock=t;
  if(b&&!was){downAt=t;active=t;consumed=false;}
  if(b&&!consumed&&(page!=VOICE_LAB||(trainingActive&&trainingActive()))&&page!=PIN_VIEW&&page!=APP_MENU&&page!=INFO_TOUR&&page!=DEX_MATCH&&page!=QUICK&&page!=STORY&&page!=NAME_ENTRY&&page!=SETTINGS&&t-downAt>=310){
   consumed=true;taps=0;notify=NULL;
   notify=NULL;int id=listen();if(id==-2||bothKeys())goto handleHome;
   if(id>0&&act(id))play();
   dirty=true;
  }
  if(!b&&was){
   if(!consumed&&t-downAt>=18){taps++;lastUp=t;}
   active=t;
  }
  was=b;
  if(!b&&taps&&(trialTimed()||t-lastUp>=275||taps>=3)){
   notify=NULL;if(dexPress(false,taps))play();taps=0;dirty=true;
  }
  if(page==15&&!standby){dirty=false;continue;}
  if(dirty){
   if(voice&&loaded!=bank()&&!load_bank())notify="BANK ERROR";
   active=now();dirty=false;painted=active;render(0,notify);flush();
  }
  t=now();
  if(notify&&t-active>2100){notify=NULL;render(0,NULL);flush();}
  if(trialTimed()&&t-painted>=40){painted=t;render(0,NULL);flush();}
  if((page==INFO_TOUR||page==VOICE_LAB||page==0||page==HOME||(page==CARD&&(cardPage==0||cardPage==17||cardPage==18||cardPage==19)))&&t-active<1250&&t-painted>100){painted=t;render((t-active)/110,notify);flush();}
  if(page==STORY&&t-active<14000&&t-painted>=85){painted=t;render((t-active)/85,notify);flush();}
  if(!b&&standby){
   if(prefDirty){pending=true;prefDirty=false;}checkpoint();
   standby=false;gpio_set_level(3,0);cmd(0x28);cmd(0x10);WAIT(125);
   if(codec)esp_codec_dev_close(codec);
   if(!left_key())gpio_wakeup_enable(1,GPIO_INTR_LOW_LEVEL);
   gpio_wakeup_enable(42,GPIO_INTR_LOW_LEVEL);esp_sleep_enable_gpio_wakeup();
   // Re-sample after LCD shutdown. A host can attach while the display is closing.
   uint32_t detached=now();
   while(!button()&&!left_key()){
    bool connected=dockUpdate(now(),usb_serial_jtag_is_connected());
    if(connected)detached=now();
    else if(now()-detached>=500){esp_light_sleep_start();break;}
    WAIT(25);
   }
   gpio_wakeup_disable(42);gpio_wakeup_disable(1);esp_sleep_disable_wakeup_source(ESP_SLEEP_WAKEUP_GPIO);
   if(codec){esp_codec_dev_sample_info_t fs={.sample_rate=16000,.channel=2,.bits_per_sample=16};
    if(esp_codec_dev_open(codec,&fs)!=0)codec=NULL;else {esp_codec_dev_set_in_gain(codec,30);i2s_channel_disable(rx);}}
   batteryReset();cmd(0x11);WAIT(130);cmd(0x29);if(page==15){resetPad(now());researchDraw();}else render(0,NULL);flush();gpio_set_level(3,1);
   while(button()||left_key())WAIT(15);
   was=consumed=leftArmed=false;active=now();taps=0;dirty=true;
  }
  WAIT(12);
  continue;
handleHome:
  if(page==15)gardenAudio(false);
  finishHomeHold(homeHold());
  was=consumed=leftArmed=false;taps=0;active=now();dirty=true;
 }
}

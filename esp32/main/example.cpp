#include "portable.h"
#include <nvs_flash.h>
#include <esp_timer.h>
#include <freertos/FreeRTOS.h>
#include <freertos/task.h>
#include <cstdio>
#include <fcntl.h>
#include <unistd.h>
// Override one hook in your board file. Return false on I/O failure.
extern "C" bool __attribute__((weak)) boardCounter(uint16_t*){return false;}
extern "C" bool __attribute__((weak)) boardGravity(float*,float*,float*){return false;}
extern "C" void app_main(){
 ESP_ERROR_CHECK(nvs_flash_init());
 int flags=fcntl(STDIN_FILENO,F_GETFL,0);
 if(flags<0||fcntl(STDIN_FILENO,F_SETFL,flags|O_NONBLOCK)<0){puts("Nonblocking serial input unavailable");return;}
 FieldWalk::open();
 puts("Field Walk: s = select, n/p = next/previous, q = close. Compare codes on both devices.");
 int previous=-1,choice=-1,option=-1;
 for(;;){
  uint64_t t=esp_timer_get_time()/1000;
  uint16_t raw;float x,y,z;
  if(boardCounter(&raw))FieldWalk::steps(raw,t);
  else if(boardGravity(&x,&y,&z))FieldWalk::acceleration(x,y,z,t);
  else FieldWalk::invalidate();
  int c=getchar();if(c==EOF)clearerr(stdin);
  if(c=='q')FieldWalk::close();
  if(c=='s'||c=='n'||c=='p')FieldWalk::press(c=='s'?0:c=='n'?1:-1,t);
  FieldWalk::tick(t);
  auto v=FieldWalk::view();
  if(v.page!=previous||v.index!=choice||int(v.screenOff)!=option){
   const char* state[]={"Ready","Waiting","Compare code before s","Reading","Choose","Sending","Saved","Failed","Count during standby?"};
   printf("%s %06u %s %u steps %s %s\n",state[v.page],unsigned(v.code),v.name,unsigned(v.total),v.error?v.error:"",v.page==FieldWalk::OPTIONS?(v.screenOff?"YES":"NO"):"");
   previous=v.page;choice=v.index;option=v.screenOff;
  }
  vTaskDelay(pdMS_TO_TICKS(40));
 }
}

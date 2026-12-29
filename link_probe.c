// POSIX test harness. Two copies of Peanut-GB with a simulated datagram link.
#include <assert.h>
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include <sys/socket.h>
#include <sys/wait.h>
#define ENABLE_SOUND 0
#define ENABLE_LCD 0
#include "main/peanut_gb.h"
#include "main/link_wire.h"
static int sock;
static unsigned dropped,duplicated;
static uint32_t now(void){ struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1000u+t.tv_nsec/1000000; }
#define WAIT(n) usleep(1000*(n))
typedef struct {unsigned action,page;struct{uint32_t trip;} binding;} WlMsg;
static void wlSend(const WlMsg*m){
 if(m->action==LC_REPLY&&m->binding.trip%13==0&&dropped!=m->binding.trip){dropped=m->binding.trip;return;}
 if(m->action==LC_CALL&&m->binding.trip%11==0)WAIT(3);
 send(sock,m,sizeof *m,0);
 if(m->action==LC_CALL&&m->binding.trip%7==0){duplicated++;send(sock,m,sizeof *m,0);}
}
static bool wlPoll(uint32_t t,WlMsg*m){return recv(sock,m,sizeof *m,MSG_DONTWAIT)==sizeof *m;}
static bool wlClub;
static void wlRadioOff(void){}
void pocketCable(bool (*fn)(bool,uint8_t,uint8_t*)){}
#define CLUB_TEST
#include "main/link_club.h"
static uint8_t rd(struct gb_s*g,uint_fast32_t a){return a==0x14d?231:0;}
static void wr(struct gb_s*g,uint_fast32_t a,uint8_t b){}
static void fault(struct gb_s*g,enum gb_error_e e,uint16_t a){abort();}
static enum gb_serial_rx_ret_e serial(struct gb_s*g,uint8_t*r){
 return clubByte(g->hram_io[IO_SC]&1,g->hram_io[IO_SB],r)?GB_SERIAL_RX_SUCCESS:GB_SERIAL_RX_NO_CONNECTION;
}
static void peer(int role){
 struct gb_s g={0};assert(gb_init(&g,rd,rd,wr,fault,NULL)==GB_INIT_NO_ERROR);
 gb_init_serial(&g,NULL,serial);linked=true;clubLast=clubPing=now();
 for(int i=0;i<512;i++){
  uint8_t byte=i;g.hram_io[IO_SB]=role?255-byte:byte;
  g.hram_io[IO_SC]=128+((i/32)%2==role);g.hram_io[IO_IF]=0;
  uint32_t start=now();
  while(!(g.hram_io[IO_IF]&SERIAL_INTR)){
   assert(!linkLost&&now()-start<2500);
   g.cpu_reg.pc.reg=0x200;
   for(int j=0;j<1024;j++)__gb_step_cpu(&g);
   if(!(g.hram_io[IO_IF]&SERIAL_INTR))usleep(100);
  }
  assert(g.hram_io[IO_SB]==(role?byte:255-byte));
 }
 assert(dropped&&duplicated&&cableWire.served==256&&cableWire.sent==256);
 for(int j=0;j<80;j++){clubPump(false,0,NULL,0);WAIT(1);}
 clubLast=now()-31000;assert(!clubPump(false,0,NULL,0)&&linkLost);
 clubStop();assert(!linked);
}
int main(void){
 int f[2];assert(!socketpair(AF_UNIX,SOCK_DGRAM,0,f));
 pid_t child=fork();assert(child>=0);sock=f[!!child];close(f[!child]);
 peer(!!child);close(sock);
 if(!child)_exit(0);
 int s;assert(waitpid(child,&s,0)==child&&WIFEXITED(s)&&!WEXITSTATUS(s));
 puts("PASS 512 serial pairs, both clocks, delayed calls, duplicate packets, dropped replies, idle disconnect");
}

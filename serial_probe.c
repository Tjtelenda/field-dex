// Host only. Two synchronized CPUs, synthetic NOP ROM, no radios or commercial games.
#include <assert.h>
#include <stdlib.h>
#define ENABLE_SOUND 0
#define ENABLE_LCD 0
#include "main/peanut_gb.h"
static struct gb_s cores[2];
static uint8_t tx[2];
static int sent[2];
static uint8_t rd(struct gb_s*g,uint_fast32_t a){return a==0x14d?231:0;}
static void wr(struct gb_s*g,uint_fast32_t a,uint8_t b){}
static void fault(struct gb_s*g,enum gb_error_e e,uint16_t a){abort();}
static void sendByte(struct gb_s*g,uint8_t b){int i=g-cores;tx[i]=b;sent[i]=1;}
static enum gb_serial_rx_ret_e receiveByte(struct gb_s*g,uint8_t*b){
 int i=1-(g-cores);if(!sent[i])return GB_SERIAL_RX_NO_CONNECTION;
 *b=tx[i];sent[i]=0;return GB_SERIAL_RX_SUCCESS;
}
int main(void){
 for(int i=0;i<2;i++){
  assert(gb_init(cores+i,rd,rd,wr,fault,NULL)==GB_INIT_NO_ERROR);
  gb_init_serial(cores+i,sendByte,receiveByte);
 }
 for(int b=0;b<256;b++){
  for(int i=0;i<2;i++){
   cores[i].cpu_reg.pc.reg=0x200;
   cores[i].hram_io[IO_SB]=i?255-b:b;
   cores[i].hram_io[IO_SC]=0x80+(i==(b&1));
   cores[i].hram_io[IO_IF]=0;
  }
  for(int j=0;j<1024;j++)for(int i=0;i<2;i++)__gb_step_cpu(cores+i);
  for(int i=0;i<2;i++){
   assert(cores[i].hram_io[IO_SB]==(i?b:255-b));
   assert(cores[i].hram_io[IO_IF]&SERIAL_INTR);
  }
 }
}

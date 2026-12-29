#pragma once
// Foreground, two-role ESP-NOW transport. Only ephemeral public points are advertised.
// No LAN, peer key storage, Wi-Fi profile, BLE connection or application credentials.
#include "model.h"
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <esp_event.h>
#include <esp_netif.h>
#include <esp_wifi.h>
#include <esp_now.h>
#include <esp_random.h>
#include <mbedtls/ecdh.h>
#include <mbedtls/gcm.h>
#include <mbedtls/md.h>
#include <mbedtls/platform_util.h>
enum {WL_GET=1,WL_PAGE,WL_OFFER,WL_REVIEW,WL_DONE,WL_REFUSE,WL_RECEIVED};
typedef struct {
 WlOffer offer;
 WlEntry item;
 WlBinding binding;
 uint8_t action,page,count;
} WlMsg;
typedef struct {
 uint8_t marker[4],role,kind,reserved[2];
 uint32_t seq;
 uint8_t payload[sizeof(WlMsg)],tag[16];
} WlPacket;
typedef struct {uint8_t address[6]; WlPacket packet;} WlRx;
typedef struct {
 bool loop,driver,air,keyed,confirmed;
 uint8_t role,peer[6],pub[65];
 uint32_t tx,rx,code,lastHello;
 mbedtls_ecp_group group;
 mbedtls_mpi secret;
 mbedtls_gcm_context cipher;
} WlRadio;
static WlRadio airWalk;
static bool wlClub;
static QueueHandle_t wlQueue;
static const uint8_t wlAny[6]={255,255,255,255,255,255};
static int wlRandom(void *ctx,unsigned char *out,size_t n){(void)ctx;esp_fill_random(out,n);return 0;}
static void wlReceive(const esp_now_recv_info_t *info,const uint8_t *data,int len){
 if(len!=(int)sizeof(WlPacket)||!info||!data||memcmp(data,(wlClub?"LC01":"FW01"),4)||!wlQueue)return;
 WlRx r;memcpy(r.address,info->src_addr,6);memcpy(&r.packet,data,sizeof r.packet);
 xQueueSend(wlQueue,&r,0);
}
static bool wlPeer(const uint8_t *addr){
 esp_now_peer_info_t p;
 memset(&p,0,sizeof p);memcpy(p.peer_addr,addr,6);p.channel=1;p.ifidx=WIFI_IF_STA;
 return esp_now_add_peer(&p)==ESP_OK;
}
static void wlRadioOff(void){
 WlRadio *a=&airWalk;
 if(a->air){esp_now_unregister_recv_cb();esp_now_deinit();}
 if(a->driver){esp_wifi_stop();esp_wifi_deinit();}
 if(a->loop)esp_event_loop_delete_default();
 mbedtls_gcm_free(&a->cipher);mbedtls_mpi_free(&a->secret);mbedtls_ecp_group_free(&a->group);
 mbedtls_platform_zeroize(a,sizeof *a);
 // Retain one bounded queue for callback lifetime. Clear stale traffic.
 if(wlQueue)xQueueReset(wlQueue);
}
static bool wlRadioOn(uint8_t role,uint32_t ms){
 WlRadio *a=&airWalk;
 if(!wlQueue)wlQueue=xQueueCreate(4,sizeof(WlRx));
 if(!wlQueue||a->driver||sizeof(WlMsg)<65||sizeof(WlPacket)>ESP_NOW_MAX_DATA_LEN)return false;
 mbedtls_gcm_init(&a->cipher);mbedtls_mpi_init(&a->secret);mbedtls_ecp_group_init(&a->group);
 a->role=role;a->lastHello=ms-800;
 if(esp_netif_init()!=ESP_OK)return false;
 esp_err_t e=esp_event_loop_create_default();a->loop=e==ESP_OK;
 if(!a->loop&&e!=ESP_ERR_INVALID_STATE)return false;
 wifi_init_config_t cfg=WIFI_INIT_CONFIG_DEFAULT();
 cfg.nvs_enable=0;cfg.static_rx_buf_num=6;cfg.static_tx_buf_num=6;cfg.dynamic_rx_buf_num=12;cfg.rx_ba_win=4;
 if(esp_wifi_init(&cfg)!=ESP_OK)return false;
 a->driver=true;
 if(esp_wifi_set_storage(WIFI_STORAGE_RAM)||esp_wifi_set_mode(WIFI_MODE_STA)||esp_wifi_start()||
    esp_wifi_set_channel(1,WIFI_SECOND_CHAN_NONE)||esp_now_init())return false;
 a->air=true;
 if(esp_now_register_recv_cb(wlReceive)||!wlPeer(wlAny))return false;
 mbedtls_ecp_point point;mbedtls_ecp_point_init(&point);
 size_t n=0;
 bool ok=!mbedtls_ecp_group_load(&a->group,MBEDTLS_ECP_DP_SECP256R1)&&
   !mbedtls_ecdh_gen_public(&a->group,&a->secret,&point,wlRandom,NULL)&&
   !mbedtls_ecp_point_write_binary(&a->group,&point,MBEDTLS_ECP_PF_UNCOMPRESSED,&n,a->pub,65)&&n==65;
 mbedtls_ecp_point_free(&point);return ok;
}
static bool wlAgree(const WlRx *r){
 WlRadio *a=&airWalk;
 mbedtls_ecp_point other;mbedtls_ecp_point_init(&other);
 mbedtls_mpi shared;mbedtls_mpi_init(&shared);
 uint8_t secret[32],digest[32],transcript[134]={'F','W','0','1'};
 if(wlClub)memcpy(transcript,"LC01",4);
 memcpy(transcript+4+65*a->role,a->pub,65);
 memcpy(transcript+4+65*(1-a->role),r->packet.payload,65);
 bool ok=!mbedtls_ecp_point_read_binary(&a->group,&other,r->packet.payload,65)&&
   !mbedtls_ecp_check_pubkey(&a->group,&other)&&
   !mbedtls_ecdh_compute_shared(&a->group,&shared,&other,&a->secret,wlRandom,NULL)&&
   !mbedtls_mpi_write_binary(&shared,secret,32)&&
   !mbedtls_md_hmac(mbedtls_md_info_from_type(MBEDTLS_MD_SHA256),secret,32,transcript,sizeof transcript,digest)&&
   !mbedtls_gcm_setkey(&a->cipher,MBEDTLS_CIPHER_ID_AES,digest,128)&&wlPeer(r->address);
 if(ok){
  memcpy(&a->code,digest+16,4);a->code%=1000000;
  memcpy(a->peer,r->address,6);a->keyed=true;
  mbedtls_mpi_free(&a->secret);
 }
 mbedtls_mpi_free(&shared);mbedtls_ecp_point_free(&other);
 mbedtls_platform_zeroize(secret,sizeof secret);mbedtls_platform_zeroize(digest,sizeof digest);return ok;
}
static void wlSend(const WlMsg *m){
 WlRadio *a=&airWalk;
 if(!a->air||!a->confirmed||!a->keyed||a->tx==UINT32_MAX)return;
 WlPacket p;memset(&p,0,sizeof p);memcpy(p.marker,(wlClub?"LC01":"FW01"),4);p.role=a->role;p.kind=1;p.seq=++a->tx;
 if(!mbedtls_gcm_crypt_and_tag(&a->cipher,MBEDTLS_GCM_ENCRYPT,sizeof *m,(const uint8_t*)&p,12,NULL,0,(const uint8_t*)m,p.payload,16,p.tag))
  esp_now_send(a->peer,(const uint8_t*)&p,sizeof p);
}
static bool wlPoll(uint32_t ms,WlMsg *m){
 WlRadio *a=&airWalk;if(!a->air)return false;
 if(!a->rx&&ms-a->lastHello>=600){
  WlPacket p;memset(&p,0,sizeof p);memcpy(p.marker,(wlClub?"LC01":"FW01"),4);p.role=a->role;memcpy(p.payload,a->pub,65);
  esp_now_send(wlAny,(const uint8_t*)&p,sizeof p);a->lastHello=ms;
 }
 WlRx r;
 for(int i=0;i<4&&xQueueReceive(wlQueue,&r,0)==pdTRUE;i++){
  WlPacket *p=&r.packet;
  if(p->role!=1-a->role)continue;
  if(!p->kind&&!a->keyed){wlAgree(&r);continue;}
  if(p->kind!=1||!a->confirmed||!a->keyed||memcmp(a->peer,r.address,6)||p->seq<=a->rx)continue;
  if(mbedtls_gcm_auth_decrypt(&a->cipher,sizeof *m,(const uint8_t*)p,12,NULL,0,p->tag,16,p->payload,(uint8_t*)m))continue;
  a->rx=p->seq;
  m->item.name[13]=0;
  return true;
 }
 return false;
}

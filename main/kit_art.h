#pragma once
static const uint8_t *kitArt;
static bool mountKitArt(void){
 const esp_partition_t *p=esp_partition_find_first(ESP_PARTITION_TYPE_APP,ESP_PARTITION_SUBTYPE_APP_OTA_0,NULL);
 if(!p||p->address!=0x20000||p->size!=0x400000)return false;
 static esp_partition_mmap_handle_t handle;
 const void *data=NULL;
 if(esp_partition_mmap(p,0,0x400000,ESP_PARTITION_MMAP_DATA,&data,&handle)!=ESP_OK)return false;
 kitArt=data;
 return !memcmp(kitArt,"TLKIT03!",8)&&esp_rom_crc32_le(0,kitArt,1962835)==0x4efc803fu;
}

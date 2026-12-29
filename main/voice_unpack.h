#pragma once
#include "speech_blocks.inc"
#ifdef ESP_PLATFORM
#include "miniz.h"
static tinfl_decompressor *unpacker;
static VoicePattern *voiceRows;
static bool voiceBuffers(void){
 unpacker=heap_caps_malloc(sizeof *unpacker,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
 voiceRows=heap_caps_malloc(32*sizeof *voiceRows,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
 return unpacker&&voiceRows;
}
#else
#include <zlib.h>
static VoicePattern voiceRows[32];
#endif
static int unpackVoice(int index){
 const typeof(voiceIndex[0]) *b=&voiceIndex[index];
 size_t bytes=sizeof(*voiceRows)*b->count;
 if(b->count>32||b->offset+b->len>sizeof voiceBytes)return 0;
 const uint8_t *source=voiceBytes+b->offset;
 uint8_t *out=(uint8_t *)voiceRows;
#ifdef ESP_PLATFORM
 size_t available=b->len,received=bytes;
 tinfl_init(unpacker);
 if(tinfl_decompress(unpacker,source,&available,out,out,&received,TINFL_FLAG_USING_NON_WRAPPING_OUTPUT_BUF)!=TINFL_STATUS_DONE||
    received!=bytes||esp_rom_crc32_le(0,out,bytes)!=b->hash)return 0;
#else
 z_stream s={.next_in=(Bytef*)source,.avail_in=b->len,.next_out=out,.avail_out=bytes};
 if(inflateInit2(&s,-15)!=Z_OK)return 0;
 int status=inflate(&s,Z_FINISH);inflateEnd(&s);
 if(status!=Z_STREAM_END||s.total_out!=bytes||crc32(0,out,bytes)!=b->hash)return 0;
#endif
 return b->count;
}

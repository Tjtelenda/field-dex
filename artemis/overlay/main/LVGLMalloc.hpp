#ifndef ARTEMIS_FIRMWARE_LVGLMALLOC_HPP
#define ARTEMIS_FIRMWARE_LVGLMALLOC_HPP

#include "esp_heap_caps.h"
#include "multi_heap.h"
#include <stdlib.h>

// LVGL owns its allocations on the GUI task. Keep its frequently resized
// scanline buffers and widget data isolated from networking and BLE heaps.
static inline multi_heap_handle_t tl_gui_heap(void){
    static multi_heap_handle_t pool;
    if(!pool){
        const size_t bytes=384*1024;
        void *mem=heap_caps_malloc(bytes,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
        if(!mem || !(pool=multi_heap_register(mem,bytes)))abort();
    }
    return pool;
}
#undef LV_MEM_CUSTOM_ALLOC
#undef LV_MEM_CUSTOM_FREE
#undef LV_MEM_CUSTOM_REALLOC
#define LV_MEM_CUSTOM_ALLOC(size) multi_heap_malloc(tl_gui_heap(),(size))
#define LV_MEM_CUSTOM_FREE(ptr) multi_heap_free(tl_gui_heap(),(ptr))
#define LV_MEM_CUSTOM_REALLOC(ptr,size) multi_heap_realloc(tl_gui_heap(),(ptr),(size))
#endif

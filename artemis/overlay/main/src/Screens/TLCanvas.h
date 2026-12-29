#pragma once
#include "TLScene.h"
#include <lvgl.h>
#include <esp_heap_caps.h>
namespace TL {
inline lv_obj_t* panel(lv_obj_t* parent,int w,int h,int x=0,int y=0,bool floating=true){
   auto c=lv_canvas_create(parent);
   auto pixels=heap_caps_calloc(w*h,sizeof(lv_color_t),MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
   if(!pixels){lv_obj_del(c);return nullptr;}
   lv_canvas_set_buffer(c,pixels,w,h,LV_IMG_CF_TRUE_COLOR);
   lv_obj_add_event_cb(c,[](lv_event_t* e){free(lv_event_get_user_data(e));},LV_EVENT_DELETE,pixels);
   if(floating)lv_obj_add_flag(c,LV_OBJ_FLAG_FLOATING);
   lv_obj_clear_flag(c,LV_OBJ_FLAG_CLICKABLE|LV_OBJ_FLAG_SCROLLABLE);
   lv_obj_set_pos(c,x,y);
   return c;
}
inline Scene paint(lv_obj_t* c,int tick){
   auto img=lv_canvas_get_img(c);
   lv_obj_invalidate(c);
   return Scene((void*)img->data,img->header.w,img->header.h,tick);
}
}

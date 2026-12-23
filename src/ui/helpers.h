#pragma once
#include <lvgl.h>

void startPulse(lv_obj_t *object);
void stopPulse(lv_obj_t *object, bool showObject);
void animateArc(lv_obj_t *object, int32_t new_val);
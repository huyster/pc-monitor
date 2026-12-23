#include "helpers.h"

// Callback to adjust the object's opacity to look like pulsing.
static void setOpaCb(void *object, int32_t v)
{
    lv_obj_set_style_opa((lv_obj_t *)object, v, LV_PART_MAIN);
}

// Call this to start the object pulsing.
void startPulse(lv_obj_t *object)
{
    if (!object)
    {
        return;
    }
    
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, object);
    lv_anim_set_values(&a, LV_OPA_COVER, LV_OPA_TRANSP); // 255 down to 0
    lv_anim_set_time(&a, 500);                          // 500ms fade out
    lv_anim_set_playback_time(&a, 500);                 // 500ms fade back in
    lv_anim_set_repeat_count(&a, LV_ANIM_REPEAT_INFINITE);
    lv_anim_set_exec_cb(&a, setOpaCb);
    lv_anim_start(&a);
}

// Call this to stop the pulsing.
void stopPulse(lv_obj_t *object, bool showObject)
{
    if (!object)
    {
        return;
    }
    
    lv_anim_del(object, setOpaCb);
    lv_obj_set_style_opa(object, showObject ? LV_OPA_100 : LV_OPA_0, LV_PART_MAIN);
}

// The callback receives the interpolated number 'v' and updates the arc
static void setArcValCb(void * object, int32_t v)
{
    lv_arc_set_value((lv_obj_t *)object, v);
}

// Call this whenever your sensor gets a new reading (e.g., animate_arc(objects.temp_arc, 25))
void animateArc(lv_obj_t *object, int32_t new_val)
{
    if (!object)
    {
        return;
    }
    
    lv_anim_t a;
    lv_anim_init(&a);
    lv_anim_set_var(&a, object);
    
    // Slide from whatever value the arc currently shows to the new value
    lv_anim_set_values(&a, lv_arc_get_value(object), new_val); 
    lv_anim_set_time(&a, 400); // 400ms smooth glide
    lv_anim_set_path_cb(&a, lv_anim_path_ease_out); // Starts fast, slows down gently at the target
    lv_anim_set_exec_cb(&a, setArcValCb);
    
    lv_anim_start(&a);
}
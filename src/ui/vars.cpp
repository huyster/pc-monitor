#include <cstring>
#include "vars.h"
#include "screens.h"
#include "app_helper.h"
#include "helpers.h"

volatile bool v_monitoring_dirty = false;

static lv_color_t getThresholdColour(int tempC)
{
    if (tempC >= 85) return lv_color_hex(0xFF3B30); // Critical Red
    if (tempC >= 75) return lv_color_hex(0xFB923C); // Hot Orange
    if (tempC >= 65) return lv_color_hex(0xFBBF24); // Warm Amber
    if (tempC >= 45) return lv_color_hex(0x34D399); // Normal Mint Green
    return lv_color_hex(0x38BDF8);                  // Idle Cyan
}

static char boot_status_text[60] = "Booting.";
extern "C" void set_var_boot_status_text(const char *value)
{
    strlcpy(boot_status_text, value, sizeof(boot_status_text));
}
extern "C" const char *get_var_boot_status_text()
{
    return boot_status_text;
}

static char boot_status_detail[32];
extern "C" void set_var_status_details_text(const char *value)
{
    strlcpy(boot_status_detail, value, sizeof(boot_status_detail));
}
extern "C" const char *get_var_status_details_text()
{
    return boot_status_detail;
}

static char cpuTempStr[16] = "--.-°C";
static char gpuTempStr[16] = "--.-°C";
static char cpuLoadStr[16] = "--.-%";
static char gpuLoadStr[16] = "--.-%";

ChipDetails lvgl_chips[2];
DriveDetails lvgl_drives[4];

// This is on Core0...
void set_monitoring_details(const ChipDetails (&chips)[2], const DriveDetails (&drives)[4])
{
    size_t count = sizeof(lvgl_chips) / sizeof(lvgl_chips[0]);
    for (size_t i = 0; i < count; i++)
    {
        lvgl_chips[i].load = chips[i].load;
        lvgl_chips[i].temp = chips[i].temp;
    }
    snprintf(cpuTempStr, sizeof(cpuTempStr), "%.1f°C", lvgl_chips[0].temp);
    snprintf(gpuTempStr, sizeof(gpuTempStr), "%.1f°C", lvgl_chips[1].temp);
    snprintf(cpuLoadStr, sizeof(cpuLoadStr), "%.1f%%", lvgl_chips[0].load);
    snprintf(gpuLoadStr, sizeof(gpuLoadStr), "%.1f%%", lvgl_chips[1].load);

    count = sizeof(lvgl_drives) / sizeof(lvgl_drives[0]);
    for (size_t i = 0; i < count; i++)
    {
        // Safely copy drive name (or fallback if empty)
        if (drives[i].name[0] == '\0')
        {
            strlcpy(lvgl_drives[i].name, "Unknown Drive", sizeof(lvgl_drives[i].name));
        }
        else
        {
            strlcpy(lvgl_drives[i].name, drives[i].name, sizeof(lvgl_drives[i].name));
        }

        // Format free space with " free" suffix (or fallback if empty)
        if (drives[i].space[0] == '\0')
        {
            strlcpy(lvgl_drives[i].space, "unknown", sizeof(lvgl_drives[i].space));
        }
        else
        {
            snprintf(lvgl_drives[i].space, sizeof(lvgl_drives[i].space), "%s free", drives[i].space);
        }

        lvgl_drives[i].load = drives[i].load;
    }

    v_monitoring_dirty = true; // Signal Core 1 to update LVGL widget colors safely
}

// Call this from loop() on Core 1 when SCREEN_ID_MONITOR is active:
void update_monitoring_styles(bool forceUpdate)
{
    if (!v_monitoring_dirty && !forceUpdate)
    {
        return;
    }
    v_monitoring_dirty = false;

    animateArc(objects.dial_arc_1, lvgl_chips[0].load*10);
    animateArc(objects.dial_arc_2, lvgl_chips[1].load*10);

    lv_obj_t *temp_objects[2] = {
        objects.dial_temp_1,
        objects.dial_temp_2,
    };
    for (size_t i = 0; i < 2; i++)
    {
        if (temp_objects[i] != NULL)
        {
            lv_obj_set_style_text_color(temp_objects[i], getThresholdColour(lvgl_chips[i].temp), LV_PART_MAIN);
        }
    }

    // Local array evaluated at call time (after ui_init() has created the widgets)
    lv_obj_t *bar_objects[4] = {
        objects.space_bar_1,
        objects.space_bar_2,
        objects.space_bar_3,
        objects.space_bar_4
    };
    for (size_t i = 0; i < 4; i++)
    {
        if (bar_objects[i] != NULL)
        {
            lv_obj_set_style_bg_color(bar_objects[i], getThresholdColour(lvgl_drives[i].load), LV_PART_INDICATOR);
        }
    }
}

void set_warning(bool showWarning)
{
    static bool lastState = true;

    if (objects.connection_warning != NULL && showWarning != lastState)
    {
        lastState = showWarning;
        if (showWarning)
        {
            startPulse(objects.connection_warning);
        }
        else
        {
            stopPulse(objects.connection_warning, false);
        }
    }
}

static char pcName[20] = "my pc";
extern "C" void set_var_pc_name(const char *value) 
{
    strlcpy(pcName, value, sizeof(pcName));
}
extern "C" const char *get_var_pc_name() 
{
    return pcName;
}


extern "C" void set_var_cpu_temp(const char *value) {}
extern "C" const char *get_var_cpu_temp()
{
    return cpuTempStr;
}

extern "C" void set_var_gpu_temp(const char *value) {}
extern "C" const char *get_var_gpu_temp()
{
    return gpuTempStr;
}

extern "C" void set_var_cpu_load_str(const char *value) {}
extern "C" const char *get_var_cpu_load_str() {
    return cpuLoadStr;
}

extern "C" void set_var_gpu_load_str(const char *value) {}
extern "C" const char *get_var_gpu_load_str() {
    return gpuLoadStr;
}


extern "C" void set_var_drive_name_1(const char *value) {}
extern "C" const char *get_var_drive_name_1() {
    return lvgl_drives[0].name;
}

extern "C" void set_var_drive_load_1(float value) {}
extern "C" float get_var_drive_load_1() {
    return lvgl_drives[0].load;
}

extern "C" void set_var_drive_free_1(const char *value) {}
extern "C" const char *get_var_drive_free_1() {
    return lvgl_drives[0].space;
}


extern "C" void set_var_drive_name_2(const char *value) {}
extern "C" const char *get_var_drive_name_2() {
    return lvgl_drives[1].name;
}

extern "C" void set_var_drive_load_2(float value) {}
extern "C" float get_var_drive_load_2() {
    return lvgl_drives[1].load;
}

extern "C" void set_var_drive_free_2(const char *value) {}
extern "C" const char *get_var_drive_free_2() {
    return lvgl_drives[1].space;
}


extern "C" void set_var_drive_name_3(const char *value) {}
extern "C" const char *get_var_drive_name_3() {
    return lvgl_drives[2].name;
}

extern "C" void set_var_drive_load_3(float value) {}
extern "C" float get_var_drive_load_3() {
    return lvgl_drives[2].load;
}

extern "C" void set_var_drive_free_3(const char *value) {}
extern "C" const char *get_var_drive_free_3() {
    return lvgl_drives[2].space;
}


extern "C" void set_var_drive_name_4(const char *value) {}
extern "C" const char *get_var_drive_name_4() {
    return lvgl_drives[3].name;
}

extern "C" void set_var_drive_load_4(float value) {}
extern "C" float get_var_drive_load_4() {
    return lvgl_drives[3].load;
}

extern "C" void set_var_drive_free_4(const char *value) {}
extern "C" const char *get_var_drive_free_4() {
    return lvgl_drives[3].space;
}

static char roomTempStr[16] = "n/a";
void setRoomTempStr(float roomTemp)
{
    snprintf(roomTempStr, sizeof(roomTempStr), "%.1f°C", roomTemp);
}
extern "C" void set_var_room_temp(const char *value) {}
extern "C" const char *get_var_room_temp()
{
    return roomTempStr;
}

static char roomHumidityStr[16] = "n/a";
void setRoomHumidityStr(float roomHumidity)
{
    snprintf(roomHumidityStr, sizeof(roomHumidityStr), "%.1f%%", roomHumidity);
}
extern "C" void set_var_room_humidity(const char *value) {}
extern "C" const char *get_var_room_humidity()
{
    return roomHumidityStr;
}




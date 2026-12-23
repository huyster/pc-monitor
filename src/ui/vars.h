#ifndef EEZ_LVGL_UI_VARS_H
#define EEZ_LVGL_UI_VARS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

// enum declarations

// Flow global variables

enum FlowGlobalVariables {
    FLOW_GLOBAL_VARIABLE_BOOT_STATUS_TEXT = 0,
    FLOW_GLOBAL_VARIABLE_STATUS_DETAILS_TEXT = 1,
    FLOW_GLOBAL_VARIABLE_GPU_TEMP = 2,
    FLOW_GLOBAL_VARIABLE_CPU_TEMP = 3,
    FLOW_GLOBAL_VARIABLE_CPU_LOAD_STR = 4,
    FLOW_GLOBAL_VARIABLE_GPU_LOAD_STR = 5,
    FLOW_GLOBAL_VARIABLE_DRIVE_NAME_1 = 6,
    FLOW_GLOBAL_VARIABLE_DRIVE_LOAD_1 = 7,
    FLOW_GLOBAL_VARIABLE_DRIVE_FREE_1 = 8,
    FLOW_GLOBAL_VARIABLE_DRIVE_NAME_2 = 9,
    FLOW_GLOBAL_VARIABLE_DRIVE_LOAD_2 = 10,
    FLOW_GLOBAL_VARIABLE_DRIVE_FREE_2 = 11,
    FLOW_GLOBAL_VARIABLE_DRIVE_NAME_3 = 12,
    FLOW_GLOBAL_VARIABLE_DRIVE_LOAD_3 = 13,
    FLOW_GLOBAL_VARIABLE_DRIVE_FREE_3 = 14,
    FLOW_GLOBAL_VARIABLE_DRIVE_NAME_4 = 15,
    FLOW_GLOBAL_VARIABLE_DRIVE_LOAD_4 = 16,
    FLOW_GLOBAL_VARIABLE_DRIVE_FREE_4 = 17,
    FLOW_GLOBAL_VARIABLE_PC_NAME = 18,
    FLOW_GLOBAL_VARIABLE_ROOM_TEMP = 19,
    FLOW_GLOBAL_VARIABLE_ROOM_HUMIDITY = 20
};

// Native global variables

extern const char *get_var_boot_status_text();
extern void set_var_boot_status_text(const char *value);
extern const char *get_var_status_details_text();
extern void set_var_status_details_text(const char *value);
extern const char *get_var_gpu_temp();
extern void set_var_gpu_temp(const char *value);
extern const char *get_var_cpu_temp();
extern void set_var_cpu_temp(const char *value);
extern const char *get_var_cpu_load_str();
extern void set_var_cpu_load_str(const char *value);
extern const char *get_var_gpu_load_str();
extern void set_var_gpu_load_str(const char *value);
extern const char *get_var_drive_name_1();
extern void set_var_drive_name_1(const char *value);
extern float get_var_drive_load_1();
extern void set_var_drive_load_1(float value);
extern const char *get_var_drive_free_1();
extern void set_var_drive_free_1(const char *value);
extern const char *get_var_drive_name_2();
extern void set_var_drive_name_2(const char *value);
extern float get_var_drive_load_2();
extern void set_var_drive_load_2(float value);
extern const char *get_var_drive_free_2();
extern void set_var_drive_free_2(const char *value);
extern const char *get_var_drive_name_3();
extern void set_var_drive_name_3(const char *value);
extern float get_var_drive_load_3();
extern void set_var_drive_load_3(float value);
extern const char *get_var_drive_free_3();
extern void set_var_drive_free_3(const char *value);
extern const char *get_var_drive_name_4();
extern void set_var_drive_name_4(const char *value);
extern float get_var_drive_load_4();
extern void set_var_drive_load_4(float value);
extern const char *get_var_drive_free_4();
extern void set_var_drive_free_4(const char *value);
extern const char *get_var_pc_name();
extern void set_var_pc_name(const char *value);
extern const char *get_var_room_temp();
extern void set_var_room_temp(const char *value);
extern const char *get_var_room_humidity();
extern void set_var_room_humidity(const char *value);

#ifdef __cplusplus
}
#endif

#endif /*EEZ_LVGL_UI_VARS_H*/
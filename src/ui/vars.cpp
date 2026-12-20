#include <string>
#include "vars.h"

std::string boot_status_text;
extern "C" const char *get_var_boot_status_text() {
    return boot_status_text.c_str();
}

extern "C" void set_var_boot_status_text(const char *value) {
    boot_status_text = value;
}

std::string update_percentage;
extern "C" const char *get_var_status_details_text() {
    return update_percentage.c_str();
}

extern "C" void set_var_status_details_text(const char *value) {
    update_percentage = value;
}
#pragma once
#include <Arduino.h>
#include <ArduinoJson.h>

struct ChipDetails
{
    float load;
    float temp;
};

struct DriveDetails
{
    char name[32];
    char space[20];
    float load;
};

struct PollerConfig
{
    const char *url;
    uint32_t pollIntervalMs;
    uint32_t httpTimeoutMs;
    JsonDocument filter;
};

void set_warning(bool showWarning);
void set_monitoring_details(const ChipDetails (&chips)[2], const DriveDetails (&drives)[4]);
void update_monitoring_styles(bool forceUpdate = false);
void setRoomTempStr(float roomTemp);
void setRoomHumidityStr(float roomHumidity);

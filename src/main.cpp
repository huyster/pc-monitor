#include <Arduino.h>
#include <TFT_eSPI.h>
#include <wifi_helper.h>
#include <ota_helper.h>
#include <https_helper.h>
#include "ui/ui.h"
#include <ui/vars.h>
#include <ui/screens.h>
#include "lhm_json_parser.h"
#include "app_helper.h"
#include <Wire.h>
#include <Adafruit_AHTX0.h>


// Boot screen volatiles...
volatile bool v_show_boot_page = true;
static char v_boot_status[60] = "";
static char v_boot_status_details[32] = "";
volatile bool v_aht20_started = false;

// Display items...
static const uint32_t SCREEN_WIDTH  = 320;
static const uint32_t SCREEN_HEIGHT = 240;
TFT_eSPI tft = TFT_eSPI();


// Temprature sensor...
#define I2C_DATA 17
#define I2C_CLOCK 18
Adafruit_AHTX0 aht;


// LVGL items...
#define BUF_LINES     30
#define BUF_SIZE_BYTES (SCREEN_WIDTH * BUF_LINES * sizeof(lv_color_t))
static lv_color_t *buf1 = nullptr;
static lv_color_t *buf2 = nullptr;
volatile bool v_show_warning = true;
static char v_pc_name[20];
static volatile float v_cpu_load = 0.0f;
static volatile float v_gpu_load = 0.0f;

// Libre Hardware Monitor settings...
#define LHM_URL "http://192.168.1.107:8085/data.json"


// Variables here...
TaskHandle_t networkTaskHandle = NULL;


// Function prototypes... setup() & loop() always top!
void bootupTask(void *parameter);
void pollTelemetryTask(void *parameter);

void my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map);
static uint32_t my_tick_get_cb(void);

void processOtaStatus(OtaStatusEnum status, int progress);
void processNetworkStatus(WifiStatusEnum status, const char *additionalInfo);
void initialiseAhtSensor();

void updateMatrixRain(TFT_eSPI &tft, bool reset = false);


// Function implementations from here...
void setup()
{
    Serial.begin(115200);
    delay(500);

    // Initialise custom I2C pins...
    Wire.begin(I2C_DATA, I2C_CLOCK);


    // Initialise display hardware...
    tft.init();
    tft.setRotation(1);
    tft.fillScreen(TFT_BLACK);

   // Initialise LVGL...
    lv_init();
    lv_tick_set_cb(my_tick_get_cb);

    buf1 = (lv_color_t *)heap_caps_malloc(BUF_SIZE_BYTES, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);
    buf2 = (lv_color_t *)heap_caps_malloc(BUF_SIZE_BYTES, MALLOC_CAP_DMA | MALLOC_CAP_INTERNAL);

    lv_display_t *disp = lv_display_create(SCREEN_WIDTH, SCREEN_HEIGHT);
    lv_display_set_flush_cb(disp, my_disp_flush);
    lv_display_set_buffers(disp, buf1, buf2, BUF_SIZE_BYTES, LV_DISPLAY_RENDER_MODE_PARTIAL);

    // Initialise EEZ Studio UI...
    ui_init();

    // Runs Wi-Fi monitoring and OTA on Core0...
    xTaskCreatePinnedToCore(
        bootupTask,
        "Network_Task",
        4096,
        NULL,
        1,
        &networkTaskHandle,
        0
    );

    //5. Poll LHM for telemetry...
    static PollerConfig pollerConfig = {
        .url = LHM_URL,
        .pollIntervalMs = 1000,
        .httpTimeoutMs = 5000,
        .filter = JsonDocument()
    };

    JsonVariant node = pollerConfig.filter.to<JsonVariant>();
    for (int depth = 0; depth < 7; depth++)
    {
        node["Text"] = true;
        node["SensorId"] = true;
        node["Value"] = true;
        node = node["Children"][0].to<JsonVariant>();
    }
    node.set(true);

    xTaskCreatePinnedToCore(
        pollTelemetryTask,
        "LHM_Poller",
        4096*2,
        &pollerConfig,
        1,
        NULL,
        0
    );
}

void loop()
{
    static int currentScreen = -1;
    static uint32_t lastAhtPolled = 0;
    static sensors_event_t humidity, temp;

    if (v_show_boot_page)
    {
        if (currentScreen != SCREEN_ID_BOOTING)
        {
            loadScreen(SCREEN_ID_BOOTING);
            lv_obj_invalidate(lv_screen_active());
            currentScreen = SCREEN_ID_BOOTING;
        }

        set_var_boot_status_text(v_boot_status);
        set_var_status_details_text(v_boot_status_details);
    }
    else
    {
        uint32_t now = millis();
        if (v_aht20_started && (now - lastAhtPolled >= 5000))
        {
            aht.getEvent(&humidity, &temp);
            setRoomTempStr(temp.temperature);
            setRoomHumidityStr(humidity.relative_humidity);
            lastAhtPolled = now;
        }

        bool forceStyleUpdate = false;
        if (currentScreen != SCREEN_ID_MONITOR)
        {
            loadScreen(SCREEN_ID_MONITOR);
            lv_obj_invalidate(lv_screen_active());
            currentScreen = SCREEN_ID_MONITOR;
            forceStyleUpdate = true;
        }

        set_var_pc_name(v_pc_name);
        set_warning(v_show_warning);
        update_monitoring_styles(forceStyleUpdate);
    }

    ui_tick();
    lv_timer_handler();
    delay(16);
}


void bootupTask(void *parameter)
{
    // Runs on Core 0 while Core 1 renders the LVGL boot screen
    v_show_boot_page = true;
    setupWiFi(WIFI_SSID, WIFI_PASS, 15000, processNetworkStatus);
    setupOTA(OTA_HOST, OTA_PASS, processOtaStatus);
    initialiseAhtSensor();
    v_show_boot_page = false;

    for (;;)
    {
        handleWiFi();
        handleOTA();
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

// LVGL 9 display flush callback
void my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map)
{
    uint32_t w = lv_area_get_width(area);
    uint32_t h = lv_area_get_height(area);

    lv_draw_sw_rgb565_swap(px_map, w * h);

    tft.startWrite();
    tft.pushImage(area->x1, area->y1, w, h, (uint16_t *)px_map);
    tft.endWrite();

    lv_display_flush_ready(disp);
}

// Provides millisecond timing to LVGL 9
static uint32_t my_tick_get_cb(void)
{
    return millis();
}

void processOtaStatus(OtaStatusEnum status, int progressPercentage)
{
    switch (status)
    {
        case STARTED:
            strlcpy(v_boot_status, "OTA Starting.", sizeof(v_boot_status));
            strlcpy(v_boot_status_details, "", sizeof(v_boot_status_details));
            v_show_boot_page = true;
            break;
        case PROGRESSING:
            strlcpy(v_boot_status, "OTA Updating...", sizeof(v_boot_status));
            snprintf(v_boot_status_details, sizeof(v_boot_status_details), "%d%%", progressPercentage);
            break;
        case COMPLETED:
            strlcpy(v_boot_status, "OTA Update Complete.", sizeof(v_boot_status));
            strlcpy(v_boot_status_details, "100%", sizeof(v_boot_status_details));
            vTaskDelay(pdMS_TO_TICKS(1000));    // Give Core 1 a moment to render 100% before reboot
            break;
        case FAILED:
        default:
            strlcpy(v_boot_status, "OTA Update has failed; reboot board to clean up.", sizeof(v_boot_status));
            break;
    }
}

void processNetworkStatus(WifiStatusEnum status, const char *additionalInfo)
{
    if (additionalInfo == nullptr)
    {
        strlcpy(v_boot_status_details, "", sizeof(v_boot_status_details));
    }
    else
    {
        strlcpy(v_boot_status_details, additionalInfo, sizeof(v_boot_status_details));
    }

    switch (status)
    {
        case WIFI_CONNECTING:
            strlcpy(v_boot_status, "WiFi Connecting to:", sizeof(v_boot_status));
            break;
        case WIFI_CONNECTED:
            strlcpy(v_boot_status, "WiFi Connected:", sizeof(v_boot_status));
            vTaskDelay(pdMS_TO_TICKS(2000));
            break;
        case WIFI_FAILED:
            strlcpy(v_boot_status, "WiFi Initial connection timed out.", sizeof(v_boot_status));
            vTaskDelay(pdMS_TO_TICKS(2000));
            break;
        case NTP_SYNCING:
            strlcpy(v_boot_status, "NTP Syncing time.", sizeof(v_boot_status));
            break;
        case NTP_SYNCED:
            strlcpy(v_boot_status, "NTP Time synced:", sizeof(v_boot_status));
            vTaskDelay(pdMS_TO_TICKS(2000));
            break;
        case NTP_FAILED:
            strlcpy(v_boot_status, "NTP Sync timed out.", sizeof(v_boot_status));
            vTaskDelay(pdMS_TO_TICKS(2000));
            break;
        default:
            break;
    }
}

void pollTelemetryTask(void *parameter)
{
    // Cast void* back to your struct pointer (with safe defaults if null)
    const PollerConfig *cfg = (const PollerConfig *)parameter;
    const char *url = (cfg != nullptr && cfg->url != nullptr) ? cfg->url : LHM_URL;
    uint32_t pollIntervalMs = (cfg != nullptr && cfg->pollIntervalMs > 0) ? cfg->pollIntervalMs : 1000;
    uint32_t httpTimeoutMs = (cfg != nullptr && cfg->httpTimeoutMs > 0) ? cfg->httpTimeoutMs : 5000;
    const JsonDocument *cfgFilter = (cfg != nullptr && !cfg->filter.isNull()) ? &cfg->filter : nullptr;

    TickType_t xLastWakeTime = xTaskGetTickCount();
    JsonDocument doc;

    // 1. Define arrays in the exact order of display...
    const char* chipSensors[2][2] = {{ "/intelcpu/0/load/0", "/intelcpu/0/temperature/10" }, { "/gpu-nvidia/0/load/0", "/gpu-nvidia/0/temperature/0" }};
    ChipDetails polledChips[2];
    const char* drivePrefixes[4] = {"/nvme/2", "/ssd/0", "/nvme/1", "/ssd/3"};
    DriveDetails polledDrives[4];

    for (;;)
    {
        if (!wiFiIsConnected() || v_show_boot_page)
        {
            v_show_warning = true;
            vTaskDelay(pdMS_TO_TICKS(250));
            xLastWakeTime = xTaskGetTickCount(); // Prevent burst catch-up once Wi-Fi reconnects
            continue;
        }

        if(httpGetJson(url, doc, nullptr, httpTimeoutMs, nullptr, cfgFilter))
        {
            v_show_warning = false;

            const char* pcName = doc["Children"][0]["Text"] | "Unknown";
            if (strcmp(v_pc_name, pcName) != 0)
            {
                strlcpy(v_pc_name, pcName, sizeof(v_pc_name));
            }

            // 2. Loop and populate the temporary ChipDetails, and DriveDetails arrays...
            const char* tempString;
            for (int i = 0; i < 2; i++)
            {
                tempString = findSensorValue(doc, chipSensors[i][0]);
                polledChips[i].load = tempString != nullptr ? atof(tempString) : 0.0f;

                tempString = findSensorValue(doc, chipSensors[i][1]);
                polledChips[i].temp = tempString != nullptr ? atof(tempString) : 0.0f;
            }

            v_cpu_load = polledChips[0].load;
            v_gpu_load = polledChips[1].load;

            for (size_t i = 0; i < 4; i++)
            {
                const char* prefix = drivePrefixes[i];
                tempString = nullptr;

                // Drive Name
                tempString = findHardwareNameByPrefix(doc, prefix);
                strlcpy(polledDrives[i].name, tempString ? tempString : "N/A", sizeof(polledDrives[i].name));

                // Free Space (Note: set_drive_details will append " free" for you!)
                tempString = findSensorValue(doc, prefix, "Data", "Free Space");
                strlcpy(polledDrives[i].space, tempString ? tempString : "", sizeof(polledDrives[i].space));

                // Usage Percentage
                tempString = findSensorValue(doc, prefix, "Load", "Used Space");
                polledDrives[i].load = tempString ? atof(tempString) : 0.0f;
            }

            // 3. Commit all deatails to global LVGL state in one call
            set_monitoring_details(polledChips, polledDrives);            
        }
        else
        {
            Serial.println("httpsGetJson failed.");
            v_show_warning = true;
        }

        vTaskDelayUntil(&xLastWakeTime, pdMS_TO_TICKS(pollIntervalMs));
    }
}

void initialiseAhtSensor()
{
    strlcpy(v_boot_status, "Initialising AHT30 sensor.", sizeof(v_boot_status));

    for (int i = 0; i < 10; i++)
    {
        if (aht.begin())
        {
            v_aht20_started = true;
            break;
        }
    }

    if (v_aht20_started)
    {
        strlcpy(v_boot_status, "AHT30 sensor initialised.", sizeof(v_boot_status));
    }
    else
    {
        strlcpy(v_boot_status, "AHT30 sensor failed to initialise.", sizeof(v_boot_status));
    }
    strlcpy(v_boot_status_details, "", sizeof(v_boot_status));

    vTaskDelay(pdMS_TO_TICKS(2000));
}


















//// temporary toy function showing matrix-style falling characters for fun...
void updateMatrixRain(TFT_eSPI &tft, bool reset)
{
    static const int CHAR_W = 12; // Font 1 at textSize(2) = 12x16 px per character
    static const int CHAR_H = 16;
    static const int MAX_COLS = 30; // Covers up to 360px wide (fits both 240x320 and 320x240)
    static const uint32_t FRAME_MS = 45;

    static bool initialized = false;
    static uint32_t lastFrame = 0;
    static int cols = 0;
    static int rows = 0;
    static int dropY[MAX_COLS];
    static int speed[MAX_COLS];
    static int tickCount[MAX_COLS];

    if (reset)
    {
        initialized = false;
    }

    if (!initialized)
    {
        tft.fillScreen(TFT_BLACK);
        cols = tft.width() / CHAR_W;
        if (cols > MAX_COLS)
        {
            cols = MAX_COLS;
        }
        rows = tft.height() / CHAR_H;

        for (int c = 0; c < cols; c++)
        {
            dropY[c] = -random(0, rows);
            speed[c] = random(1, 4); // 1 = fast, 3 = slower
            tickCount[c] = 0;
        }
        initialized = true;
    }

    uint32_t now = millis();
    if (now - lastFrame < FRAME_MS)
    {
        return;
    }
    lastFrame = now;

    tft.setTextSize(2);
    tft.setTextDatum(TL_DATUM);

    for (int c = 0; c < cols; c++)
    {
        tickCount[c]++;
        if (tickCount[c] < speed[c])
        {
            continue;
        }
        tickCount[c] = 0;

        int x = c * CHAR_W;
        int headRow = dropY[c];

        // 1. Bright white/mint leading character
        if (headRow >= 0 && headRow < rows)
        {
            char headChar = (char)random(33, 127);
            tft.setTextColor(0xB7F6, TFT_BLACK); // Pale bright green-white
            tft.drawChar(headChar, x, headRow * CHAR_H, 1);
        }

        // 2. Dim previous head into bright green
        int trail1 = headRow - 1;
        if (trail1 >= 0 && trail1 < rows)
        {
            char midChar = (char)random(33, 127);
            tft.setTextColor(0x07E0, TFT_BLACK); // Bright Matrix green
            tft.drawChar(midChar, x, trail1 * CHAR_H, 1);
        }

        // 3. Fade older trail into dark green
        int trail4 = headRow - 4;
        if (trail4 >= 0 && trail4 < rows)
        {
            char dimChar = (char)random(33, 127);
            tft.setTextColor(0x0320, TFT_BLACK); // Dark green
            tft.drawChar(dimChar, x, trail4 * CHAR_H, 1);
        }

        // 4. Erase the tail end cleanly with a black rectangle
        int tailRow = headRow - 8;
        if (tailRow >= 0 && tailRow < rows)
        {
            tft.fillRect(x, tailRow * CHAR_H, CHAR_W, CHAR_H, TFT_BLACK);
        }

        dropY[c]++;

        // Reset column once the tail clears the bottom of the screen
        if (tailRow >= rows)
        {
            dropY[c] = -random(1, 8);
            speed[c] = random(1, 4);
        }
    }
}

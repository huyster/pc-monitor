#include <Arduino.h>
#include <TFT_eSPI.h>
#include <wifi_helper.h>
#include <ota_helper.h>
#include <tft_helper.h>
#include "ui/ui.h"
#include <ui/vars.h>
#include <ui/screens.h>

// Boot screen volatiles...
volatile bool v_show_boot_page = false;
static char v_boot_status[60] = "";
static char v_boot_status_details[32] = "";


// Display items...
static const uint32_t SCREEN_WIDTH  = 320;
static const uint32_t SCREEN_HEIGHT = 240;
TFT_eSPI tft = TFT_eSPI();


// LVGL items...
#define BUF_LINES     30
#define BUF_SIZE_BYTES (SCREEN_WIDTH * BUF_LINES * sizeof(lv_color_t))
static lv_color_t *buf1 = nullptr;
static lv_color_t *buf2 = nullptr;


// Variables here...
TaskHandle_t networkTaskHandle = NULL;


// Function prototypes... setup() & loop() always top!
void networkTask(void *parameter);

void my_disp_flush(lv_display_t *disp, const lv_area_t *area, uint8_t *px_map);
static uint32_t my_tick_get_cb(void);

void processOtaStatus(OtaStatusEnum status, int progress);
void processNetworkStatus(WifiStatusEnum status, const char *additionalInfo);

void updateMatrixRain(TFT_eSPI &tft, bool reset = false);


// Function implementations from here...
void setup()
{
    Serial.begin(115200);
    delay(500);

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
        networkTask,
        "Network_Task",
        4096,
        NULL,
        1,
        &networkTaskHandle,
        0
    );

    // runDiagnostics(tft);
}

void loop()
{
    static bool bootScreenInitialised = false;

    if (v_show_boot_page)
    {
        if (!bootScreenInitialised)
        {
            loadScreen(SCREEN_ID_BOOTING);
            lv_obj_invalidate(lv_screen_active());
            bootScreenInitialised = true;
        }

        set_var_boot_status_text(v_boot_status);
        set_var_status_details_text(v_boot_status_details);

        ui_tick();
        lv_timer_handler();
        delay(10);
    }
    else
    {
        if (bootScreenInitialised)
        {
            updateMatrixRain(tft, true); // Reset Matrix rain cleanly when leaving boot/OTA page
            bootScreenInitialised = false;
        }
        updateMatrixRain(tft);
    }
}


void networkTask(void *parameter)
{
    // Runs on Core 0 while Core 1 renders the LVGL boot screen
    setupWiFi(WIFI_SSID, WIFI_PASS, 15000, processNetworkStatus);
    setupOTA(OTA_HOST, OTA_PASS, processOtaStatus);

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
            v_show_boot_page = true;
            break;
        case WIFI_CONNECTED:
            strlcpy(v_boot_status, "WiFi Connected:", sizeof(v_boot_status));
            vTaskDelay(pdMS_TO_TICKS(2000));
            break;
        case WIFI_FAILED:
            strlcpy(v_boot_status, "WiFi Initial connection timed out.", sizeof(v_boot_status));
            vTaskDelay(pdMS_TO_TICKS(2000));
            v_show_boot_page = false;
            break;
        case NTP_SYNCING:
            strlcpy(v_boot_status, "NTP Syncing time", sizeof(v_boot_status));
            v_show_boot_page = true;
            break;
        case NTP_SYNCED:
            strlcpy(v_boot_status, "NTP Time synced:", sizeof(v_boot_status));
            vTaskDelay(pdMS_TO_TICKS(2000));
            v_show_boot_page = false;
            break;
        case NTP_FAILED:
            strlcpy(v_boot_status, "NTP Sync timed out.", sizeof(v_boot_status));
            vTaskDelay(pdMS_TO_TICKS(2000));
            v_show_boot_page = false;
            break;
        default:
            break;
    }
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

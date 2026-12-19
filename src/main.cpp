#include <Arduino.h>
#include <wifi_helper.h>
#include <ota_helper.h>

// Function prototypes... setup() & loop() always top!
void networkTask(void *parameter);

// Variables here...
TaskHandle_t networkTaskHandle = NULL;

// Function implementations from here...
void setup()
{
    Serial.begin(115200);
    delay(500);

    // Connect to wifi, and NTP update time...
    setupWiFi(WIFI_SSID, WIFI_PASS);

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
}

void loop()
{
    // Main application code runs cleanly on Core 1
}

void networkTask(void *parameter)
{
    setupOTA(OTA_HOST, OTA_PASS);

    for (;;)
    {
        handleWiFi();
        handleOTA();
        vTaskDelay(pdMS_TO_TICKS(10));
    }
}

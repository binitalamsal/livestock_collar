#include "PowerManager.h"

#include <Arduino.h>
#include "esp_sleep.h"


PowerManager::PowerManager()
{
}


void PowerManager::begin()
{
    /*
     * Power-management initialization.
     */
}


void PowerManager::enterDeepSleep(uint64_t sleepTimeSeconds)
{
    Serial.println();
    Serial.println("========================================");
    Serial.println("          POWER MANAGEMENT");
    Serial.println("========================================");

    Serial.print("Entering deep sleep for ");
    Serial.print(sleepTimeSeconds);
    Serial.println(" seconds.");

    Serial.println("ESP32 will wake automatically.");

    Serial.println("========================================");


    /*
     * Convert seconds to microseconds.
     */
    uint64_t sleepTimeMicroseconds =
        sleepTimeSeconds * 1000000ULL;


    /*
     * Configure timer wake-up.
     */
    esp_sleep_enable_timer_wakeup(
        sleepTimeMicroseconds
    );


    /*
     * Enter ESP32 deep sleep.
     */
    esp_deep_sleep_start();
}
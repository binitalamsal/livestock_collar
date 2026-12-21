#include "TransmissionManager.h"

#include <Arduino.h>


TransmissionManager::TransmissionManager()
{
}


void TransmissionManager::begin()
{
    /*
     * Initialize the random number generator.
     *
     * ESP32 hardware noise is used as the seed source.
     */
    randomSeed(analogRead(0));
}


uint32_t TransmissionManager::getRandomDelay()
{
    /*
     * Generate a random delay between
     * 1 and 10 seconds.
     *
     * This is only for initial testing.
     */
    uint32_t delayTime = random(1000, 10001);

    return delayTime;
}


void TransmissionManager::waitRandomDelay()
{
    uint32_t delayTime = getRandomDelay();

    Serial.println();
    Serial.println("---------- TRANSMISSION DELAY ----------");

    Serial.print("Random delay: ");
    Serial.print(delayTime);
    Serial.println(" ms");

    Serial.println("----------------------------------------");

    delay(delayTime);
}
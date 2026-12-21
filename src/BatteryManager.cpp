#include "BatteryManager.h"

BatteryManager::BatteryManager()
{
}

void BatteryManager::begin()
{
    /*
     * Battery ADC initialization will be added here
     * when the physical voltage-divider circuit is connected.
     */
}

BatteryData BatteryManager::readBattery()
{
    BatteryData data;

    /*
     * Simulated battery voltage sequence.
     *
     * These values are only for firmware testing.
     */
    static int batteryIndex = 0;

    const float simulatedVoltages[] = {
        4.15,
        4.05,
        3.95,
        3.80,
        3.60,
        3.45,
        3.35
    };

    const int numberOfLevels = 7;

    /*
     * Select the current simulated voltage.
     */
    data.voltage = simulatedVoltages[batteryIndex];

    /*
     * Convert voltage to a simulated battery percentage.
     *
     * 3.20 V -> 0%
     * 4.20 V -> 100%
     */
    float percentage =
        ((data.voltage - 3.20) / (4.20 - 3.20)) * 100.0;

    /*
     * Limit the result to 0-100%.
     */
    if (percentage > 100.0)
    {
        percentage = 100.0;
    }

    if (percentage < 0.0)
    {
        percentage = 0.0;
    }

    data.percentage = (uint8_t)percentage;

    /*
     * Low-battery threshold.
     */
    data.lowBattery = (data.percentage <= 20);

    /*
     * Move to the next simulated battery level.
     */
    batteryIndex++;

    if (batteryIndex >= numberOfLevels)
    {
        batteryIndex = 0;
    }

    return data;
}
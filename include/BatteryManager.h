#ifndef BATTERY_MANAGER_H
#define BATTERY_MANAGER_H

#include <stdint.h>

struct BatteryData
{
    float voltage;
    uint8_t percentage;
    bool lowBattery;
};

class BatteryManager
{
public:

    BatteryManager();

    void begin();

    BatteryData readBattery();
};

#endif
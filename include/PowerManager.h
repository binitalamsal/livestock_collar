#ifndef POWER_MANAGER_H
#define POWER_MANAGER_H

#include <stdint.h>

class PowerManager
{
public:

    PowerManager();

    void begin();

    void enterDeepSleep(uint64_t sleepTimeSeconds);
};

#endif
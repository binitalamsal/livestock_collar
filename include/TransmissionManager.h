#ifndef TRANSMISSION_MANAGER_H
#define TRANSMISSION_MANAGER_H

#include <stdint.h>

class TransmissionManager
{
public:

    TransmissionManager();

    void begin();

    uint32_t getRandomDelay();

    void waitRandomDelay();
};

#endif
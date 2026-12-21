#include "TamperManager.h"

TamperManager::TamperManager()
{
}

void TamperManager::begin()
{
    /*
     * Physical tamper GPIO initialization
     * will be added when the hardware is connected.
     */
}

TamperData TamperManager::checkTamper()
{
    TamperData data;

    /*
     * Simulate normal operation by default.
     */
    static int cycleCount = 0;

    /*
     * Simulate tamper detection every 8th cycle.
     */
    if (cycleCount == 7)
    {
        data.status = TAMPER_DETECTED;
        data.detected = true;

        cycleCount = 0;
    }
    else
    {
        data.status = TAMPER_NORMAL;
        data.detected = false;

        cycleCount++;
    }

    return data;
}
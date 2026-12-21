#ifndef TAMPER_MANAGER_H
#define TAMPER_MANAGER_H

#include <stdint.h>

enum TamperStatus
{
    TAMPER_NORMAL,
    TAMPER_DETECTED
};

struct TamperData
{
    TamperStatus status;
    bool detected;
};

class TamperManager
{
public:

    TamperManager();

    void begin();

    TamperData checkTamper();
};

#endif
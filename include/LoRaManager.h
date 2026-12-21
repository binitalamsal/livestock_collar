#ifndef LORA_MANAGER_H
#define LORA_MANAGER_H

#include <stdint.h>

#include "PacketManager.h"


enum LoRaStatus
{
    LORA_READY,
    LORA_NOT_INITIALIZED,
    LORA_SEND_FAILED
};


class LoRaManager
{
public:

    LoRaManager();

    void begin();

    LoRaStatus sendPacket(CollarPacket packet);

    void printStatus(LoRaStatus status);
};


#endif
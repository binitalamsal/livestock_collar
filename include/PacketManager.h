#ifndef PACKET_MANAGER_H
#define PACKET_MANAGER_H

#include <stdint.h>

#include "GPSManager.h"
#include "BatteryManager.h"
#include "TamperManager.h"


/*
 * Status flags
 *
 * Bit 0 = GPS valid
 * Bit 1 = GPS stale
 * Bit 2 = Low battery
 * Bit 3 = Tamper detected
 */
#define STATUS_GPS_VALID       0x01
#define STATUS_GPS_STALE       0x02
#define STATUS_LOW_BATTERY     0x04
#define STATUS_TAMPER          0x08


/*
 * Collar packet structure.
 */
struct CollarPacket
{
    uint8_t nodeId;

    float latitude;
    float longitude;

    uint8_t batteryPercentage;

    uint8_t tamperFlag;

    uint8_t statusFlags;

    uint16_t checksum;
};


class PacketManager
{
public:

    PacketManager();

    CollarPacket createPacket(
        uint8_t nodeId,
        GPSData gpsData,
        BatteryData batteryData,
        TamperData tamperData
    );

    uint16_t calculateChecksum(CollarPacket packet);

    void printPacket(CollarPacket packet);

    void testChecksum(CollarPacket packet);
};

#endif
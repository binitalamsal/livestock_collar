#include "PacketManager.h"

#include <Arduino.h>


PacketManager::PacketManager()
{
}


/*
 * Create a packet from the current
 * GPS, battery and tamper data.
 */
CollarPacket PacketManager::createPacket(
    uint8_t nodeId,
    GPSData gpsData,
    BatteryData batteryData,
    TamperData tamperData
)
{
    CollarPacket packet;

    packet.nodeId = nodeId;

    packet.latitude = gpsData.latitude;
    packet.longitude = gpsData.longitude;

    packet.batteryPercentage = batteryData.percentage;

    /*
     * Convert tamper state to 0/1.
     */
    if (tamperData.detected)
    {
        packet.tamperFlag = 1;
    }
    else
    {
        packet.tamperFlag = 0;
    }


    /*
     * Build status flags.
     */
    packet.statusFlags = 0;


    if (gpsData.status == GPS_VALID)
    {
        packet.statusFlags |= STATUS_GPS_VALID;
    }

    if (gpsData.status == GPS_STALE)
    {
        packet.statusFlags |= STATUS_GPS_STALE;
    }

    if (batteryData.lowBattery)
    {
        packet.statusFlags |= STATUS_LOW_BATTERY;
    }

    if (tamperData.detected)
    {
        packet.statusFlags |= STATUS_TAMPER;
    }


    /*
     * Calculate checksum after
     * all other fields have been filled.
     */
    packet.checksum = calculateChecksum(packet);

    return packet;
}


/*
 * Simple application-level checksum.
 */
uint16_t PacketManager::calculateChecksum(CollarPacket packet)
{
    uint16_t checksum = 0;


    checksum += packet.nodeId;

    checksum += (uint16_t)(packet.latitude * 10000);

    checksum += (uint16_t)(packet.longitude * 10000);

    checksum += packet.batteryPercentage;

    checksum += packet.tamperFlag;

    checksum += packet.statusFlags;


    return checksum;
}


/*
 * Print packet contents for testing.
 */
void PacketManager::printPacket(CollarPacket packet)
{
    Serial.println();
    Serial.println("========================================");
    Serial.println("          COLLAR PACKET");
    Serial.println("========================================");

    Serial.print("Node ID          : ");
    Serial.println(packet.nodeId);

    Serial.print("Latitude         : ");
    Serial.println(packet.latitude, 6);

    Serial.print("Longitude        : ");
    Serial.println(packet.longitude, 6);

    Serial.print("Battery          : ");
    Serial.print(packet.batteryPercentage);
    Serial.println(" %");

    Serial.print("Tamper Flag      : ");
    Serial.println(packet.tamperFlag);

    Serial.print("Status Flags     : 0x");
    Serial.println(packet.statusFlags, HEX);

    /*
     * Decode the individual status flags.
     */

    Serial.println();
    Serial.println("Status Details:");

    if (packet.statusFlags & STATUS_GPS_VALID)
    {
        Serial.println("  - GPS VALID");
    }

    if (packet.statusFlags & STATUS_GPS_STALE)
    {
        Serial.println("  - GPS STALE");
    }

    if (packet.statusFlags & STATUS_LOW_BATTERY)
    {
        Serial.println("  - LOW BATTERY");
    }

    if (packet.statusFlags & STATUS_TAMPER)
    {
        Serial.println("  - TAMPER DETECTED");
    }

    if (packet.statusFlags == 0)
    {
        Serial.println("  - No special status flags");
    }

    Serial.print("Checksum         : 0x");
    Serial.println(packet.checksum, HEX);

    Serial.println("========================================");
}

void PacketManager::testChecksum(CollarPacket packet)
{
    /*
     * Calculate the original checksum.
     */
    uint16_t originalChecksum = calculateChecksum(packet);

    Serial.println();
    Serial.println("---------- CHECKSUM TEST ----------");

    Serial.print("Original Checksum : 0x");
    Serial.println(originalChecksum, HEX);

    /*
     * Simulate packet corruption by
     * changing the battery percentage.
     */
    packet.batteryPercentage++;

    /*
     * Calculate checksum again.
     */
    uint16_t modifiedChecksum = calculateChecksum(packet);

    Serial.print("Modified Checksum : 0x");
    Serial.println(modifiedChecksum, HEX);

    /*
     * Compare the two checksums.
     */
    if (originalChecksum != modifiedChecksum)
    {
        Serial.println("Checksum Test    : PASSED");
        Serial.println("Packet change detected.");
    }
    else
    {
        Serial.println("Checksum Test    : FAILED");
        Serial.println("Packet change was not detected.");
    }

    Serial.println("-----------------------------------");
}
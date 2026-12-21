#include "LoRaManager.h"

#include <Arduino.h>


LoRaManager::LoRaManager()
{
}


void LoRaManager::begin()
{
    /*
     * Physical SX1278 initialization will be added
     * when the LoRa module is connected.
     */

    Serial.println("LoRa Manager initialized.");
}


LoRaStatus LoRaManager::sendPacket(CollarPacket packet)
{
    /*
     * Simulate LoRa transmission.
     *
     * For now, we assume transmission succeeds.
     */

    Serial.println();
    Serial.println("========================================");
    Serial.println("           LoRa TRANSMISSION");
    Serial.println("========================================");

    Serial.println("Simulating SX1278 transmission...");

    Serial.print("Node ID     : ");
    Serial.println(packet.nodeId);

    Serial.print("Latitude    : ");
    Serial.println(packet.latitude, 6);

    Serial.print("Longitude   : ");
    Serial.println(packet.longitude, 6);

    Serial.print("Battery     : ");
    Serial.print(packet.batteryPercentage);
    Serial.println(" %");

    Serial.print("Tamper      : ");
    Serial.println(packet.tamperFlag);

    Serial.print("Status      : 0x");
    Serial.println(packet.statusFlags, HEX);

    Serial.print("Checksum    : 0x");
    Serial.println(packet.checksum, HEX);

    Serial.println("Transmission: SUCCESS");

    Serial.println("========================================");

    return LORA_READY;
}


void LoRaManager::printStatus(LoRaStatus status)
{
    Serial.print("LoRa Status: ");

    switch (status)
    {
        case LORA_READY:

            Serial.println("READY");

            break;


        case LORA_NOT_INITIALIZED:

            Serial.println("NOT INITIALIZED");

            break;


        case LORA_SEND_FAILED:

            Serial.println("SEND FAILED");

            break;
    }
}
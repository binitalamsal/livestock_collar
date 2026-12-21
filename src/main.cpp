#include <Arduino.h>

#include "GPSManager.h"
#include "BatteryManager.h"
#include "TamperManager.h"
#include "PacketManager.h"
#include "LoRaManager.h"
#include "TransmissionManager.h"
#include "PowerManager.h"


/*
 * ========================================
 * MODULE OBJECTS
 * ========================================
 */

GPSManager gps;
BatteryManager battery;
TamperManager tamper;
PacketManager packetManager;
LoRaManager lora;
TransmissionManager transmission;
PowerManager power;


/*
 * Collar node ID.
 */
const uint8_t NODE_ID = 3;


/*
 * ========================================
 * SLEEP CONFIGURATION
 * ========================================
 *
 * Temporary test value.
 *
 * The final sleep interval will be
 * determined from the project's power
 * budget and required transmission interval.
 */

const uint64_t SLEEP_TIME_SECONDS = 60;


/*
 * ========================================
 * SETUP
 * ========================================
 */

void setup()
{
    /*
     * Start Serial communication.
     */
    Serial.begin(115200);

    delay(1000);


    /*
     * Startup message.
     */
    Serial.println();
    Serial.println("========================================");
    Serial.println("       LIVESTOCK COLLAR ESP32");
    Serial.println("========================================");

    Serial.println();
    Serial.println("Starting collar operating cycle...");


    /*
     * Initialize all modules.
     */
    gps.begin();
    battery.begin();
    tamper.begin();
    lora.begin();
    transmission.begin();
    power.begin();


    Serial.println();
    Serial.println("All modules initialized.");

    Serial.println("GPS Manager           : READY");
    Serial.println("Battery Manager       : READY");
    Serial.println("Tamper Manager        : READY");
    Serial.println("LoRa Manager          : READY");
    Serial.println("Transmission Manager  : READY");
    Serial.println("Power Manager         : READY");

    Serial.println();
}


/*
 * ========================================
 * MAIN COLLAR CYCLE
 * ========================================
 */

void loop()
{
    /*
     * ========================================
     * 1. GPS ACQUISITION
     * ========================================
     */

    Serial.println("========================================");
    Serial.println("1. GPS ACQUISITION");
    Serial.println("========================================");

    GPSData location = gps.getLocation();


    switch (location.status)
    {
        case GPS_VALID:

            Serial.println("GPS Status   : VALID");

            Serial.print("Latitude     : ");
            Serial.println(location.latitude, 6);

            Serial.print("Longitude    : ");
            Serial.println(location.longitude, 6);

            Serial.println("Location Type: CURRENT");

            break;


        case GPS_STALE:

            Serial.println("GPS Status   : STALE");

            Serial.println("Using last valid location.");

            Serial.print("Latitude     : ");
            Serial.println(location.latitude, 6);

            Serial.print("Longitude    : ");
            Serial.println(location.longitude, 6);

            break;


        case GPS_UNAVAILABLE:

            Serial.println("GPS Status   : UNAVAILABLE");

            Serial.println("No valid GPS location available.");

            break;
    }


    /*
     * ========================================
     * 2. BATTERY READING
     * ========================================
     */

    Serial.println();
    Serial.println("========================================");
    Serial.println("2. BATTERY READING");
    Serial.println("========================================");

    BatteryData batteryData = battery.readBattery();

    Serial.print("Voltage       : ");
    Serial.print(batteryData.voltage, 2);
    Serial.println(" V");

    Serial.print("Battery       : ");
    Serial.print(batteryData.percentage);
    Serial.println(" %");


    if (batteryData.lowBattery)
    {
        Serial.println("Battery State : LOW");
    }
    else
    {
        Serial.println("Battery State : NORMAL");
    }


    /*
     * ========================================
     * 3. TAMPER CHECK
     * ========================================
     */

    Serial.println();
    Serial.println("========================================");
    Serial.println("3. TAMPER CHECK");
    Serial.println("========================================");

    TamperData tamperData = tamper.checkTamper();


    if (tamperData.detected)
    {
        Serial.println("Tamper Status : DETECTED");
    }
    else
    {
        Serial.println("Tamper Status : NORMAL");
    }


    /*
     * ========================================
     * 4. CREATE PACKET
     * ========================================
     */

    Serial.println();
    Serial.println("========================================");
    Serial.println("4. PACKET CREATION");
    Serial.println("========================================");

    CollarPacket packet = packetManager.createPacket(
        NODE_ID,
        location,
        batteryData,
        tamperData
    );

    packetManager.printPacket(packet);


    /*
     * ========================================
     * 5. CHECKSUM VERIFICATION
     * ========================================
     */

    Serial.println();
    Serial.println("========================================");
    Serial.println("5. CHECKSUM TEST");
    Serial.println("========================================");

    packetManager.testChecksum(packet);


    /*
     * ========================================
     * 6. RANDOMIZED TRANSMISSION DELAY
     * ========================================
     */

    Serial.println();
    Serial.println("========================================");
    Serial.println("6. RANDOMIZED TRANSMISSION DELAY");
    Serial.println("========================================");

    transmission.waitRandomDelay();


    /*
     * ========================================
     * 7. LORA TRANSMISSION
     * ========================================
     */

    Serial.println();
    Serial.println("========================================");
    Serial.println("7. LORA TRANSMISSION");
    Serial.println("========================================");

    LoRaStatus loraStatus = lora.sendPacket(packet);

    lora.printStatus(loraStatus);


    /*
     * ========================================
     * 8. DEEP SLEEP
     * ========================================
     */

    Serial.println();
    Serial.println("========================================");
    Serial.println("8. POWER MANAGEMENT");
    Serial.println("========================================");

    Serial.println("Transmission cycle complete.");

    Serial.println("Preparing for deep sleep...");

    delay(1000);


    /*
     * Enter deep sleep.
     *
     * ESP32 will wake automatically after
     * SLEEP_TIME_SECONDS.
     */

    power.enterDeepSleep(SLEEP_TIME_SECONDS);
}
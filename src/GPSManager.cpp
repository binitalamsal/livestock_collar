#include "GPSManager.h"

GPSManager::GPSManager()
{
    lastValidLatitude = 0.0;
    lastValidLongitude = 0.0;
    hasLastValidLocation = false;
}

void GPSManager::begin()
{
    // GPS initialization will be added here
    // when the real NEO-6M is connected.
}

GPSData GPSManager::getLocation()
{
    GPSData data;

    static int positionIndex = 0;
    static int cycleCount = 0;

    /*
     * Simulated movement coordinates.
     */
    const float latitudes[] = {
        27.7172,
        27.7175,
        27.7180,
        27.7185,
        27.7190
    };

    const float longitudes[] = {
        85.3240,
        85.3242,
        85.3245,
        85.3248,
        85.3250
    };

    const int numberOfPositions = 5;

    /*
     * Simulate GPS failure every 6th cycle.
     */
    if (cycleCount == 5)
    {
        data.status = GPS_STALE;

        if (hasLastValidLocation)
        {
            data.latitude = lastValidLatitude;
            data.longitude = lastValidLongitude;
        }
        else
        {
            data.latitude = 0.0;
            data.longitude = 0.0;

            data.status = GPS_UNAVAILABLE;
        }

        cycleCount = 0;

        return data;
    }

    /*
     * Simulated valid GPS location.
     */
    data.latitude = latitudes[positionIndex];
    data.longitude = longitudes[positionIndex];

    data.status = GPS_VALID;

    /*
     * Store this location as the last valid location.
     */
    lastValidLatitude = data.latitude;
    lastValidLongitude = data.longitude;

    hasLastValidLocation = true;

    /*
     * Move to the next simulated position.
     */
    positionIndex++;

    if (positionIndex >= numberOfPositions)
    {
        positionIndex = 0;
    }

    cycleCount++;

    return data;
}
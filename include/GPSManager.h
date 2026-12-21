#ifndef GPS_MANAGER_H
#define GPS_MANAGER_H

enum GPSStatus
{
    GPS_VALID,
    GPS_STALE,
    GPS_UNAVAILABLE
};

struct GPSData
{
    float latitude;
    float longitude;
    GPSStatus status;
};

class GPSManager
{
public:

    GPSManager();

    void begin();

    GPSData getLocation();

private:

    float lastValidLatitude;
    float lastValidLongitude;
    bool hasLastValidLocation;
};

#endif
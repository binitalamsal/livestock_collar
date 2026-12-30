# Livestock Collar: Project Documentation

Status as of 30 December 2026, based on commit `52fdd4d` (`geo_map_phase_1`).

## Contents

1. [Overview](#1-overview)
2. [Current status](#2-current-status)
3. [System architecture](#3-system-architecture)
4. [Repository structure](#4-repository-structure)
5. [Setup and running](#5-setup-and-running)
6. [Collar firmware](#6-collar-firmware)
7. [Packet format](#7-packet-format)
8. [Backend](#8-backend)
9. [Dashboard](#9-dashboard)
10. [Configuration reference](#10-configuration-reference)
11. [Testing](#11-testing)
12. [Known issues](#12-known-issues)
13. [Remaining work](#13-remaining-work)
14. [Glossary](#14-glossary)

## 1. Overview

The project is a GPS tracking system for livestock. Each animal wears an ESP32 collar that
reads its location, battery level and tamper state, then sends them by LoRa radio. A gateway
receives the radio packets and passes them over USB to a computer, where a web dashboard shows
the animals on a satellite map.

The repository holds three parts:

| Part | Technology | Location |
|---|---|---|
| Collar firmware | C++, Arduino framework, PlatformIO, ESP32 | `src/`, `include/` |
| Backend | Python, Flask, pyserial | `backend/` |
| Dashboard | HTML, CSS, JavaScript, Leaflet 1.9.4 | `dashboard/` |

A fourth part, the **gateway firmware**, is needed to connect them but is not in this repository.

## 2. Current status

This is an early prototype. The firmware structure and full operating cycle are in place, but
every sensor and the radio are simulated. The three parts are not yet connected to each other.

| Component | State | Detail |
|---|---|---|
| Firmware cycle and module structure | Working | Compiles; runs each step in order |
| GPS (NEO-6M) | Simulated | Fixed list of five coordinates |
| Battery | Simulated | Fixed list of seven voltages |
| Tamper detection | Simulated | Counter-based, no GPIO input |
| Packet creation and checksum | Working | Uses the simulated readings |
| LoRa (SX1278) | Simulated | Prints the packet; always reports success |
| Random transmission delay | Working | 1 to 10 seconds |
| Deep sleep | Implemented | Real ESP32 timer wake-up, 60-second test value |
| Gateway firmware | Not in repository | Backend expects it on a serial port |
| Backend serial reader and API | Working | Checked with a fake serial port, not a real gateway |
| Dashboard map | Static | Hardcoded test animals; does not call the API |
| Grazing boundary | Display only | Example polygon; no geofence check |
| Alerts | Not implemented | Dashboard always shows 0 |

## 3. System architecture

```mermaid
flowchart LR
    subgraph Collar["Collar (ESP32)"]
        S["GPS, battery, tamper<br/>(simulated)"] --> P[Packet + checksum]
        P --> L["LoRa send<br/>(simulated)"]
    end
    L -. "LoRa: not implemented" .-> G["Gateway<br/>(not in repository)"]
    G -. "USB serial, JSON lines" .-> B["Backend<br/>Flask"]
    B -. "GET /api/animals:<br/>not called yet" .-> D["Dashboard<br/>Leaflet map"]
    B -- "serves the page" --> D
```

Dotted lines are planned links that do not carry data yet.

The intended data flow is:

1. The collar wakes, takes readings and builds a packet.
2. It waits a random time so that collars are less likely to transmit together.
3. It sends the packet by LoRa and goes into deep sleep.
4. The gateway receives the packet and writes it to USB serial as one line of JSON.
5. The backend reads the line and stores the latest position of that node in memory.
6. The dashboard requests the positions and draws them on the map.

## 4. Repository structure

```text
livestock_collar/
├── platformio.ini              Board, framework and library settings
├── README.md                   Short introduction and quick start
├── docs/
│   └── PROJECT_DOCUMENTATION.md
├── include/                    Firmware headers: classes, structs, enums
│   ├── GPSManager.h
│   ├── BatteryManager.h
│   ├── TamperManager.h
│   ├── PacketManager.h
│   ├── LoRaManager.h
│   ├── TransmissionManager.h
│   └── PowerManager.h
├── src/                        Firmware implementation
│   ├── main.cpp                Setup and the operating cycle
│   └── *Manager.cpp            One file per header above
├── backend/
│   └── app.py                  Serial reader, API and dashboard server
├── dashboard/
│   ├── index.html              Page layout
│   ├── script.js               Map, markers and boundary
│   └── style.css               Styling
├── lib/, test/                 PlatformIO placeholders (README only)
└── .vscode/extensions.json     Recommended editor extensions
```

`.pio/` holds build output and downloaded libraries. Git ignores it.

## 5. Setup and running

### Requirements

- An ESP32 DOIT DevKit V1 board and a USB data cable (firmware only)
- VS Code with the PlatformIO IDE extension, or PlatformIO Core
- Python 3 with Flask and pyserial (the backend was checked on Python 3.11.9, Flask 3.1.3 and pyserial 3.5)
- Internet access for the dashboard, which loads Leaflet and map tiles online

No sensors or radio are needed at this stage because they are simulated.

### Firmware

Run these from the project root. In VS Code, the PlatformIO toolbar has matching Build, Upload
and Monitor buttons.

```powershell
pio run
```

```powershell
pio run --target upload
```

```powershell
pio device monitor --baud 115200
```

If `pio` is not recognised, use the PlatformIO terminal in VS Code. Always pass the baud rate
to the monitor, because `platformio.ini` does not set `monitor_speed`.

### Backend and dashboard

1. Install the dependencies. The project has no `requirements.txt` yet.

   ```powershell
   python -m pip install flask pyserial
   ```

2. Set `SERIAL_PORT` in `backend/app.py` to the gateway's port. The default is `COM3`.

3. Start the server.

   ```powershell
   python backend/app.py
   ```

4. Open <http://127.0.0.1:5000>.

Without a gateway, the backend prints a connection error and retries every 3 seconds. The
dashboard still opens. Close any serial monitor using the same port, since only one program
can hold it.

Do not point the backend at a collar. The collar prints readable text, not the JSON the backend
expects.

## 6. Collar firmware

### Operating cycle

`setup()` starts serial at 115200 baud, waits 1 second and calls `begin()` on six modules
(`PacketManager` has none). `loop()` then runs once and ends in deep sleep:

| Step | Action | Module |
|---|---|---|
| 1 | Get location | `GPSManager` |
| 2 | Read battery | `BatteryManager` |
| 3 | Check tamper state | `TamperManager` |
| 4 | Build and print the packet | `PacketManager` |
| 5 | Run the checksum self-test | `PacketManager` |
| 6 | Wait a random 1 to 10 seconds | `TransmissionManager` |
| 7 | Send the packet (simulated) | `LoRaManager` |
| 8 | Wait 1 second, then deep sleep for 60 seconds | `PowerManager` |

Deep sleep restarts the ESP32 on wake, so `setup()` runs again and `loop()` never repeats
within one boot. The fixed and random delays keep the collar awake for about 3 to 12 seconds per
cycle, so transmissions are planned roughly every 63 to 72 seconds.

### GPSManager

| Item | Description |
|---|---|
| `getLocation()` | Returns `GPSData`: `latitude`, `longitude`, `status` |
| `GPS_VALID` | A current position |
| `GPS_STALE` | No current fix; the last valid position is returned |
| `GPS_UNAVAILABLE` | No current fix and no earlier position; coordinates are 0, 0 |

The simulation steps through five points near 27.717, 85.324, and gives a stale reading on every
sixth call:

| Index | Latitude | Longitude |
|---|---|---|
| 0 | 27.7172 | 85.3240 |
| 1 | 27.7175 | 85.3242 |
| 2 | 27.7180 | 85.3245 |
| 3 | 27.7185 | 85.3248 |
| 4 | 27.7190 | 85.3250 |

### BatteryManager

`readBattery()` returns `BatteryData`: `voltage`, `percentage`, `lowBattery`.

```text
percentage = (voltage - 3.20) / (4.20 - 3.20) × 100, limited to 0–100, decimals dropped
lowBattery = percentage <= 20
```

| Simulated voltage | Percentage | Low battery |
|---|---|---|
| 4.15 V | 95 | No |
| 4.05 V | 85 | No |
| 3.95 V | 75 | No |
| 3.80 V | 59 | No |
| 3.60 V | 39 | No |
| 3.45 V | 25 | No |
| 3.35 V | 14 | Yes |

Some values are 1 lower than expected (59, not 60) because of floating-point rounding. The
straight-line formula is also only an approximation of how a lithium cell discharges.

### TamperManager

`checkTamper()` returns `TamperData`: `status` (`TAMPER_NORMAL` or `TAMPER_DETECTED`) and
`detected`. The simulation reports tampering on every eighth call.

### PacketManager

| Method | Purpose |
|---|---|
| `createPacket()` | Combines the node ID and readings, sets the flags and adds the checksum |
| `calculateChecksum()` | Returns the 16-bit checksum |
| `printPacket()` | Prints every field and decodes the flags |
| `testChecksum()` | Changes the battery value in a copy and confirms the checksum changes |

See [Packet format](#7-packet-format).

### LoRaManager

`sendPacket()` prints the packet and always returns `LORA_READY`. The other results,
`LORA_NOT_INITIALIZED` and `LORA_SEND_FAILED`, are defined but never returned, and `main.cpp`
does not retry on failure. The `sandeepmistry/LoRa` library is installed but not used yet.

### TransmissionManager

`begin()` seeds the random generator with `analogRead(0)`. `getRandomDelay()` returns 1,000 to
10,000 ms, and `waitRandomDelay()` prints that delay and waits.

### PowerManager

`enterDeepSleep(seconds)` sets the timer wake-up and starts deep sleep. There is no tamper
wake-up, so a real tamper event during sleep would not be noticed until the next cycle.

### Pins and wiring

No sensor or radio pins are assigned in the code. The only hardware pin read is GPIO 0, used for
the random seed. Wiring for the NEO-6M, SX1278, battery voltage divider and tamper switch still
has to be decided and recorded here.

## 7. Packet format

`CollarPacket` is defined in `include/PacketManager.h`:

| Field | Type | Meaning |
|---|---|---|
| `nodeId` | `uint8_t` | Collar ID, currently 3 |
| `latitude` | `float` | Degrees |
| `longitude` | `float` | Degrees |
| `batteryPercentage` | `uint8_t` | 0 to 100 |
| `tamperFlag` | `uint8_t` | 1 if tampering was detected |
| `statusFlags` | `uint8_t` | See below |
| `checksum` | `uint16_t` | Sum of the other fields |

The fields total 14 bytes, but the compiler's padding makes the struct 20 bytes in memory. The
over-the-air layout is not defined yet. The packet has no timestamp or sequence number.

### Status flags

| Bit | Value | Constant | Meaning |
|---|---|---|---|
| 0 | `0x01` | `STATUS_GPS_VALID` | Current GPS position |
| 1 | `0x02` | `STATUS_GPS_STALE` | Last known position |
| 2 | `0x04` | `STATUS_LOW_BATTERY` | Battery at 20% or below |
| 3 | `0x08` | `STATUS_TAMPER` | Tampering detected |

If bits 0 and 1 are both clear, GPS is unavailable and the coordinates should be ignored. For
example, `0x0D` means valid GPS, low battery and tampering.

### Checksum

The checksum is the 16-bit sum of the node ID, latitude × 10,000, longitude × 10,000, battery,
tamper flag and status flags. Overflow wraps around.

The first simulated packet (node 3, 27.7172, 85.3240, 95%, no tamper, flags `0x01`) should give
`0x400F`. This was calculated from the code, not read from a board.

## 8. Backend

`backend/app.py` does two jobs: a background thread reads the gateway's serial port, and Flask
serves the dashboard and API on `127.0.0.1:5000`. That address is reachable only from the same
computer.

### Gateway input

The gateway must send one JSON object per line, in UTF-8, at 115200 baud:

```json
{"node_id": 3, "latitude": 27.7172, "longitude": 85.3240, "gps_valid": true}
```

| Field | Required | Handling |
|---|---|---|
| `node_id` | Yes | Stored as text |
| `latitude` | Yes | Must be -90 to 90 |
| `longitude` | Yes | Must be -180 to 180 |
| `gps_valid` | No | Assumed `true`; if `false`, the reading is skipped |

- Text that is not JSON, or JSON objects missing a required field, are printed and ignored.
- Out-of-range positions are skipped silently.
- Other fields, including battery and tamper, are dropped.
- The backend does not check the collar's checksum, so the gateway must.

### Routes

| Route | Returns |
|---|---|
| `GET /` | The dashboard page |
| `GET /script.js`, `GET /style.css` | Dashboard files |
| `GET /api/animals` | Latest position of each node, or `[]` if none |

Example response from `/api/animals`:

```json
[
  {
    "node_id": "3",
    "latitude": 27.7172,
    "longitude": 85.324,
    "gps_valid": true,
    "last_update": 1798620477.23
  }
]
```

`last_update` is the time the backend received the reading, in Unix seconds. It is not the time
of the GPS fix.

Data is kept in memory only. Restarting the backend clears it, and there is no location history.

## 9. Dashboard

The page has a header, a side panel and a full-height satellite map (Esri World Imagery).
The map opens at 27.7000, 85.3200, zoom 16.

Everything shown is test data written into the files:

| Element | Current content | Source |
|---|---|---|
| Total Animals | 3 | `index.html` |
| GPS Online | 3 | `index.html` |
| Active Alerts | 0 | `index.html` |
| Animal list and markers | Node 01, Node 02, Node 03, marked as test data | `script.js` |
| Grazing area | Example four-corner green polygon | `script.js` |

| Test node | Latitude | Longitude |
|---|---|---|
| Node 01 | 27.7005 | 85.3205 |
| Node 02 | 27.7010 | 85.3220 |
| Node 03 | 27.6990 | 85.3190 |

Clicking a marker or the polygon opens a label. These nodes are unrelated to the firmware's
simulated coordinates. The page never requests `/api/animals`, so it will not show live data
even when the backend has some.

## 10. Configuration reference

| Setting | Current value | Location |
|---|---|---|
| Collar ID | `NODE_ID = 3` | `src/main.cpp` |
| Sleep time | `SLEEP_TIME_SECONDS = 60` (test value) | `src/main.cpp` |
| Collar serial speed | 115200 | `src/main.cpp` |
| Random delay | 1,000 to 10,000 ms | `src/TransmissionManager.cpp` |
| Low-battery limit | 20% | `src/BatteryManager.cpp` |
| Battery range | 3.20 V to 4.20 V | `src/BatteryManager.cpp` |
| Board | `esp32doit-devkit-v1` | `platformio.ini` |
| Gateway port | `COM3` | `backend/app.py` |
| Gateway speed | 115200 | `backend/app.py` |
| Web address | `127.0.0.1:5000` | `backend/app.py` |
| Map start position, animals, boundary | Test coordinates | `dashboard/script.js` |

Each collar needs its own `NODE_ID`, set before its firmware is uploaded.

## 11. Testing

The project has no automated tests. These checks were made while writing this document:

| Check | Result |
|---|---|
| Firmware build | Passed with ESP32 platform 9.0.0 and LoRa 0.8.0; 7.2% RAM, 23.4% flash |
| Backend routes | All returned 200 |
| Backend with valid, malformed and out-of-range input | Valid reading stored; the others ignored |
| Backend with a bare number as input | Failed: the reader thread stopped (issue 2 below) |
| Dashboard in a browser | Map, markers, boundary and side panel displayed with no console errors |

Nothing was tested on a physical collar, radio or gateway.

The firmware's own checksum test runs every cycle. It only proves that changing the battery value
by one changes the sum, so it is not a full test of error detection.

## 12. Known issues

### High priority

1. **The simulation restarts on every wake.** The GPS, battery and tamper counters are in normal
   RAM, which deep sleep clears. A sleeping collar should therefore always report the first
   position, 95% battery and no tampering. The stale GPS, low battery and tamper cases are never
   reached. The same applies to the last valid GPS position, so a real stale fix could not work
   across sleep. Storing these values with `RTC_DATA_ATTR` would keep them.
2. **Some input stops the backend reader.** Valid JSON that is not an object (such as `123`), or a
   `null` coordinate, raises a `TypeError` that is not caught. The thread ends while the website
   keeps running with old data. Catching `TypeError` alongside the existing errors fixes it.
3. **The dashboard is not connected to the API.** See [Dashboard](#9-dashboard).
4. **There is no gateway firmware here**, so no path exists from a collar to the backend.

### Medium priority

5. **The checksum is weak.** Errors that cancel out are missed, such as swapped latitude and
   longitude. Position changes smaller than 0.0001° (about 11 m) may also be missed. Converting
   the scaled coordinates straight to `uint16_t` goes out of range, which C++ leaves undefined. A
   CRC-16 over fixed-size integer fields would be safer.
6. **Battery, tamper and stale status stop at the backend.** It does not store them, so the
   dashboard could not show them.
7. **Old positions never expire.** A silent collar stays in the API with `gps_valid: true`.
8. **The random seed may be poor.** `analogRead(0)` reads GPIO 0, the board's boot button pin,
   which is normally held high. Collars could pick similar delays. `esp_random()` is a better
   source.

### Low priority

9. Library and platform versions are not pinned in `platformio.ini`, so builds may change over time.
10. There is no `requirements.txt`, and `__pycache__/` is not in `.gitignore`.
11. The serial port is hardcoded in `backend/app.py`.

## 13. Remaining work

This is a suggested order based on the gaps above, not an agreed schedule.

1. **Fix the prototype.** Keep state across deep sleep, and catch the backend `TypeError`.
2. **Connect the dashboard.** Load `/api/animals` regularly, and update the markers, list and counts.
3. **Add the hardware.** Choose pins, then replace the simulated GPS, battery, tamper and LoRa code.
4. **Build the gateway.** Define the over-the-air format, check it on arrival and output JSON.
5. **Send full status.** Pass battery, tamper and stale GPS through to the dashboard.
6. **Add geofencing and alerts.** Use a real grazing boundary, and alert on exit, tamper, low battery
   and silent collars.
7. **Prepare for field use.** Set the sleep time from a power budget, add location history and
   automated tests, and test range and battery life.

Decisions still open: sleep interval, pin assignments, LoRa frequency and settings (which must
follow local radio rules), number of collars, and where the backend will run.

## 14. Glossary

| Term | Meaning |
|---|---|
| Backend | The Python program that stores readings and serves the website |
| Checksum | A number used to detect changed or damaged data |
| Deep sleep | A low-power ESP32 state; the program restarts on wake |
| ESP32 | The microcontroller in the collar |
| Gateway | The device that receives LoRa packets and passes them to the computer |
| Geofence | A virtual boundary that triggers an alert when crossed |
| LoRa | Long-range, low-power radio |
| NEO-6M | The planned GPS module |
| Node | One collar |
| SX1278 | The planned LoRa radio chip |
| Stale | An older GPS position used when there is no current fix |

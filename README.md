# Livestock Collar

A GPS tracking system for livestock: ESP32 collars, a Python backend and a web map.

**Status: early prototype.** The collar's GPS, battery, tamper and LoRa functions are simulated,
the gateway firmware is not in this repository, and the dashboard shows test data only.

## Quick start

Build the collar firmware with [PlatformIO](https://platformio.org/):

```powershell
pio run
```

Install the backend's dependencies:

```powershell
python -m pip install flask pyserial
```

Start the backend, then open <http://127.0.0.1:5000>:

```powershell
python backend/app.py
```

## Documentation

See [docs/PROJECT_DOCUMENTATION.md](docs/PROJECT_DOCUMENTATION.md) for the architecture, setup,
module and API reference, packet format, known issues and remaining work.

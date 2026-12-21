
from flask import Flask, jsonify, send_from_directory
import serial
import threading
import json
import time

# Dashboard folder
app = Flask(
    __name__,
    static_folder="../dashboard",
    static_url_path=""
)

# CHANGE THIS to your gateway's serial port
SERIAL_PORT = "COM3"

# Must match Serial.begin() in your gateway firmware
BAUD_RATE = 115200

# Stores the latest location received from each animal
animals = {}


def read_gateway():
    while True:
        try:
            print("Connecting to ESP32 gateway...")

            with serial.Serial(
                SERIAL_PORT,
                BAUD_RATE,
                timeout=1
            ) as esp:

                print("Gateway connected!")

                while True:
                    line = esp.readline().decode(
                        "utf-8",
                        errors="ignore"
                    ).strip()

                    if not line:
                        continue

                    try:
                        data = json.loads(line)

                        node_id = str(data["node_id"])
                        latitude = float(data["latitude"])
                        longitude = float(data["longitude"])

                        if data.get("gps_valid", True):
                            if -90 <= latitude <= 90 and -180 <= longitude <= 180:
                                animals[node_id] = {
                                    "node_id": node_id,
                                    "latitude": latitude,
                                    "longitude": longitude,
                                    "gps_valid": True,
                                    "last_update": time.time()
                                }

                                print("Location updated:", animals[node_id])

                    except (ValueError, KeyError, json.JSONDecodeError):
                        print("Ignored invalid data:", line)

        except serial.SerialException as error:
            print("Serial connection error:", error)
            print("Retrying in 3 seconds...")
            time.sleep(3)


@app.route("/")
def home():
    return send_from_directory("../dashboard", "index.html")


@app.route("/api/animals")
def get_animals():
    return jsonify(list(animals.values()))


if __name__ == "__main__":
    threading.Thread(
        target=read_gateway,
        daemon=True
    ).start()

    app.run(
        host="127.0.0.1",
        port=5000,
        debug=False
    )

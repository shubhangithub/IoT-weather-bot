# IoT Weather Bot

An Arduino-based IoT temperature & humidity monitor that lets the user set their own "comfort range" via a potentiometer, gives live visual + audible feedback through RGB LEDs, a buzzer, and a servo-driven fan, and streams readings to the cloud via ThingSpeak over Wi-Fi.

Originally built as a university IoT project in 2021. This repo preserves the **final working code** plus the **full evolution** through 7 iterations, so you can trace how each feature came together.

---

## Features

- **Live temperature & humidity** read from a DHT11 sensor
- **User-settable comfort range** via a potentiometer (mapped to 10–40 °C, +10 °C window)
- **Tri-color status feedback** via RGB LEDs:
  - Blue + buzzer  →  too cold
  - Green          →  within range
  - Red + buzzer + servo "fan"  →  too hot
- **Cloud logging** to [ThingSpeak](https://thingspeak.com/) over an ESP8266 Wi-Fi module using AT commands
- **Rate-aware uploads** — sends data once every 7 loop iterations to respect ThingSpeak's 15-second ingest limit
- Serial Monitor output for live debugging

---

## Hardware

| Component        | Purpose                                  |
| ---------------- | ---------------------------------------- |
| Arduino Uno      | Main controller                          |
| ESP8266          | Wi-Fi connectivity (AT firmware)         |
| DHT11            | Temperature & humidity sensor            |
| RGB LEDs (R/G/B) | Status indicator                         |
| Buzzer           | Audible alert when out of range          |
| Servo motor      | Spins like a fan when temperature is high|
| Potentiometer    | User-settable comfort range              |

Circuit diagram is in `temperature_presentation.pdf`.

---

## Repository Layout

```
.
├── temperature_final_code/
│   └── temperature_final_code.ino    # The final, working sketch
├── previous_code_versions/
│   ├── temp1/ … temp6/               # Iterative builds (see Code Evolution)
├── temperature_text.txt              # Design notes & per-step explanation
├── temperature_presentation.pdf      # Slides + circuit diagram
└── README.md
```

---

## Setup

1. **Wire the circuit** as shown in `temperature_presentation.pdf`. Default pin map:
   - Red LED → pin 7, Green → pin 6, Blue → pin 5
   - Buzzer → pin 10, Servo → pin 9
   - DHT11 → pin 11, Potentiometer → A0
   - ESP8266 TX/RX → pins 2/3 (SoftwareSerial)

2. **Install required Arduino libraries:**
   - `SoftwareSerial` (built in)
   - `Servo` (built in)
   - `dht11`

3. **Configure your credentials** in `temperature_final_code.ino`:
   ```cpp
   String AP   = "YOUR_WIFI_SSID";
   String PASS = "YOUR_WIFI_PASSWORD";
   String API  = "YOUR_THINGSPEAK_API_KEY";   // Write API key from your ThingSpeak channel
   ```

4. **Create a ThingSpeak channel** with two fields:
   - `field1` → temperature
   - `field2` → humidity

5. **Upload** the sketch to your Arduino Uno and open the Serial Monitor at **9600 baud**.

---

## Code Evolution

The `previous_code_versions/` folder captures how the project grew, version by version:

| Version | What got added                                                  |
| ------- | --------------------------------------------------------------- |
| v1      | RGB LED status working                                          |
| v2      | Added buzzer (too-hot case only)                                |
| v3      | Potentiometer working; Wi-Fi sending moved into its own function|
| v4      | Servo "fan" working; buzzer triggers on both too-hot and too-cold|
| v5      | Refactored loop into `runalways()`; clearer Wi-Fi handling + comments|
| v6      | Functions re-ordered for readability                            |
| v7 (final) | Throttled ThingSpeak uploads to once every 7 iterations      |

Full per-version pros/cons notes are in `temperature_text.txt`.

---

## How It Works

- `loop()` runs `runalways()` 7 times, then calls `sendwificommands()` once — keeping under ThingSpeak's 1-update-per-15s limit.
- `runalways()` reads the pot, derives the comfort range, reads the DHT11, picks an LED/buzzer/servo response, and prints status to Serial.
- `sendwificommands()` issues a sequence of AT commands (`AT+CIPMUX`, `AT+CIPSTART`, `AT+CIPSEND`, `AT+CIPCLOSE`) to push a `GET /update?...` request to `api.thingspeak.com`.
- `sendCommand()` is the verification helper — it sends a command and waits up to N seconds for an expected response token (e.g. `"OK"`, `">"`), reporting success/failure on Serial.

---

## Team

Built by **Shubhangi Sharma**, **Vijayasree Asam**, **Nidhi Bangera**, and **Shrishti Agarwal** as part of a university IoT course (2021).

---

## References

- [ESP8266 IoT using Arduino and ThingSpeak — Instructables](https://www.instructables.com/ESP8266-IOT-Using-Arduino-and-ThingSpeak/)
- [DHT11 humidity sensor with ESP8266 — Electronics Hub](https://www.electronicshub.org/dht11-humidity-sensor-with-esp8266/)

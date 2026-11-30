# Project 06: Smart Home Energy Meter

An IoT-based Smart Home Energy Meter that measures AC mains current drawn by household appliances using an **ACS712-20A Hall-effect current sensor**, computes **RMS Current ($I_{\text{RMS}}$)** and **Apparent Power ($P$)**, displays live metrics locally on a **16x2 I2C LCD**, and logs telemetry data to **ThingSpeak** every 30 seconds.

This repository covers both the **reference hardware architecture** (Arduino Uno R3 + ESP8266 ESP-01 via AT commands) and the **live Wokwi cloud simulation implementation** (ESP32 with native Wi-Fi & HTTPClient).

---

## Table of Contents

1. [Project Objective](#project-objective)
2. [Repository Structure](#repository-structure)
3. [Components Used in the Running Simulation](#components-used-in-the-running-simulation)
4. [Hardware Specification Components (Arduino Uno Build)](#hardware-specification-components-arduino-uno-build)
5. [Software, Libraries & Network Configuration](#software-libraries--network-configuration)
6. [Circuit Wiring & Pinout](#circuit-wiring--pinout)
7. [Mathematical Working Principle](#mathematical-working-principle)
8. [ThingSpeak Cloud Integration (Shared Channel Strategy)](#thingspeak-cloud-integration-shared-channel-strategy)
9. [Execution Flow (How the Running Project Works)](#execution-flow-how-the-running-project-works)
10. [Firmware Implementation](#firmware-implementation)
11. [Step-by-Step Wokwi Simulation Guide](#step-by-step-wokwi-simulation-guide)
12. [Safety Precautions & Troubleshooting](#safety-precautions--troubleshooting)
13. [Live Links](#live-links)

---

## Project Objective

- **Non-Invasive Current Sensing:** Measure AC mains current drawn by a home appliance using an ACS712 Hall-effect current sensor ($\pm 20\text{A}$ range).
- **Signal Processing:** Sample analog sensor voltages at high speed to compute accurate Root Mean Square (RMS) current and apparent power ($220\text{V}$ AC mains).
- **Local Real-Time Display:** Present live current (`A`) and power (`W`) readings on a 16x2 I2C LCD module.
- **Cloud Telemetry & Logging:** Transmit sensor data over Wi-Fi to a ThingSpeak IoT channel every 30 seconds for remote monitoring and graphical visualization.

---

## Repository Structure

```text
Smart-Home-Energy-Meter/
├── index.html                  # Interactive web interface & live Wokwi simulation embed
├── README.md                   # Complete project documentation
├── wokwi/                      # Wokwi circuit and simulation files
│   ├── sketch.ino              # ESP32 live cloud firmware
│   ├── diagram.json            # Wokwi hardware layout and wiring JSON
│   └── libraries.txt           # Required libraries (LiquidCrystal I2C)
├── arduino-reference/          # Reference hardware firmware
│   └── energy_meter_uno.ino    # Arduino Uno + ESP8266 ESP-01 AT-command code
└── report/                     # Formal 10-section academic project report (PDF)
```

---

## Components Used in the Running Simulation

| Component | Wokwi ID | Qty | Role in Running Project |
| :--- | :--- | :---: | :--- |
| **ESP32 DevKit v1** | `board-esp32-devkit-c-v4` | 1 | Main microcontroller; reads 12-bit ADC on `GPIO 34`, computes RMS current & power, drives LCD via I2C, and connects directly to ThingSpeak over Wi-Fi |
| **16x2 LCD with I2C Interface** | `wokwi-lcd1602` | 1 | Local display (`0x27` I2C address) wired to `GPIO 21` (SDA) and `GPIO 22` (SCL) displaying live `I=...A` and `P=...W` readings |
| **Slide Potentiometer** | `wokwi-slide-potentiometer` | 1 | Simulates the ACS712-20A Hall-effect current sensor's analog voltage output (`0V` to `3.3V`, centered at `1.65V` zero-load midpoint) on `GPIO 34` |
| **Jumper Wires** | — | 7 | Connects power (`5V` for LCD, `3V3` for potentiometer), common ground (`GND`), I2C lines (`GPIO 21`, `GPIO 22`), and analog signal (`GPIO 34`) |

---

## Hardware Specification Components (Arduino Uno Build)

| Component | Qty | Description / Role |
| :--- | :---: | :--- |
| **Arduino Uno R3** | 1 | Reads ADC sensor values, computes RMS current & power, drives LCD |
| **ACS712-20A Module** | 1 | Non-invasive Hall-effect current sensor ($\pm 20\text{A}$ range, $100\text{ mV/A}$) |
| **ESP8266 ESP-01** | 1 | Wi-Fi transceiver operating in AT-command mode via `SoftwareSerial` |
| **Logic Level Converter** | 1 | Bi-directional 5V (Arduino) $\leftrightarrow$ 3.3V (ESP-01) voltage shifter |
| **16x2 LCD + I2C Module** | 1 | Local display of live current and power readings (`0x27` I2C address) |
| **220V Extension Cord** | 1 | Routes appliance live wire through the ACS712 screw terminal |
| **$10\mu\text{F}$ Capacitor** | 1 | Hardware filter capacitor on the ACS712 output to suppress noise |
| **Breadboard & Jumper Wires** | — | Prototyping board and circuit interconnections |

---

## Software, Libraries & Network Configuration

- **Required Libraries (`libraries.txt`):**
  - `Wire.h` — Built-in I2C communication library
  - `LiquidCrystal I2C` (by Frank de Brabander) — Installed via Wokwi Library Manager
  - `WiFi.h` & `HTTPClient.h` — Built-in ESP32 Wi-Fi and HTTP client libraries
  - `math.h` — Built-in RMS square-root calculation library
- **Wokwi Virtual Wi-Fi:** Connects to `Wokwi-GUEST` (open network, no password required).
- **ThingSpeak Cloud Channel (`Channel ID: 3596749`):**
  - **Field 3:** `RMS Current (A)`
  - **Field 4:** `Apparent Power (W)`
  - **Upload Frequency:** Every **30 seconds** via HTTP `GET` request to `api.thingspeak.com`.

---

## Circuit Wiring & Pinout

### Option A: Wokwi Cloud Simulation Build (ESP32)

| Component Pin | Connect To (ESP32) | Wire Color | Notes |
| :--- | :--- | :--- | :--- |
| **LCD VCC** | `5V` | Red | Display backlight & logic power |
| **LCD GND** | `GND.1` | Black | Common ground |
| **LCD SDA** | `GPIO 21` | Green | Default ESP32 I2C SDA |
| **LCD SCL** | `GPIO 22` | Green | Default ESP32 I2C SCL |
| **Slide Potentiometer VCC** | `3V3` | Red | Keeps analog signal within 3.3V ADC range |
| **Slide Potentiometer GND** | `GND.2` | Black | Common ground |
| **Slide Potentiometer SIG** | `GPIO 34` | Blue | `ADC1` input ($1.65\text{V}$ midpoint) |

### Option B: Hardware Build (Arduino Uno R3 + ACS712 + ESP-01)

| Component Pin | Connect To (Arduino Uno) | Notes |
| :--- | :--- | :--- |
| **ACS712 VCC** | `5V` | 5V sensor supply |
| **ACS712 GND** | `GND` | Common ground |
| **ACS712 OUT** | `A1` | Analog output ($2.5\text{V}$ zero-current midpoint) |
| **LCD VCC** | `5V` | Display power |
| **LCD GND** | `GND` | Common ground |
| **LCD SDA** | `A4` | Hardware I2C Data |
| **LCD SCL** | `A5` | Hardware I2C Clock |
| **ESP-01 TX** | `Pin 10` | SoftwareSerial RX |
| **ESP-01 RX** | `Pin 11` | SoftwareSerial TX (routed through 5V-to-3.3V Logic Level Converter) |

---
## Wokwi Simulation Link
https://chiyaa5.github.io/IoT-Smart-Soil-Moisture-Monitor/

## Mathematical Working Principle

1. **Zero-Current DC Offset Removal:**
   - On the **3.3V ESP32** (12-bit ADC: $0\text{–}4095$), the midpoint scales to $V_{\text{offset}} = 1.65\text{V}$ with sensitivity $0.066\text{ V/A}$ ($66\text{ mV/A}$).
   - On the **5V Arduino Uno** (10-bit ADC: $0\text{–}1023$), the ACS712 midpoint is $V_{\text{offset}} = 2.5\text{V}$ with sensitivity $0.1\text{ V/A}$ ($100\text{ mV/A}$).
   - For each sample $k$:
     $$V_k = V_{\text{ADC}, k} - V_{\text{offset}}, \qquad I_k = \frac{V_k}{\text{Sensitivity}}$$

2. **RMS Current Calculation:**
   The firmware collects $N = 1000$ samples spaced $200\ \mu\text{s}$ apart and computes the Root Mean Square current:
   $$I_{\text{RMS}} = \sqrt{\frac{1}{N} \sum_{k=1}^{N} I_k^2}$$

3. **Apparent Power Calculation:**
   Using standard AC mains voltage ($V_{\text{mains}} = 220.0\text{ V}$):
   $$P = I_{\text{RMS}} \times 220.0 \quad (\text{Watts})$$

---

## ThingSpeak Cloud Integration (Shared Channel Strategy)

A free ThingSpeak account allows up to **4 channels**, with each channel supporting **8 independent data fields** (`field1` through `field8`). To optimize channel usage across multiple IoT projects without deleting existing dashboards, this project shares an existing ThingSpeak channel by writing to two dedicated unused fields:

- **Channel ID:** `3596749`
- **Field 3:** `RMS Current (A)`
- **Field 4:** `Apparent Power (W)`
- **Update Interval:** `30 seconds` (satisfies ThingSpeak's 15-second minimum rate limit)

### Setup Steps on ThingSpeak
1. Open **Channel `3596749`** on [ThingSpeak](https://thingspeak.mathworks.com/) and navigate to **Channel Settings**.
2. Enable **Field 3** (`RMS Current (A)`) and **Field 4** (`Apparent Power (W)`), then click **Save Channel**.
3. Open the **API Keys** tab and copy the **Write API Key**.
4. Paste the Write API Key into the `apiKey` variable in `sketch.ino` before running the simulation. *(Always replace the real key with `"YOUR_THINGSPEAK_WRITE_API_KEY"` before pushing to a public GitHub repository.)*

---

## Execution Flow (How the Running Project Works)

1. **Initialization & Wi-Fi Handshake (`setup()`):**
   - The ESP32 initializes Serial debugging (`115200` baud) and turns on the 16x2 I2C LCD backlight, displaying `Connecting WiFi`.
   - It connects to `Wokwi-GUEST`, prints `Wi-Fi Connected` on both the LCD and Serial Monitor, and proceeds to the measurement loop.
2. **High-Speed Sampling & RMS Calculation (`readRMSCurrent()`):**
   - Every cycle, the ESP32 takes **1,000 analog samples** from `GPIO 34` at $200\ \mu\text{s}$ intervals.
   - Each reading is converted to voltage ($0\text{–}3.3\text{V}$), shifted around the $1.65\text{V}$ midpoint, divided by the scaled sensitivity ($0.066\text{ V/A}$), squared, averaged, and square-rooted to yield $I_{\text{RMS}}$.
3. **Power Computation & Local Display (`loop()`):**
   - Apparent power is calculated as $P = I_{\text{RMS}} \times 220.0\text{ V}$.
   -

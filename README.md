# Smart Soil Moisture Monitor

An Internet of Things (IoT) smart agriculture monitoring system designed around an **Arduino Uno + ESP8266 (ESP-01)** Wi-Fi module using AT commands, alongside a live cloud-connected **ESP32** simulation in **Wokwi** integrated with **ThingSpeak** analytics.

---

## Objective
Monitor soil moisture levels in real time, trigger immediate visual LED alerts when soil becomes too dry, and log live moisture percentage readings to ThingSpeak for historical trend analysis and automated irrigation decisions[cite: 1, 3].

---

## System Architectures Included
1. **Primary Hardware Design (Arduino Uno + ESP8266 AT):** Matches the standard circuit specification using an Arduino Uno R3 communicating with an ESP-01 Wi-Fi module over `SoftwareSerial` AT commands[cite: 1, 2].
2. **Live Cloud Simulation (ESP32 in Wokwi):** Because Wokwi does not simulate an external ESP-01 AT module attached to an Arduino Uno, an equivalent ESP32 version is included to stream real-time data directly to ThingSpeak over simulated Wi-Fi (`Wokwi-GUEST`).

---

## Components Required

### 1. Assigned Hardware Setup (Arduino Uno + ESP-01)
* **Arduino Uno R3** – Main microcontroller to read analog sensor data and send AT commands
* **Soil Moisture Sensor** – Capacitive or resistive sensor with analog output (`AO`)
* **ESP8266 ESP-01 Module** – Wi-Fi module communicating via UART AT commands
* **Logic Level Converter** – `3.3V ↔ 5V` voltage level shifting between Arduino Uno and ESP-01
* **Red LED + 220Ω Resistor** – Dry-soil visual alert (`< 30%`)
* **Green LED + 220Ω Resistor** – Moist-soil visual indicator (`≥ 30%`)
* **Breadboard & Jumper Wires** – Prototyping base and connections[cite: 1, 2]

### 2. Live Wokwi Simulation Setup (ESP32)
* **ESP32 DevKit v1** – Microcontroller with built-in Wi-Fi for live ThingSpeak HTTP requests
* **Potentiometer (10kΩ)** – Simulates the analog soil moisture sensor
* **Red LED + 220Ω Resistor** – Dry-soil visual alert (`< 30%`)
* **Green LED + 220Ω Resistor** – Moist-soil visual indicator (`≥ 30%`)[cite: 1, 2, 4]

---

## Circuit Connections

### Option A: Assigned Arduino Uno + ESP8266 Circuit

| Component / Pin | Connect To |
| :--- | :--- |
| **Soil Sensor VCC** | Arduino `5V` |
| **Soil Sensor GND** | Arduino `GND` |
| **Soil Sensor AO** | Arduino `A0` |
| **ESP-01 VCC + CH_PD** | `3.3V` (via logic level converter) |
| **ESP-01 GND** | Arduino `GND` |
| **ESP-01 TX → Arduino RX** | Arduino `Pin 10` (via logic level converter) |
| **ESP-01 RX ← Arduino TX** | Arduino `Pin 11` (via logic level converter) |
| **Red LED** | Arduino `Pin 6` (via 220Ω resistor) |
| **Green LED** | Arduino `Pin 7` (via 220Ω resistor)[cite: 1, 2] |

### Option B: Live Wokwi Simulation Circuit (ESP32)

| Component / Pin | Connect To |
| :--- | :--- |
| **Potentiometer VCC** | ESP32 `3V3` |
| **Potentiometer GND** | ESP32 `GND` |
| **Potentiometer SIG** | ESP32 `GPIO 34` (`D34`) |
| **Red LED Anode (+)** | ESP32 `GPIO 26` (`D26`) (via 220Ω resistor) |
| **Green LED Anode (+)** | ESP32 `GPIO 27` (`D27`) (via 220Ω resistor) |
| **LED Cathodes (-)** | ESP32 `GND` |

---

## How It Works
1. **Sensor Acquisition & Calibration:** The microcontroller reads the raw analog voltage from the soil moisture sensor (`0–1023` on Arduino Uno / `0–4095` on ESP32) and maps it to a `0%–100%` moisture percentage[cite: 2].
2. **Threshold Alert Logic:**
   * **Dry Soil (`< 30%`):** Activates the **Red LED**, turns off the **Green LED**, and outputs `ALERT: Soil too dry!` / `Status: SOIL DRY - Alert ON`[cite: 2, 4].
   * **Moist Soil (`≥ 30%`):** Activates the **Green LED**, turns off the **Red LED**, and outputs `Status: SOIL MOIST - OK`[cite: 2, 4].
3. **ThingSpeak Cloud Logging:**
   * **Arduino Uno + ESP-01:** Initializes Wi-Fi via `AT+CWMODE=1` and `AT+CWJAP`, opens a TCP connection (`AT+CIPSTART="TCP","api.thingspeak.com",80`), and sends an HTTP `GET /update` payload to Field 1[cite: 2, 4].
   * **ESP32 (Wokwi Live):** Connects to `Wokwi-GUEST` and sends HTTP `GET` updates every 16 seconds to `api.thingspeak.com/update` on **Field 1**[cite: 3].

---

## Setup & Usage Instructions

### 1. ThingSpeak Channel Setup
1. Log in to [ThingSpeak](https://thingspeak.com/) and create a channel titled **Smart Soil Moisture Monitor**[cite: 3].
2. Enable **Field 1** (`Moisture Percentage`)[cite: 3].
3. Copy your **Write API Key** from the **API Keys** tab and paste it into `apiKey` in the sketch[cite: 2].

### 2. Running the Project
* **For Hardware / Offline AT-Command Verification (Arduino Uno):** Open the Arduino Uno sketch, enter your Wi-Fi credentials and ThingSpeak Write API Key, and run it to verify sensor threshold LEDs and UART `AT` command formatting[cite: 1, 2, 4].
* **For Live Cloud Graph Updates (Wokwi ESP32):** Open the ESP32 Wokwi simulation, click **Start Simulation**, and rotate the potentiometer knob to watch live moisture values plot automatically on the ThingSpeak **Field 1 Chart**[cite: 3, 4].

---

## Repository Structure
```text
Smart-Soil-Moisture-Monitor/
├── code/
│   └── soil_monitor_uno.ino   # Assigned Arduino Uno + ESP8266 AT command firmware
├── wokwi_esp32_live/
│   ├── sketch.ino             # Live Wokwi ESP32 firmware for ThingSpeak streaming
│   └── diagram.json           # Wokwi circuit wiring diagram
├── index.html                 # Project web showcase page
├── Project_Report.pdf         # Complete project report
└── README.md                  # Documentation and setup guide

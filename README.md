# Smart Soil Moisture Monitor

An Internet of Things (IoT) smart agriculture monitoring system built and simulated in **Wokwi** using an **ESP32** microcontroller, a potentiometer-based analog soil moisture sensor, visual LED status indicators, and **ThingSpeak** cloud analytics[cite: 1, 3, 4].

---

## Objective
Monitor soil moisture levels in real time, provide immediate local visual alerts when the soil becomes too dry, and upload live moisture percentage readings to ThingSpeak for historical trend visualization and automated irrigation decision-making[cite: 1, 3].

---

## Components Required
* **ESP32 DevKit v1** – Main microcontroller with built-in Wi-Fi for cloud communication
* **Potentiometer (10kΩ)** – Simulates an analog capacitive/resistive soil moisture sensor
* **Red LED + 220Ω Resistor** – Visual alert indicator for dry soil (< 30% moisture)
* **Green LED + 220Ω Resistor** – Visual status indicator for moist/healthy soil (≥ 30% moisture)
* **Breadboard & Jumper Wires** – Circuit prototyping and connections[cite: 1, 2, 4]

---

## Circuit Connections

| Component | Component Pin | Connect to ESP32 Pin |
| :--- | :--- | :--- |
| **Potentiometer** (Soil Sensor) | `VCC` | `3V3` |
| **Potentiometer** (Soil Sensor) | `GND` | `GND` |
| **Potentiometer** (Soil Sensor) | `SIG` (Middle Pin) | `GPIO 34` (`D34`) |
| **Red LED** | Anode (`+`, via 220Ω resistor) | `GPIO 26` (`D26`) |
| **Red LED** | Cathode (`-`) | `GND` |
| **Green LED** | Anode (`+`, via 220Ω resistor) | `GPIO 27` (`D27`) |
| **Green LED** | Cathode (`-`) | `GND` |

---

## How It Works
1. **Sensor Reading & Mapping:** The ESP32 reads the 12-bit analog voltage (`0–4095`) from `GPIO 34` and maps it into a `0%–100%` soil moisture percentage.
2. **Threshold Alert Logic:**
   * **Dry Soil (`< 30%`):** Turns **ON** the Red LED (`GPIO 26`), turns **OFF** the Green LED (`GPIO 27`), and logs `Status: SOIL DRY - Alert ON` to the Serial Monitor[cite: 2, 4].
   * **Moist Soil (`≥ 30%`):** Turns **ON** the Green LED (`GPIO 27`), turns **OFF** the Red LED (`GPIO 26`), and logs `Status: SOIL MOIST - OK` to the Serial Monitor[cite: 2, 4].
3. **Cloud Data Logging:** Every 16 seconds, the ESP32 connects via Wokwi's simulated Wi-Fi (`Wokwi-GUEST`) and sends an HTTP `GET` request to the ThingSpeak REST API (`api.thingspeak.com/update`), plotting the live moisture percentage on **Field 1**[cite: 2, 3].

---

## Setup & Usage Instructions

### 1. ThingSpeak Configuration
1. Create a channel on [ThingSpeak](https://thingspeak.com/) named **Smart Soil Moisture Monitor**[cite: 3].
2. Enable **Field 1** (`Moisture Percentage`)[cite: 3].
3. Copy your channel's **Write API Key** from the **API Keys** tab.

### 2. Wokwi Simulation Setup
1. Open the project in [Wokwi](https://wokwi.com/) with the **ESP32**

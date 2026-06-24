# IoT-Based Fork Lifter Robot 🤖

An IoT-controlled fork lifter robot built with **ESP8266**, controlled wirelessly via the **Blynk** mobile app. Features a 4-wheel differential drive and a motorised fork lift mechanism.

---

## CAD Design

| Isometric View | Top View |
|:-:|:-:|
| ![CAD Iso](IoT_ForkLifter1.png) | ![CAD Top](IoT_ForkLifter2.png) |

![CAD Side](IoT_ForkLifter3.png)

---

## Hardware Components

| Component | Specification |
|---|---|
| Microcontroller | ESP8266 (NodeMCU) |
| Motor Driver | L298N Dual H-Bridge |
| Drive Motors | 4× Vega DC Motors (paired as 2 channels) |
| Fork Motor | 1× Vega DC Motor |
| Relay Module | 4-Channel (Active LOW) |
| Battery | 3S Li-ion Pack (~12V) |
| Buck Converter | 12V → 5V (powers ESP8266) |
| App | Blynk IoT (2.x) |

---

## Wiring / Circuit Diagram

![Circuit Diagram](circuit_diagram.svg)

### Pin Mapping (NodeMCU)

| ESP8266 Pin | Connected To | Function |
|---|---|---|
| D1 | L298N ENA | Left motors PWM speed |
| D2 | L298N IN1 | Left motors direction |
| D3 | L298N IN2 | Left motors direction |
| D4 | L298N ENB | Right motors PWM speed |
| D5 | L298N IN3 | Right motors direction |
| D6 | L298N IN4 | Right motors direction |
| D7 | Relay CH1 | Fork motor UP |
| D8 | Relay CH2 | Fork motor DOWN |
| VIN | Buck converter 5V out | Power supply |
| GND | Common GND | All components share GND |

> **Note:** Remove ENA/ENB jumpers on L298N and wire D1/D4 to those headers for PWM speed control.

---

## Drive Logic

| Action | Left Motors | Right Motors |
|---|---|---|
| Forward | Clockwise | Clockwise |
| Backward | Counter-clockwise | Counter-clockwise |
| Turn Right | Clockwise | Counter-clockwise |
| Turn Left | Counter-clockwise | Clockwise |

4 motors are wired in pairs — both left motors share L298N Channel A, both right motors share Channel B.

---

## Blynk App Setup

1. Create a new template in [Blynk IoT](https://blynk.io/)
2. Add 6 **Button** widgets:

| Virtual Pin | Label | Mode |
|---|---|---|
| V0 | Forward | Switch |
| V1 | Backward | Switch |
| V2 | Turn Left | Switch |
| V3 | Turn Right | Switch |
| V4 | Fork Up | Push |
| V5 | Fork Down | Push |

3. Copy your **Auth Token** and **Template ID** into the sketch.

---

## Software Setup

1. Install **Arduino IDE** with the ESP8266 board package
2. Install libraries via Library Manager:
   - `Blynk` (2.x)
   - `ESP8266WiFi` (bundled with ESP8266 board package)
3. Open `IoT_ForkLifter.ino`
4. Fill in your credentials at the top of the file:
   ```cpp
   #define BLYNK_TEMPLATE_ID   "YOUR_TEMPLATE_ID"
   #define BLYNK_AUTH_TOKEN    "YOUR_AUTH_TOKEN"
   char ssid[] = "YOUR_WIFI_SSID";
   char pass[] = "YOUR_WIFI_PASSWORD";
   ```
5. Select board: **NodeMCU 1.0 (ESP-12E Module)**, upload speed **115200**
6. Upload and open Serial Monitor to confirm Blynk connection

---

## Repository Structure

```
IoT-ForkLifter/
├── IoT_ForkLifter.ino       # Main Arduino sketch
├── circuit_diagram.svg      # Wiring diagram
├── IoT_ForkLifter1.png      # CAD render — isometric view
├── IoT_ForkLifter2.png      # CAD render — top view
├── IoT_ForkLifter3.png      # CAD render — side view
└── README.md
```

---

## License

MIT License — free to use and modify.

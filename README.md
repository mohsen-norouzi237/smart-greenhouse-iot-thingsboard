# 🌱 Smart Greenhouse IoT Monitoring System

> A complete end‑to‑end IoT pipeline that simulates a two‑zone smart greenhouse, streams temperature & humidity telemetry over MQTT, and monitors it in real time with **ThingsBoard** — featuring live dashboards, hot‑path alarms, and cold‑path statistical analytics.

**🌐 Language:** English | [فارسی](README.fa.md)

[![Platform: ThingsBoard](https://img.shields.io/badge/Platform-ThingsBoard-2b4b8c)](https://thingsboard.io/)
[![Middleware: Node--RED](https://img.shields.io/badge/Middleware-Node--RED-8f0000)](https://nodered.org/)
[![Simulator: Vlexio%2FESP32](https://img.shields.io/badge/Simulator-Vlexio%20%C2%B7%20ESP32-333333)](https://vlex.io/)
[![Protocol: MQTT](https://img.shields.io/badge/Protocol-MQTT-660066)](https://mqtt.org/)
[![License: MIT](https://img.shields.io/badge/License-MIT-green.svg)](LICENSE)

---

## 📖 Table of Contents

- [Overview](#-overview)
- [Why this project](#-why-this-project)
- [System Architecture](#-system-architecture)
- [Tech Stack](#-tech-stack)
- [Repository Structure](#-repository-structure)
- [Data Flow](#-data-flow)
- [Step‑by‑Step Walkthrough](#-step-by-step-walkthrough)
  - [1. Running ThingsBoard](#1-running-thingsboard)
  - [2. Creating the two devices](#2-creating-the-two-devices)
  - [3. Simulating the sensors in Vlexio (ESP32)](#3-simulating-the-sensors-in-vlexio-esp32)
  - [4. Bridging with Node‑RED](#4-bridging-with-node-red)
  - [5. Verifying telemetry](#5-verifying-telemetry)
  - [6. Hot Path — Rule Chain & alarms](#6-hot-path--rule-chain--alarms)
  - [7. Cold Path — analytics engine](#7-cold-path--analytics-engine)
  - [8. The dashboard](#8-the-dashboard)
- [Hot Path vs. Cold Path](#-hot-path-vs-cold-path)
- [How to Reproduce](#-how-to-reproduce)
- [Author](#-author)
- [License](#-license)

---

## 🔎 Overview

This project was built for the **Fundamentals of the Internet of Things** course and implements a working prototype of a **smart greenhouse monitoring platform**.

In a real greenhouse, **temperature** and **humidity** are two of the most critical parameters for plant growth. If either drifts outside a safe range, crops can be damaged — so these values must be watched continuously and in real time.

To demonstrate this, the system:

- Simulates **two independent greenhouse zones**, each represented by a virtual **ESP32** board that generates random temperature and humidity readings.
- Publishes those readings as **JSON over MQTT** to a public broker (**HiveMQ**).
- Uses **Node‑RED** as a bridge that subscribes to the sensor topics and forwards the data to **ThingsBoard**.
- Stores every reading as **time‑series telemetry** in ThingsBoard, so each value is saved together with its timestamp.
- Applies a **hot‑path Rule Chain** that raises (and automatically clears) alarms when the temperature leaves the safe band.
- Runs a **cold‑path analytics engine** that computes statistics (min, max, average, 95th percentile, and the temperature difference between the two zones) over historical data.
- Presents everything on a single **Greenhouse Monitor** dashboard.

## 💡 Why this project

Modern IoT platforms are rarely a single program — they are a **chain of cooperating services**. The goal of this project is to build that chain from end to end and understand how each link works:

- **How data is born** — a device (here, a simulated ESP32) produces sensor readings.
- **How data travels** — a lightweight publish/subscribe protocol (MQTT) carries the readings through a broker.
- **How data is integrated** — a flow‑based middleware (Node‑RED) reshapes and routes messages between systems that don't speak to each other directly.
- **How data is stored, reacted to, and understood** — an IoT platform (ThingsBoard) persists time‑series data, reacts instantly through rule chains (the *hot path*), and analyzes trends over time (the *cold path*).

By separating the **hot path** (instant alarms) from the **cold path** (historical analytics), the project mirrors the same architecture used in production‑grade IoT systems.

## 🏗 System Architecture

```text
 ┌───────────────────────┐     ┌───────────────────────┐
 │   Vlexio ESP32 #1     │     │   Vlexio ESP32 #2     │
 │  (Greenhouse Zone 1)  │     │  (Greenhouse Zone 2)  │
 │  temp + humidity JSON │     │  temp + humidity JSON │
 └───────────┬───────────┘     └───────────┬───────────┘
             │  publish MQTT                │  publish MQTT
             │  greenhouse/mohsen/zone1     │  greenhouse/mohsen/zone2
             ▼                              ▼
        ┌──────────────────────────────────────────┐
        │        HiveMQ public MQTT broker          │
        │            broker.hivemq.com:1883         │
        └───────────────────────┬──────────────────┘
                                 │  subscribe (mqtt in)
                                 ▼
        ┌──────────────────────────────────────────┐
        │                 Node‑RED                  │
        │  bridge: reshape + route + analytics      │
        └───────────────────────┬──────────────────┘
                                 │  publish (mqtt out)
                                 │  v1/devices/me/telemetry
                                 ▼
        ┌──────────────────────────────────────────┐
        │                ThingsBoard                │
        │  • Devices  • Time‑series telemetry       │
        │  • Root Rule Chain (HOT PATH → alarms)    │
        │  • Analytics Engine (COLD PATH → stats)   │
        │  • Greenhouse Monitor dashboard           │
        └──────────────────────────────────────────┘
```

## 🧰 Tech Stack

| Layer | Tool | Role in the project |
|-------|------|---------------------|
| Device simulation | **Vlexio** (virtual **ESP32 DevKit V1**) | Generates random temperature/humidity data for each zone |
| Messaging | **MQTT** via **HiveMQ** public broker | Transports sensor readings from the devices |
| Integration / bridge | **Node‑RED** | Subscribes to sensor topics and forwards data to ThingsBoard; also runs the cold‑path analytics flow |
| IoT platform | **ThingsBoard Community Edition** (Docker) | Stores telemetry, runs rule chains, raises alarms, and hosts the dashboard |
| Deployment | **Docker Compose** | Spins up the ThingsBoard instance |

## 📁 Repository Structure

```text
smart-greenhouse-iot/
├── README.md                     # English documentation (this file)
├── README.fa.md                  # Persian documentation
├── LICENSE                       # MIT license
├── .gitignore
├── docs/
│   ├── report.pdf                # Full project report (Persian)
│   ├── assignment.pdf            # Original course assignment
│   └── images/                   # All screenshots used in this README
├── vlexio/
│   ├── greenhouse-zone1.vlx      # Vlexio project — Zone 1
│   ├── greenhouse-zone2.vlx      # Vlexio project — Zone 2
│   ├── zone1_sketch.ino          # ESP32 sketch — Zone 1
│   └── zone2_sketch.ino          # ESP32 sketch — Zone 2
├── node-red/
│   ├── flows-base.json           # Node‑RED bridge flow (MQTT in → MQTT out)
│   └── flows-analytics.json      # Node‑RED cold‑path analytics flow
└── thingsboard/
    ├── root_rule_chain.json      # Exported Root Rule Chain (hot path)
    └── greenhouse_monitor_dashboard.json  # Exported dashboard
```

## 🔁 Data Flow

```text
Zone 1:  greenhouse/mohsen/zone1  ──►  Node‑RED  ──►  v1/devices/me/telemetry  ──►  Greenhouse_Zone_1
Zone 2:  greenhouse/mohsen/zone2  ──►  Node‑RED  ──►  v1/devices/me/telemetry  ──►  Greenhouse_Zone_2
```

Even though both zones publish to the **same ThingsBoard telemetry topic** (`v1/devices/me/telemetry`), each Node‑RED output node authenticates with a **different device Access Token**. That token is how ThingsBoard knows which device a reading belongs to, so the two data streams are stored separately.

---

## 🧭 Step‑by‑Step Walkthrough

### 1. Running ThingsBoard

A **ThingsBoard Community Edition** instance is brought up with **Docker Compose**. The compose file exposes the platform's HTTP UI and the MQTT port (`1883`), and mounts local volumes so telemetry survives restarts.

![ThingsBoard docker-compose configuration](docs/images/01-thingsboard-docker-compose.jpg)

Once the containers are healthy, the ThingsBoard login page becomes available:

![ThingsBoard login page](docs/images/02-thingsboard-login.jpg)

After logging in, we land on the ThingsBoard home screen:

![ThingsBoard home screen](docs/images/03-thingsboard-home.jpg)

### 2. Creating the two devices

Two virtual devices are created under **Entities → Devices** so each greenhouse zone is treated as an independent data source:

- `Greenhouse_Zone_1`
- `Greenhouse_Zone_2`

![Adding a new device in ThingsBoard](docs/images/04-add-device.jpg)

Each device gets its own **Access Token** (via *Manage credentials*). The token is the device's security identity — whoever holds it can send data on that device's behalf, so in screenshots it should be partially masked.

![Copying a device access token](docs/images/05-device-access-token.jpg)

### 3. Simulating the sensors in Vlexio (ESP32)

Instead of real hardware, each zone is modeled by a virtual **ESP32 DevKit V1** board in **Vlexio**. The board connects to Wi‑Fi, connects to the **HiveMQ** broker, and publishes temperature/humidity readings as JSON every 5 seconds.

- **Temperature:** random `float` between `0` and `100` °C
- **Humidity:** random `float` between `40` and `80` %

![Vlexio editor and serial monitor](docs/images/06-vlexio-editor-serial.jpg)

![Vlexio ESP32 virtual board](docs/images/07-vlexio-esp32-board.jpg)

Each zone has its own sketch — the only differences are the MQTT **topic** and the client id:

![Vlexio sketch for Zone 1](docs/images/08-vlexio-code-zone1.png)

![Vlexio sketch for Zone 2](docs/images/09-vlexio-code-zone2.png)

The core publishing loop (Zone 1) looks like this:

```cpp
#include <WiFi.h>
#include <PubSubClient.h>

const char* ssid        = "Wokwi-GUEST";
const char* password    = "";
const char* mqtt_server  = "broker.hivemq.com";
const char* mqtt_topic   = "greenhouse/mohsen/zone1";   // zone2 uses .../zone2

WiFiClient espClient;
PubSubClient client(espClient);

void loop() {
  if (!client.connected()) reconnect();
  client.loop();

  float temp = random(0, 100);   // °C
  float hum  = random(40, 80);   // %

  String payload = "{\"temperature\": " + String(temp) +
                   ", \"humidity\": " + String(hum) + "}";

  client.publish(mqtt_topic, payload.c_str());
  delay(5000);                   // publish every 5 seconds
}
```

On a successful run, the **Serial Monitor** first confirms the Wi‑Fi connection, then the HiveMQ connection, and finally prints the JSON payloads as they are published.

### 4. Bridging with Node‑RED

**Node‑RED** acts as the glue between the simulator and ThingsBoard. The base flow contains two independent paths (one per zone):

![Node‑RED base bridge flow](docs/images/10-nodered-flow-base.jpg)

**Receiving from HiveMQ** — an `mqtt in` node subscribes to `broker.hivemq.com:1883` on the zone topic (e.g. `greenhouse/mohsen/zone1`) and parses the incoming payload as a JSON object.

![Node‑RED MQTT broker configuration](docs/images/11-nodered-mqtt-broker.jpg)

**Sending to ThingsBoard** — an `mqtt out` node publishes to the ThingsBoard broker on the standard telemetry topic `v1/devices/me/telemetry`.

![Node‑RED MQTT out node](docs/images/12-nodered-mqtt-out.jpg)

**Authentication** — in the broker node's **Security** tab, the **Username** is set to the device's **Access Token** and the **Password** is left empty. This is how ThingsBoard attributes the reading to the correct device.

![Node‑RED MQTT security / access token](docs/images/13-nodered-mqtt-security.jpg)

The same two nodes are duplicated for Zone 2, changing only the topic and the access token.

### 5. Verifying telemetry

Back in ThingsBoard, opening each device's **Latest telemetry** tab confirms that the `temperature` and `humidity` keys are being received and updated live — proof that the full MQTT path from Node‑RED to ThingsBoard is working.

![Latest telemetry — Zone 1](docs/images/18-telemetry-zone1.jpg)

![Latest telemetry — Zone 2](docs/images/17-telemetry-zone2.jpg)

### 6. Hot Path — Rule Chain & alarms

The **hot path** processes every message the instant it arrives. In the **Root Rule Chain**, a **Script** node checks whether the temperature is outside the safe band (below **18 °C** or above **30 °C**):

```js
return msg.temperature < 18 || msg.temperature > 30;
```

![Rule Chain script node — temperature boundaries](docs/images/19-rulechain-script-node.jpg)

- The **True** output is wired to a **Create Alarm** node — an abnormal reading raises an alarm.
- The **False** output is wired to a **Clear Alarm** node — when the temperature returns to the safe range, the alarm is cleared automatically.

![Rule Chain — create/clear alarm wiring](docs/images/21-rulechain-alarm-wiring.jpg)

The complete Root Rule Chain:

![Root Rule Chain overview](docs/images/20-rulechain-overview.jpg)

![Root Rule Chain full view](docs/images/22-rulechain-full.jpg)

This turns ThingsBoard from a pure display tool into a simple **decision engine** that detects critical conditions on its own.

### 7. Cold Path — analytics engine

The **cold path** analyzes stored (historical) data rather than reacting instantly. A dedicated virtual device, **`Analytics_Engine`**, receives the computed statistics.

Inside Node‑RED, a separate flow performs the analytics: a **timestamp** trigger fires periodically → a **Set API Params** function builds an authenticated ThingsBoard API request → an **http request** node fetches the historical telemetry → a **Math Analytics** function computes the statistics → the result is published to `v1/devices/me/telemetry` for the analytics device.

![Node‑RED analytics (cold path) flow](docs/images/14-nodered-analytics-flow.jpg)

![Node‑RED "Set API Params" function](docs/images/16-nodered-set-api-params.jpg)

![Node‑RED "Math Analytics" function](docs/images/15-nodered-math-analytics.jpg)

> **Note:** to let the analytics flow query ThingsBoard, the `X‑Authorization` header is set to the **JWT token** of the greenhouse dashboard session.

The computed indicators include:

| Key | Meaning |
|-----|---------|
| `temp_max` | Maximum temperature in the window |
| `temp_min` | Minimum temperature in the window |
| `temp_avg` | Average temperature in the window |
| `temp_p95` | 95th percentile of temperature |
| `temp_difference` | Temperature difference between the two zones |

### 8. The dashboard

All of the above comes together in a single **Greenhouse Monitor** dashboard, which contains:

- A **Time series chart** plotting temperature & humidity for both zones (`Zone 1 – Temp`, `Zone 1 – Hum`, `Zone 2 – Temp`, `Zone 2 – Hum`).
- An **Analog Gauge** for the instantaneous temperature.
- An **Alarms table** showing alarms raised by the rule chain.
- A panel for the **analytical results** from the `Analytics_Engine` device.

![Dashboard — time series chart](docs/images/23-dashboard-timeseries.jpg)

![Greenhouse Monitor dashboard](docs/images/24-dashboard-greenhouse-monitor.jpg)

---

## 🔥 Hot Path vs. ❄️ Cold Path

| | **Hot Path** | **Cold Path** |
|---|--------------|---------------|
| **When** | The moment data arrives | Later, on stored data |
| **Goal** | Instant reaction | Long‑term analysis & reporting |
| **In this project** | Root Rule Chain raises/clears temperature alarms | Analytics engine computes min / max / avg / p95 / zone difference |
| **Typical use** | Alerts, real‑time control | Trends, statistics, dashboards |

---

## ▶️ How to Reproduce

1. **Start ThingsBoard** with Docker Compose and open the web UI. Log in.
2. **Create two devices** (`Greenhouse_Zone_1`, `Greenhouse_Zone_2`) and copy each device's **Access Token**.
3. **Open the Vlexio projects** in [`vlexio/`](vlexio/) (or the `.ino` sketches) and run both boards. They publish to `greenhouse/mohsen/zone1` and `greenhouse/mohsen/zone2` on HiveMQ.
4. **Import the Node‑RED flows** from [`node-red/`](node-red/). In each `mqtt out` broker node, set the **Username** to the matching device Access Token, then deploy.
5. **Import the Root Rule Chain** from [`thingsboard/root_rule_chain.json`](thingsboard/) to enable the hot‑path alarms.
6. **Import the dashboard** from [`thingsboard/greenhouse_monitor_dashboard.json`](thingsboard/).
7. Watch live data, alarms, and analytics appear on the **Greenhouse Monitor** dashboard.

> ⚠️ **Security note:** never commit real device Access Tokens or JWT tokens. Treat them like passwords.

---

## 👤 Author

**Mohsen Norouzi** (محسن نوروزی)

- GitHub: [@mohsen-norouzi237](https://github.com/mohsen-norouzi237)
- Email: [mnorouzi2018@gmail.com](mailto:mnorouzi2018@gmail.com)
- LinkedIn: [mohsen-norouzi](https://www.linkedin.com/in/mohsen-norouzi-143bb5336/)

---

## 📄 License

This project is released under the **MIT License** — see the [LICENSE](LICENSE) file for details.

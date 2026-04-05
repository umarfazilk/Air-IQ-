<!-- ======================================== -->

<!-- 🔥 AIRIQ ELITE README -->

<!-- ======================================== -->

<h1 align="center">🌫️ AirIQ</h1>
<h3 align="center">Smart Air Intelligence Platform</h3>

<p align="center">
  <b>IEEE Research Project | Embedded Systems | IoT | Smart Environment</b>
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Platform-ESP32-blue?style=for-the-badge"/>
  <img src="https://img.shields.io/badge/IoT-Blynk-green?style=for-the-badge"/>
  <img src="https://img.shields.io/badge/Status-Production--Ready-success?style=for-the-badge"/>
  <img src="https://img.shields.io/badge/License-MIT-orange?style=for-the-badge"/>
</p>

---

## 🚀 Overview

**AirIQ** is an industrial-grade, multi-sensor embedded IoT system designed for **real-time indoor air quality monitoring and adaptive ventilation control**.

Unlike traditional systems, AirIQ introduces:

* 🧠 Intelligent decision-making (Air Score Index)
* ⚡ Hardware-level noise stability
* 🔄 Closed-loop automated ventilation

---

## 🧠 Key Innovation

### 🔥 Air Score Index (ASI)

A **composite air quality metric (0–100)** derived from:

* Gas concentration
* Dust levels
* Temperature
* Humidity

```math
ASI = 100 - (P_{gas} + P_{dust} + P_{temp} + P_{humidity})
```

---

## 🏗️ System Architecture

<p align="center">
  <img src="images/system_architecture.png" width="600"/>
</p>

```text
Sensors → ESP32 → Air Score Engine → Fan Control
                      ↓
                 Cloud Dashboard
```

---

## 🔧 Hardware Stack

| Component      | Role                |
| -------------- | ------------------- |
| ESP32          | Core processing     |
| MQ135          | Gas sensing         |
| DHT22          | Temp & humidity     |
| DSM501A        | Dust detection      |
| LD2410         | Occupancy detection |
| MOSFET         | Fan switching       |
| 12V Fan        | Ventilation         |
| Buck Converter | Power regulation    |

---

## ⚡ Industrial Design Features

* ⭐ **Star Ground Topology** (Noise isolation)
* 🔋 Capacitor banks (470µF + 0.1µF)
* ⚠️ Flyback diode protection
* 🔌 12V fused input system
* 🔽 Dedicated analog signal routing

---

## 🌀 Smart Control Algorithm

### Adaptive Fan Logic

| Condition        | Action   |
| ---------------- | -------- |
| ASI ≤ 60 (5 sec) | Fan ON   |
| ASI ≥ 75         | Fan OFF  |
| Manual Mode      | Override |

✔ Delay + hysteresis eliminates oscillation
✔ Ensures stable embedded operation

---

## 🌐 IoT Integration

* 📡 Real-time monitoring via Blynk
* 📊 Cloud dashboard visualization
* 📱 Remote fan control

---

## 💻 Local API

```http
GET /data
```

```json
{
  "temperature": 28.5,
  "humidity": 65,
  "gas": 450,
  "dust": 12.3,
  "air": 82
}
```

---

## 📊 Performance Metrics

| Metric            | Value          |
| ----------------- | -------------- |
| Fan Response Time | ~5 sec         |
| Air Recovery Time | 10–15 min      |
| Sensor Noise      | < ±2%          |
| Stability         | 24/7 operation |

---

## 📸 Project Showcase

<p align="center">
  <img src="images/hardware_setup.jpg" width="400"/>
  <img src="images/dashboard.png" width="400"/>
</p>

---

## 📄 Research Publication

📘 *AirIQ: A Multi-Sensor Embedded IoT Platform for Adaptive Indoor Air Quality Monitoring and Intelligent Ventilation Control*

Available in `/docs`

---

## 🚀 Future Roadmap

* 🤖 TinyML-based prediction
* 🌍 Multi-node air network
* 🌡️ NDIR CO₂ sensing
* ⚡ PWM soft-start control

---

## 👨‍💻 Authors

**Umar Fazil**
Electronics Engineering
MIT, Anna University

Co-authors:

* Sanjay Rajamani
* Senthamil

---

## ⭐ Support

If this project helped or inspired you:

👉 Give it a ⭐
👉 Fork it
👉 Build your own AirIQ

---

## 🔥 Tagline

> *“Not just monitoring air — intelligently controlling it.”*

<!-- ======================================== -->

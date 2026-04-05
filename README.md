# 🌫️ AirIQ – Smart Air Intelligence Platform

![AirIQ Banner](images/system_architecture.png)

🚀 **IEEE Research Project | IoT | Embedded Systems | Smart Environment**

AirIQ is an industrial-grade, multi-sensor embedded IoT platform designed for **real-time indoor air quality monitoring and intelligent ventilation control**.

---

## 📌 Overview

AirIQ integrates multiple environmental sensors and processes the data using a custom **Air Score Index (ASI)** to automatically control a ventilation system.

Unlike traditional systems, AirIQ focuses on:

* 🧠 Intelligent decision-making
* ⚡ Hardware stability
* 🌐 Real-time cloud monitoring

---

## 🎯 Features

* 🌡️ Temperature & Humidity Monitoring (DHT22)
* 🌫️ Gas Detection (MQ135 – CO₂ proxy)
* 🧪 Dust Monitoring (DSM501A)
* 👁️ Occupancy Detection (LD2410 Radar)
* 🧠 Air Score Index (0–100)
* 🌀 Smart Fan Control (Auto + Manual)
* 🌐 Blynk IoT Dashboard
* 💻 Local Web Server API
* ⚡ Noise-resistant hardware design

---

## 🧠 System Architecture

```
Sensors → ESP32 → Air Score → Fan Control
                     ↓
               Blynk Cloud
```

---

## 🔧 Hardware Components

| Component      | Purpose         |
| -------------- | --------------- |
| ESP32          | Main controller |
| MQ135          | Gas sensing     |
| DHT22          | Temp & humidity |
| DSM501A        | Dust detection  |
| LD2410         | Occupancy       |
| 12V Fan        | Ventilation     |
| MOSFET         | Fan control     |
| Buck Converter | 12V → 5V        |

---

## ⚡ Power & Stability Design

* ⭐ Star Ground Topology
* 🔋 470µF + 0.1µF Capacitors
* ⚠️ Flyback diode protection
* 🔌 12V fused input
* 🔽 Buck converter regulated supply

---

## 🧠 Air Score Index (ASI)

AirIQ computes:

```
ASI = 100 - (Gas + Dust + Temp + Humidity penalties)
```

* 80–100 → Good ✅
* 60–80 → Moderate ⚠️
* <60 → Poor ❌

---

## 🌀 Smart Fan Logic

* Fan ON → ASI ≤ 60 (after 5 sec)
* Fan OFF → ASI ≥ 75
* Manual override via Blynk

---

## 🌐 API Endpoint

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

## 📊 Results

* ⚡ Response time: ~5 sec
* 🔄 Recovery time: 10–15 min
* 📉 Noise: < ±2%
* 🔋 Stable 24/7 operation

---

## 📄 Research Paper

📘 IEEE Paper available in `/docs`

---

## 🚀 Future Work

* TinyML prediction
* PWM soft-start fan
* CO₂ NDIR sensor
* Multi-node system

---

## 👨‍💻 Authors

* Umar Fazil
* Sanjay Rajamani
* Senthamil

MIT, Anna University

---

## ⭐ Support

If you like this project, give it a ⭐ on GitHub!

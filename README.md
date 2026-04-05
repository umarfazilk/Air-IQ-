# 🌫️ AirIQ – Smart Air Intelligence Platform

🚀 **AirIQ** is an industrial-stable, multi-sensor IoT system designed for real-time indoor air quality monitoring and intelligent ventilation control. It combines embedded systems, sensor fusion, and cloud connectivity to create a self-optimizing air environment.

---

## 📌 Overview

AirIQ continuously monitors environmental conditions such as gas concentration, particulate matter, temperature, humidity, and occupancy. It processes this data using a custom **Air Score Index (ASI)** and automatically controls a ventilation fan to maintain healthy indoor air quality.

---

## 🎯 Key Features

* 🌡️ Real-time temperature & humidity monitoring
* 🌫️ Gas detection using MQ135 (CO₂ proxy)
* 🧪 Dust monitoring using DSM501A
* 👁️ Occupancy detection using LD2410 radar
* 🧠 Air Score Index (ASI) for intelligent decision making
* 🌀 Automated fan control with delay-hysteresis algorithm
* 📱 Cloud monitoring via Blynk IoT
* 💻 Local web server (JSON API endpoint)
* ⚡ Industrial-grade power and noise-stable design

---

## 🧠 System Architecture

Sensors → ESP32 → Air Score Algorithm → Fan Control
              ↓
            Cloud Dashboard (Blynk)

---

## 🔧 Hardware Components

* ESP32 Microcontroller
* MQ135 Gas Sensor
* DHT22 Temperature & Humidity Sensor
* DSM501A Dust Sensor
* LD2410 Presence Sensor
* 12V DC Fan
* MOSFET (Fan Driver)
* Buck Converter (12V → 5V)
* OLED Display (SSD1306)
* 12V Power Supply (3A Recommended)

---

## ⚡ Power & Stability Design

* 🔌 12V input with **inline fuse protection**
* 🔽 Buck converter for regulated 5V output
* ⭐ **Star grounding topology** to eliminate noise
* 🔋 Capacitor banks for voltage stabilization
* ⚠️ Flyback diode for fan protection

---

## 🧠 Software Stack

* Arduino IDE (ESP32 firmware)
* Blynk IoT Platform (cloud dashboard)
* Embedded C/C++
* WiFi + UART communication

---

## 📊 Air Score Index (ASI)

AirIQ computes a **composite air quality score (0–100)** based on:

* Gas concentration
* Dust levels
* Temperature
* Humidity

Lower score → Poor air quality → Fan activates

---

## 🌀 Smart Fan Control Logic

* Fan turns ON when Air Score ≤ 60 for 5 seconds
* Fan turns OFF when Air Score ≥ 75
* Manual override via Blynk app

---

## 🌐 API Endpoint

Local server endpoint:

GET /data

Returns:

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

## 📈 Results

* ⚡ Fan response time: ~5 seconds
* 🔄 Air recovery time: 10–15 minutes
* 📉 Sensor noise: < ±2%
* 🔋 Stable 24/7 operation without resets

---

## 🚀 Future Improvements

* TinyML-based predictive air quality
* PWM soft-start fan control
* CO₂ NDIR sensor integration
* Multi-node mesh network
* Mobile app enhancements

---

## 📄 Research Paper

📘 IEEE Paper:
**“AirIQ: A Multi-Sensor Embedded IoT Platform for Adaptive Indoor Air Quality Monitoring and Intelligent Ventilation Control”**

---

## 👨‍💻 Authors

* Umar Fazil
* Sanjay Rajamani
* Senthamil

Dept. of Electronics Engineering
Madras Institute of Technology (Anna University)

---

## 🏁 Conclusion

AirIQ demonstrates how embedded intelligence, sensor fusion, and robust hardware design can create a scalable and reliable indoor air quality management system.

---

⭐ If you like this project, give it a star!

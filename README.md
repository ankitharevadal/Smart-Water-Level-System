# Smart Water Level Monitoring and Pump Control System

## 📌 Overview
This project is a smart water management system that automatically monitors and controls the water level in a tank.

It uses multiple sensors to ensure accurate readings and safe operation:
- Ultrasonic sensor for level measurement
- Float sensor for safety detection
- Flow sensor for real-time flow monitoring

The system automatically controls a water pump using a relay and displays real-time data on an LCD.

---

## ⚙️ Components Used
- Arduino Uno
- Ultrasonic Sensor (HC-SR04)
- Water Flow Sensor (YF-S201)
- Relay Module (5V)
- DC Water Pump (12V)
- Float Sensor
- LCD Display (16x2 I2C)
- 12V Adapter
- Breadboard & Wires
- Pipe Tubing

---

## 🔧 Working Principle

### Water Level Monitoring
- Ultrasonic sensor measures distance to water surface
- Distance is converted into percentage level

### Float Sensor Logic
- Float ON → water below minimum level
- Float OFF → water above minimum level
- Debouncing used to avoid false triggers

### Pump Control Logic
Pump turns ON when:
- Float sensor is triggered OR
- Water level < 25%

Pump turns OFF when:
- Float sensor is not triggered AND
- Water level > 80%

This prevents rapid switching (hunting effect).

---

## 🌊 Flow Measurement
- Flow sensor generates pulses based on water flow
- Pulses converted into L/min using calibration factor (7.5)
- Typical flow: 2–6 L/min

---

## 📺 LCD Display Output
Example:

Lvl: 72%  F: OFF  
P: OFF    3.2L/m  

- Row 1 → Water level + float status  
- Row 2 → Pump status + flow rate  

---

## 🛡️ Safety Features
- Float sensor prevents overflow
- Minimum hold time prevents rapid switching
- LCD auto-recovers if communication fails

---

## 📸 Circuit Diagram
![Circuit](<img width="599" height="683" alt="image" src="https://github.com/user-attachments/assets/ba67c499-c1ea-4f47-8f12-53353f616858" />
)

---


---

## 💻 Code
Check `sketch_apr26a.ino`

---

## 📄 Report
Full report available in `AM041_AM044_AM047.docs.pdf`

---

## 👨‍💻 Team Members
- Anvith Vegi (PES1UG24AM047)
- Anirudh N (PES1UG24AM041)
- Ankitha Revadala (PES1UG24AM044)

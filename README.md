# 🛡️ Edge AI Security System (IoT Project)

**Module:** COM6017M - Internet of Things  
**Hardware:** Arduino UNO R4 WiFi  
**Status:** ✅ Completed (v3.0)

## 📖 Project Overview
This project is an autonomous security system that leverages **Edge AI** to detect intruders in real-time. Unlike traditional cloud-based alarms, this system processes data locally on the microcontroller to filter sensor noise and classify threat levels, ensuring **zero-latency response** and privacy.

## 🚀 Key Features
- **Edge Computing:** Implements a digital signal processing (DSP) filter and rule-based classification locally.
- **AJAX Web Dashboard:** A zero-flicker, mobile-responsive interface hosted on the ESP32-S3 module.
- **Visual Feedback:** Uses the Arduino R4 LED Matrix to display semantic icons (Heart, Warning, Cross).
- **Data Logging:** Tracks security events in an in-memory CSV log exportable via the web.

## 🛠️ Hardware Requirements
1. **Arduino UNO R4 WiFi** (Renesas RA4M1)
2. **HC-SR04** Ultrasonic Sensor
3. **LED Traffic Light Module** (Red/Yellow/Green)
4. USB-C Power Source

## 🔌 Wiring Logic
| Component | Arduino Pin | Function |
|-----------|-------------|----------|
| **Trig** | D3          | Ultrasonic Pulse |
| **Echo** | D4          | Return Signal |
| **Red LED**| D5         | Intruder Alert |
| **Yel LED**| D6         | Warning State |
| **Grn LED**| D7         | Secure State |

## ⚙️ How it Works
1. **Sense:** The system polls the ultrasonic sensor every 60ms.
2. **Process:** A moving average filter removes noise from the signal.
3. **Classify:** The Edge AI logic determines the state:
   - `SECURE` (>80cm)
   - `WARNING` (20-80cm)
   - `INTRUDER` (<20cm)
4. **Actuate:** Updates the Physical LEDs, Matrix Screen, and Web Server asynchronously.

---
*University Project - 2026*

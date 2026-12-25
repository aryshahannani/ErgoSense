# ErgoSense
## Smart Ergonomic Workstation and Student Health Monitoring System

### 1. Project Overview
ErgoSense is an Arduino-based system designed to help university students maintain healthier study habits. It monitors sitting duration, posture, screen distance and surrounding lighting conditions.

The system provides real-time feedback through LEDs, a vibration motor, a passive buzzer and an OLED display. Sensor readings are also sent to a Node-RED dashboard for monitoring.

### 2. Hardware Components
- Arduino UNO R4 WiFi
- Force-Sensitive Resistor (FSR)
- MPU6050 Accelerometer and Gyroscope
- HC-SR04 Ultrasonic Sensor
- Light-Dependent Resistor (LDR)
- OLED Display
- Yellow LED
- Red LED
- Passive Buzzer
- Vibration Motor
- Resistors and breadboard

### 3. Software and Tools
- Arduino IDE
- Arduino C/C++ 
- Node-RED
- USB Serial Communication

### 4. Pin Configuration

| Component | Arduino Pin |
|---|---|
| FSR | A0 |
| LDR | A1 |
| Yellow LED | D5 |
| Vibration Motor | D6 |
| Red LED | D7 |
| Passive Buzzer | D8 |
| HC-SR04 TRIG | D9 |
| HC-SR04 ECHO | D10 |
| MPU6050 | I2C (SDA/SCL) |
| OLED Display | I2C (SDA/SCL) |

### 5. System Features
- Sitting detection using FSR.
- Posture monitoring using MPU6050.
- Screen distance monitoring using HC-SR04.
- Lighting condition monitoring using LDR.
- Visual and vibration alerts for selected conditions.
- Sitting reminders using a passive buzzer.
- Sensor readings displayed on the OLED and Node-RED dashboard.

### 6. Node-RED Communication
The current prototype uses USB Serial communication to transfer sensor readings from the Arduino to the Node-RED dashboard.

MQTT-based wireless communication using Wi-Fi is planned for future development.

### 7. Current Development Status
This repository contains the current working version of the ErgoSense Arduino source code. Further testing, refinement and communication improvements are part of the ongoing development.

### 8. Repository Contents
- `ErgoSense.ino` – Arduino source code.
- `README.md` – Project information and documentation.
- `Node-RED/` – Node-RED flow export (to be added).
- `Images/` – Circuit schematic and prototype photographs (to be added).

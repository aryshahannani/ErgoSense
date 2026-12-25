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

The current ErgoSense prototype uses USB Serial communication to transfer sensor readings from the Arduino UNO R4 WiFi to the Node-RED dashboard.

The Arduino sends sensor data in JSON format through the serial connection at a baud rate of 9600. Node-RED processes the received data and displays the sensor readings through Dashboard 2.0.

MQTT-based wireless communication using Wi-Fi is planned as a future improvement.

### 7. Current Development Status

The current prototype has successfully integrated the main sensors and output components with the Node-RED dashboard.

Further improvements are still being carried out, particularly in:
- Improving the stability and accuracy of posture readings on the dashboard.
- Refining the Node-RED function nodes and alert conditions.
- Improving the handling of serial data during calibration and power-saving mode.
- Implementing MQTT communication for wireless data transmission.

The uploaded files represent the current development version of the project and may be updated as improvements are made.

### 8. Repository Contents

- `ErgoSense.ino` – Arduino source code.
- `README.md` – Project overview and documentation.
- `Node-RED/flows.json` – Current Node-RED dashboard flow configuration.
- `Images/` – Circuit schematic and prototype photographs (to be added).

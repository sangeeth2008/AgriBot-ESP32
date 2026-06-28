# AgriBot-ESP32

ESP32 Smart Irrigation Robot

## Features
- ESP32 + Blynk control
- 2 BO motors using L298N
- Soil moisture sensing
- Relay-controlled water pump
- Manual mode
- Auto irrigation mode
- Obstacle avoidance mode

## Wiring

| ESP32 | Device |
|-------|--------|
| GPIO27 | L298N IN1 |
| GPIO26 | L298N IN2 |
| GPIO25 | L298N IN3 |
| GPIO33 | L298N IN4 |
| GPIO18 | Relay |
| GPIO34 | Soil Moisture AO |
| GPIO5 | HC-SR04 TRIG |
| GPIO19 | HC-SR04 ECHO |

Power:
- 7.4V Battery -> L298N VIN
- L298N 5V -> ESP32 VIN (only with onboard regulator enabled)
- Common GND required.

Replace the Wi-Fi SSID, password, and Blynk credentials before uploading.

# Smart Parking System using Ultrasonic Sensors

## 📌 Project Overview

This project is an Embedded Systems based Smart Parking System developed using an ESP32 microcontroller.

The system uses ultrasonic sensors to detect whether parking slots are occupied or available.

The project also includes:

- LCD display
- Entry detection
- Exit detection
- LED indicators
- Buzzer alert
- Servo-controlled parking gate
- Wokwi virtual simulation

## 🎯 Objectives

The main objectives of this project are:

1. Detect parking slot occupancy automatically.
2. Display available parking spaces.
3. Detect vehicles at the entrance and exit.
4. Control an automatic parking gate.
5. Provide visual and audio alerts.
6. Demonstrate embedded-system programming without requiring physical hardware.

## 🛠️ Technologies Used

- ESP32
- Arduino Framework
- Embedded C/C++
- Ultrasonic HC-SR04 sensors
- 16x2 I2C LCD
- LEDs
- Buzzer
- Servo motor
- PlatformIO
- VS Code
- Wokwi

## 🔌 System Architecture

```text
                 ESP32
                   |
       +-----------+-----------+
       |           |           |
       ↓           ↓           ↓
 Ultrasonic      LCD        LEDs
  Sensors       Display    Indicators
       |
       ↓
 Parking
 Detection
       |
   +---+---+
   |       |
 Entry    Exit
 Sensor   Sensor
   |       |
   +---+---+
       |
       ↓
 Servo Gate
       |
       ↓
    Buzzer


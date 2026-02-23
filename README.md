# IoT Automatic Pill Dispenser (ESP32)

## 📋 Project Overview
A smart healthcare solution for elderly care that automates medication schedules using an ESP32 and Firebase. 

## ⚙️ Features
- **Real-time Scheduling**: Syncs with Firebase for Morning, Afternoon, and Night doses.
- **Hardware Logic**: Controls 5 gear motors via L298N drivers.
- **Safety Sensors**: Piezo sensor for drop detection and Ultrasonic sensor for hand detection.
- **Waste Sorting**: Servo motor sorts missed pills into specific bins (0°, 60°, 120°).

## 🛠️ Components
- ESP32 DevKit V1
- DS3231 RTC Module
- 3x L298N Motor Drivers
- 5x 100 RPM Gear Motors
- HC-SR04 Ultrasonic Sensor
- MB102 Breadboard Module
- 5v Buzzer
- 3x 1000 MF capacitor
- 1x Piezo Electric Vibration sensor 

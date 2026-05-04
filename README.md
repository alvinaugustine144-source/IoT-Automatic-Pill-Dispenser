![Platform](https://img.shields.io/badge/Platform-ESP32-blue)
![Database](https://img.shields.io/badge/Database-Firebase-orange)
![Language](https://img.shields.io/badge/Language-C++-green)
![Status](https://img.shields.io/badge/Status-Completed-brightgreen)

#IoT-Based Automatic Pill Dispenser (ESP32)
## 🩺 Project Overview
A smart healthcare solution designed to automate medication schedules for elderly patients. This system synchronizes with a Firebase Realtime Database to dispense specific pills at scheduled intervals (Morning, Afternoon, Night). It features a robust hardware-software integration that ensures patient safety through sensor verification and automated missed-dose sorting.

## 🚀 Key Features
Real-time Scheduling: Synchronizes with Firebase to trigger medicine slots exactly as scheduled by the user/caregiver.

Multi-Sensor Verification:

Piezoelectric Sensor: Detects the vibration of a pill falling onto the slope to confirm dispensing.

Ultrasonic Sensor: Detects a hand within a 7-8cm range to confirm the patient has physically taken the medicine.

Automated Waste Management: If a dose is missed, a Servo motor rotates to a specific angle (0°, 60°, or 120°) based on the time category to sort the pill into a "Missed" bin.

Dual-Stage Alarms: A buzzer sounds at the 10-second and 20-second marks if the ultrasonic sensor does not detect the user.

## 🛠️ Hardware Stack
Microcontroller: ESP32 DevKit V1.

Motor Drivers: 3x L298N Drivers.

Actuators: 5x 100 RPM Gear Motors + 1x MG995/SG90 Servo.

Sensors: HC-SR04 Ultrasonic, Piezo vibration sensor.

Clock: DS3231 RTC Module for offline time persistence.

## 💻 Software Implementation
The system is programmed in C++ (Arduino framework) and utilizes the following libraries:


FirebaseESP32: To manage real-time communication with the database.

WiFiManager: To allow users to configure WiFi settings via a mobile hotspot portal.

RTClib: To interface with the DS3231 module.

🔧 How to Use
Connect the ESP32 to power; the WiFiManager will open a portal named Pill-Dispenser-Setup if no WiFi is saved.

Set the medication schedule in the Firebase Web App.

The system will automatically dispense pills at the set time and update the status to TAKEN or MISSED in the database.

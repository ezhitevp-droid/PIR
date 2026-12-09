# ESP32 PIR Motion Detection with Buzzer and Mobile Notification

## Project Overview
This project implements an IoT-based security alert system using an ESP32 and PIR motion sensor. When movement is detected, the system activates a buzzer and sends a real-time Telegram notification to the user's mobile phone.

## Components Used
- ESP32 Development Board
- PIR Motion Sensor (HC-SR501)
- Buzzer
- Wokwi Simulator
- Telegram Bot API

## Technologies Used
- Embedded C++
- Arduino IDE
- ESP32 Wi-Fi
- Telegram Bot API
- IoT

## Working Principle
1. ESP32 connects to Wi-Fi.
2. PIR sensor continuously monitors movement.
3. When movement is detected, the buzzer activates.
4. ESP32 sends an alert through the Telegram Bot API.
5. The user receives a notification on their smartphone.
6. When movement stops, the buzzer switches off.

## Applications
- Smart home security
- Intruder detection
- Office security monitoring
- IoT-based surveillance
- Restricted-area monitoring

## Expected Outcome
A functional IoT security system that provides local audio alerts and remote mobile notifications whenever motion is detected.

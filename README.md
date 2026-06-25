# Embedded Fault-Tolerant Temperature Monitoring System

## Overview
An ESP32-based embedded system that continuously monitors temperature using dual DS18B20 sensors. The system detects sensor faults, predicts temperature trends, displays real-time data on an OLED screen, and automatically shuts down the motor when unsafe temperatures are detected.

## Features
- Dual sensor redundancy
- Sensor fault detection
- Temperature monitoring
- Automatic relay-based motor shutdown
- OLED display
- Buzzer alerts

## Hardware Used
- ESP32
- DS18B20 Temperature Sensors
- SSD1306 OLED Display
- Relay Module
- Buzzer

## Software Used
- Arduino IDE
- Embedded C/C++
- GitHub

## Repository Structure
```
Code/
 └── main.ino

GIT_REPORT.pdf

README.md
```

## Future Improvements
- IoT monitoring
- Cloud data logging
- Mobile application support
- Advanced predictive maintenance

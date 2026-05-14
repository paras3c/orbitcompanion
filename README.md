# Space Mission Companion

Space Mission Companion is a portable handheld space dashboard built using the M5StickC Plus2 and ESP32. The project transforms a compact embedded device into a miniature mission console capable of displaying real-time space information through online APIs and an interactive user interface.

The system integrates Wi-Fi connectivity, live data retrieval, button-based navigation, and a multi-page display experience optimized for the M5StickC Plus2.

## Features

- NASA Astronomy Picture of the Day (APOD) title retrieval
- International Space Station (ISS) location tracking
- Astronaut count currently in space
- Animated radar interface
- Battery monitoring
- Wi-Fi signal monitoring
- Device uptime display
- Boot animation
- Interactive page navigation
- Manual and automatic data refresh

## Hardware Requirements

- M5StickC Plus2
- ESP32-PICO-V3-02
- USB-C cable
- Wi-Fi connection

## Software Requirements

- Arduino IDE
- ESP32 Board Package
- M5Unified
- ArduinoJson
- WiFi Library
- HTTPClient

## Project Structure

text space-mission-companion/ │ ├── SpaceMissionCompanion.ino ├── README.md ├── images/ ├── docs/ └── LICENSE 

## Pages Included

1. NASA APOD Information
2. ISS Tracking
3. Radar Interface
4. Astronaut Counter
5. System Uptime
6. Mission Status Dashboard

## How It Works

The device connects to a wireless network and retrieves live information from external APIs. Retrieved data is parsed and displayed through multiple pages that users can navigate using physical buttons on the M5StickC Plus2.

The interface provides a compact and portable mission dashboard experience designed for experimentation, education, and space-themed embedded applications.

## Future Improvements

- Rocket launch countdown integration
- Satellite pass prediction
- Space weather monitoring
- CubeSat telemetry mode
- Additional mission data sources
- AI-assisted mission notifications

## Author

Siddhartha Rajbongshi

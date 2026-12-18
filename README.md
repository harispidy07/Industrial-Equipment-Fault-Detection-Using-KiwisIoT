# Industrial Equipment Fault Detection Using KiwisIoT

## About the Project

The **Industrial Equipment Fault Detection System** is an IoT-based monitoring project designed to detect abnormal vibration activity in industrial equipment using an ESP8266 NodeMCU and SW-420 vibration sensor.

The SW-420 sensor detects mechanical vibration and sends digital signals to the ESP8266. The controller counts vibration events, calculates vibration activity, and compares the detected activity against a configurable threshold.

When vibration activity exceeds the configured threshold, the system generates a VIBRATION ALERT and sends the monitoring information to the KiwisIoT platform through Wi-Fi.

Users can remotely monitor vibration events and equipment status through the KiwisIoT dashboard.

## Features

- Real-time vibration event monitoring.
- Abnormal vibration activity detection.
- Configurable vibration threshold.
- Vibration activity calculation in events per minute.
- Equipment status monitoring (NORMAL / VIBRATION ALERT).
- ESP8266-based data processing.
- Wireless data transmission through Wi-Fi.
- Cloud-based monitoring using KiwisIoT.

## Hardware Components

- ESP8266 NodeMCU
- SW-420 Vibration Sensor Module
- Connecting wires
- Suitable power supply
- Industrial equipment or motor for testing

## Circuit Connections

### SW-420 Vibration Sensor

| SW-420 Module | ESP8266 NodeMCU        |
| ------------- | ---------------------- |
| VCC           | Suitable module supply |
| GND           | GND                    |
| DO            | D5                     |

The SW-420 sensor should be mounted securely on a stationary part of the equipment to detect vibration activity.

**Important:** Check the sensor module's output voltage before connecting it to the ESP8266. Its GPIO pins operate at 3.3V logic and are not 5V tolerant.

## KiwisIoT Dashboard

The project uses KiwisIoT to visualize vibration monitoring information.

The dashboard is configured with the following channels:

| Channel | Parameter                          | Data Type |
| ------- | ---------------------------------- | --------- |
| 0       | Vibration Event Count              | Numeric   |
| 1       | Vibration Activity (Events/Minute) | Numeric   |
| 2       | Equipment Monitoring Status        | String    |

The ESP8266 periodically sends the collected information to the configured KiwisIoT channels through Wi-Fi.

## How It Works

The SW-420 vibration sensor detects mechanical vibration and generates digital output signals.

The ESP8266 reads these signals and counts valid vibration events during a 10-second monitoring interval.

The system calculates vibration activity using the formula:

**Vibration Activity (events/min) = (Vibration Events / Monitoring Time in Seconds) × 60**

The detected event count is compared against a configurable threshold. In the example implementation, the threshold is 20 vibration events per 10 seconds.

When the count exceeds the threshold, the equipment status changes to VIBRATION ALERT. Otherwise, the status remains NORMAL.

The ESP8266 sends the vibration event count, calculated vibration activity, and equipment status to the KiwisIoT dashboard.

## Software Requirements

- Arduino IDE
- ESP8266 Board Package
- KiwisIoT Library
- Wi-Fi connection

## Applications

- Industrial equipment vibration monitoring.
- Motor and pump monitoring prototypes.
- Manufacturing equipment monitoring.
- Workshop machinery monitoring.
- Basic industrial condition-monitoring demonstrations.
- IoT-based maintenance monitoring projects.

## Future Improvements

- Add DS18B20 temperature monitoring.
- Integrate motor current monitoring.
- Add calibrated vibration measurement.
- Store historical vibration data.
- Develop maintenance notification features.
- Implement advanced predictive maintenance analytics.

## Disclaimer

This project is an educational IoT prototype. The SW-420 sensor detects digital vibration events and does not measure vibration acceleration, velocity, or displacement.

A VIBRATION ALERT indicates that the configured event-count threshold has been exceeded. It does not confirm a specific mechanical fault or diagnose bearing damage, shaft misalignment, or imbalance.

The threshold must be calibrated for the actual equipment. This prototype is not a certified industrial fault-detection or machine-protection system and should not replace professional inspections or industrial safety equipment.

## Project Tutorial

For the complete project tutorial, circuit connections, implementation procedure, and Arduino code, visit:

[Industrial Equipment Fault Detection Using KiwisIoT – Hackster.io](https://www.hackster.io/harispidy07/industrial-equipment-fault-detection-using-kiwisiot-c97f2a)

## Useful KiwisIoT Links

- **KiwisIoT Website:** [https://kiwisiot.in/](https://kiwisiot.in/)
- **KiwisIoT Example Projects:** [https://github.com/Kiwistron/KiwisIoT-Projects](https://github.com/Kiwistron/KiwisIoT-Projects)

The KiwisIoT library is included in the GitHub repository.

---

**Developed using ESP8266 and KiwisIoT.**

Thanks for checking out this project! Feel free to explore, learn, and build your own IoT-based industrial monitoring applications. 🚀

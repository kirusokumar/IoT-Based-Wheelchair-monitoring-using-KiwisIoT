# IoT-Based Wheelchair Monitoring Using KiwisIoT

## About the Project

The IoT-Based Wheelchair Monitoring System is an assistive technology prototype developed using ESP8266 NodeMCU, an HC-SR04 ultrasonic sensor, a buzzer, and the KiwisIoT platform.

The system detects obstacles in front of the wheelchair by measuring the distance between the wheelchair and nearby objects. When an obstacle is detected within the configured distance, the buzzer generates an audible warning to alert the user.

The ESP8266 also sends the measured obstacle distance and detection status to the KiwisIoT dashboard through Wi-Fi, allowing users to monitor the system remotely.

## Features

- Real-time obstacle distance measurement.
- Automatic obstacle detection.
- Audible buzzer warning.
- Configurable obstacle detection threshold.
- Wireless data transmission using ESP8266.
- Remote monitoring through the KiwisIoT dashboard.

## Hardware Components

| Component | Description |
|---|---|
| ESP8266 NodeMCU | Main microcontroller |
| HC-SR04 Ultrasonic Sensor | Measures distance to obstacles |
| Active Buzzer | Provides audible alerts |
| Resistors | Echo signal voltage divider |
| Jumper Wires | Hardware connections |
| USB Cable | Programming and power supply |

## Software and Libraries

- Arduino IDE
- ESP8266 Board Package
- KiwisIoT Arduino Library

## Circuit Connections

### HC-SR04 Ultrasonic Sensor to ESP8266

| HC-SR04 Pin | ESP8266 NodeMCU |
|---|---|
| VCC | 5V |
| GND | GND |
| TRIG | D5 |
| ECHO | D6 through voltage divider |

### Buzzer to ESP8266

| Buzzer Connection | ESP8266 NodeMCU |
|---|---|
| Control Input | D7 |
| GND | GND |

Use a suitable transistor driver if the buzzer requires more current than the ESP8266 GPIO can safely provide.

**Important:** The HC-SR04 Echo output can be 5V. Use a voltage divider to reduce it to a safe 3.3V logic level before connecting it to the ESP8266. Check the NodeMCU power and GPIO requirements before wiring.

## KiwisIoT Dashboard

The ESP8266 sends obstacle monitoring information to the KiwisIoT platform using the configured Topic ID.

The dashboard uses the following channel mapping:

| Channel | Data | Description |
|---|---|---|
| 0 | Obstacle Distance (cm) | Measured distance to nearby objects |
| 1 | Obstacle Status | Obstacle Detected, No Obstacle, or Sensor Error |

The dashboard allows users to monitor obstacle distance and detection status remotely.

## How It Works

The HC-SR04 ultrasonic sensor sends ultrasonic waves toward nearby objects. When the waves hit an object, they are reflected back to the sensor.

The ESP8266 measures the Echo signal duration and calculates the distance using the speed of sound.

When an obstacle is detected within the configured 100 cm threshold, the ESP8266 activates the buzzer and updates the obstacle status. When no obstacle is detected within the threshold, the buzzer turns OFF.

The ESP8266 sends the distance and obstacle status to KiwisIoT through Wi-Fi. Users can view the latest monitoring values on the dashboard.

## Applications

- Wheelchair obstacle awareness prototypes.
- Assistive technology demonstrations.
- Indoor mobility monitoring experiments.
- IoT-based accessibility projects.
- Educational obstacle detection systems.

## Future Improvements

- Multiple ultrasonic sensors for wider obstacle coverage.
- GPS-based wheelchair location monitoring.
- Tilt detection using an accelerometer.
- Emergency SOS button integration.
- Advanced caregiver monitoring dashboard.
- Additional safety and alert features.

## Disclaimer

This project is an educational monitoring prototype. It is not a certified wheelchair safety system or an autonomous obstacle-avoidance controller. It does not control wheelchair movement or guarantee collision prevention.

Ultrasonic sensors may not reliably detect every object, depending on its shape, surface, angle, and position. This prototype must not replace existing wheelchair safety features or safe operating practices.

## Project Tutorial

Read the complete project tutorial on Hackster.io:

[IoT-Based Wheelchair Monitoring Using KiwisIoT](https://www.hackster.io/kirusokumar/iot-based-wheelchair-monitoring-using-kiwisiot-e55d8a)

## Explore KiwisIoT

- **Website:** https://kiwisiot.in/
- **Login:** https://kiwisiot.in/login
- **ESP8266 Code Upload Guide:** https://kiwisiot.in/blog/how-to-upload-code-in-esp8266-2
- **Example Projects:** https://github.com/Kiwistron/KiwisIoT-Projects/

---

If you find this project useful, consider giving the repository a ⭐ on GitHub.

Feel free to explore, modify, and improve this project for your own IoT-based assistive technology applications!
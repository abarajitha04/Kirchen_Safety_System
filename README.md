# Kitchen Safety Monitoring System using ESP32

A real-time embedded system that monitors kitchen safety parameters using an ESP32 microcontroller and environmental sensors. The system alerts users of gas leaks, fire hazards, water spillage, and abnormal temperature or humidity levels via tiered LED and buzzer signals.

## Technologies Used

- **ESP32** microcontroller
- **Sensors:**
  - DHT11 (Temperature & Humidity)
  - MQ135 (Air Quality/Gas)
  - Flame Sensor (Fire detection)
  - Rain Sensor (Water leak detection)
- **Actuators:**
  - RGB LEDs
  - Buzzer
- **Language:** Arduino C/C++
- **Tools:** Arduino IDE, Proteus (for simulation)

## Features

- Real-time monitoring of environmental conditions
- Multi-sensor data fusion and risk classification
- Tiered alert levels: Safe, Low, Medium, High
- Visual alerts using color-coded LEDs
- Audible alerts using buzzer patterns
- Cost-effective (under ₹1000), compact, and modular design
  
## Danger Levels

| Danger Level | Indicators                  | Action                   |
|--------------|-----------------------------|--------------------------|
| Safe         | Green LED                   | No alert                 |
| Low Risk     | Yellow LED, slow buzzer     | Caution                  |
| Medium Risk  | Red LED, fast buzzer        | Warning                  |
| High Risk    | Red LED, continuous buzzer  | Emergency                |

## System Architecture

The ESP32 continuously reads data from all sensors and determines the safety level based on pre-set thresholds. It then activates the appropriate LED and buzzer alert.

## Future Enhancements

- IoT integration for remote monitoring via mobile apps or cloud dashboards
- LCD/TFT display for live sensor data
- Battery/solar-powered backup
- AI-based predictive fire risk alerts

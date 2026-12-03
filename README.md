# Ultrasonic Smart Parking Assistance and Proximity Alert System using ATmega328P

\<p align="center">   \<strong>An embedded-system-based parking assistance solution using ultrasonic distance measurement and real-time proximity alerts.\</strong> \</p>

\<p align="center">   ![Platform]\([https://img.shields.io/badge/Platform-ATmega328P-blue](https://img.shields.io/badge/Platform-ATmega328P-blue))   ![Language]\([https://img.shields.io/badge/Language-Arduino%20C%2B%2B-orange](https://img.shields.io/badge/Language-Arduino%20C%2B%2B-orange))   ![Simulation]\([https://img.shields.io/badge/Simulation-Wokwi-purple](https://img.shields.io/badge/Simulation-Wokwi-purple))   ![Domain]\([https://img.shields.io/badge/Domain-Embedded%20Systems-green](https://img.shields.io/badge/Domain-Embedded%20Systems-green))   ![License]\([https://img.shields.io/badge/License-MIT-lightgrey](https://img.shields.io/badge/License-MIT-lightgrey)) \</p>

---

## 1. Project Overview

Parking in restricted spaces can be challenging, particularly when the driver has limited visibility of nearby obstacles. Accurate distance measurement and timely alerts can help reduce the risk of accidental collisions during parking.

This project presents an **Ultrasonic Smart Parking Assistance and Proximity Alert System using ATmega328P**. The system uses an ultrasonic sensor to measure the distance between a vehicle and a nearby obstacle. The measured distance is processed by the microcontroller and displayed on a 16×2 LCD.

A three-colour LED indication system provides visual feedback about the proximity of the obstacle. An audio alert system generates different alert patterns depending on the measured distance.

The project is developed and tested using the Wokwi online electronics simulator, allowing the circuit and embedded software to be tested without requiring physical hardware.

## 2. Project Objectives

- Develop an ultrasonic-based distance measurement system.
- Interface an ultrasonic sensor with the ATmega328P-based controller.
- Display real-time distance readings on a 16×2 LCD.
- Implement multiple proximity detection levels.
- Provide visual alerts using three LEDs.
- Generate different audio alert patterns based on obstacle distance.
- Simulate and verify the complete system using Wokwi.

## 3. Hardware Components

| Component                   | Purpose                                           |
| --------------------------- | ------------------------------------------------- |
| ATmega328P-based controller | Processes sensor readings and controls the system |
| Ultrasonic sensor           | Measures the distance to nearby obstacles         |
| 16×2 LCD                    | Displays distance and parking status              |
| Green LED                   | Indicates a safe distance                         |
| Yellow LED                  | Indicates a caution condition                     |
| Red LED                     | Indicates warning and critical conditions         |
| Piezo buzzer                | Generates proximity alerts                        |
| Connecting wires            | Establishes electrical connections                |

## 4. System Architecture

The system follows a sensor-to-controller-to-alert architecture.

1. The ultrasonic sensor measures the distance to an obstacle.
2. The controller calculates the distance using the measured echo pulse duration.
3. The measured distance is classified into one of four parking conditions.
4. The appropriate LED is activated.
5. The LCD displays the distance and current parking status.
6. The audio alert system generates an appropriate alert pattern.

### 4.1 System Block Diagram

```text
        ULTRASONIC SENSOR
                |
                |
          Distance Data
                |
                v
        ATmega328P Controller
                |
       +--------+--------+
       |        |        |
       v        v        v
      LCD      LEDs    Audio Alert
     16x2    G/Y/R     System
       |        |        |
       +--------+--------+
                |
        Parking Assistance
          and Proximity
              Alerts
```

## 5. Circuit Connections

The following pin assignments are taken from the actual Wokwi sketch.

### 5.1 Ultrasonic Sensor

| Sensor Pin | Controller Pin |
| ---------- | -------------- |
| TRIG       | D2             |
| ECHO       | D3             |

### 5.2 LED and Audio Connections

| Component          | Controller Pin |
| ------------------ | -------------- |
| Green LED          | D4             |
| Yellow LED         | D5             |
| Red LED            | D6             |
| Audio alert output | D7             |

### 5.3 LCD Connections

The 16×2 LCD is interfaced using the LiquidCrystal library.

| LCD Signal | Controller Pin |
| ---------- | -------------- |
| RS         | D8             |
| EN         | D9             |
| D4         | D10            |
| D5         | D11            |
| D6         | D12            |
| D7         | D13            |

## 6. Working Principle

### 6.1 Ultrasonic Distance Measurement

The ultrasonic sensor measures distance by transmitting an ultrasonic pulse and measuring the time taken for the reflected pulse to return.

The controller generates a 10-microsecond trigger pulse and measures the echo duration.

The distance is calculated using:

**Distance = (Echo Duration × Speed of Sound) / 2**

The speed of sound used in the implementation is approximately 0.0343 cm per microsecond.

The division by two accounts for the outgoing and returning travel paths of the ultrasonic wave.

The sensor measurement has a timeout of 30 milliseconds. If no echo is received, the system enters the NO_ECHO condition.

### 6.2 Proximity Classification

The measured distance is classified into four operating conditions.

| Condition | Distance                 | LED Indication |
| --------- | ------------------------ | -------------- |
| SAFE      | Above 100 cm             | Green          |
| CAUTION   | Above 50 cm up to 100 cm | Yellow         |
| WARNING   | Above 20 cm up to 50 cm  | Red            |
| CRITICAL  | 20 cm or below           | Red            |

If no echo is received, the LCD displays a sensor-checking message.

### 6.3 Visual Alert System

The three LEDs provide an immediate indication of obstacle proximity.

- Green LED: The obstacle is at a safe distance.
- Yellow LED: The obstacle is approaching the caution range.
- Red LED: The obstacle has entered the warning or critical range.

### 6.4 Audio Alert System

The audio alert changes according to the detected proximity condition.

| Condition | Audio Behaviour           |
| --------- | ------------------------- |
| SAFE      | No alert                  |
| CAUTION   | Slow intermittent alert   |
| WARNING   | Faster intermittent alert |
| CRITICAL  | Continuous 2000 Hz tone   |
| NO_ECHO   | No alert                  |

The alert interval is controlled using the `millis()` function, allowing the main loop to continue executing without blocking delays for audio patterns.

## 7. LCD Display and System Status

The LCD displays the measured distance and the corresponding parking condition.

The display supports the following messages:

| Condition | LCD Status      |
| --------- | --------------- |
| SAFE      | Status: SAFE    |
| CAUTION   | Status: CAUTION |
| WARNING   | Status: WARNING |
| CRITICAL  | STOP! TOO CLOSE |
| NO_ECHO   | Sensor checking |

During startup, the LCD displays:

```text
SMART PARKING
ATmega328P
```

After the startup sequence, the display switches to real-time distance and status information.

## 8. Software Implementation

The project is implemented using Arduino C/C++.

The software is divided into functional sections:

| Function             | Responsibility                                    |
| -------------------- | ------------------------------------------------- |
| `measureDistance()`  | Measures echo duration and calculates distance    |
| `classifyDistance()` | Determines the current proximity condition        |
| `controlLEDs()`      | Controls the three LED indicators                 |
| `controlBuzzer()`    | Generates proximity-dependent audio alerts        |
| `displayLCD()`       | Displays distance and system status               |
| `setup()`            | Initialises pins, LCD and serial communication    |
| `loop()`             | Executes periodic measurements and system control |

### 8.1 Measurement Timing

The system performs a distance measurement every 100 milliseconds.

Serial communication is configured at 9600 baud for monitoring distance readings.

### 8.2 Control Flow

```text
          START
            |
            v
      Initialise Pins
       and LCD Display
            |
            v
      Trigger Ultrasonic
           Sensor
            |
            v
       Measure Echo
         Duration
            |
            v
      Calculate Distance
            |
            v
      Classify Distance
            |
      +-----+------+
      |     |      |
      v     v      v
     SAFE CAUTION WARNING
                   |
                   v
                CRITICAL
            |
            v
      Update LED Status
            |
            v
       Update LCD
            |
            v
      Control Audio Alert
            |
            v
      Repeat Measurement
```

## 9. Wokwi Simulation

The entire project is initiated and simulated using Wokwi.

Wokwi allows the embedded circuit and Arduino program to be tested in a virtual environment.

### Live Simulation

[**Open the Ultrasonic Smart Parking Wokwi Project**](https://wokwi.com/projects/479794290477446145)

### Simulation Verification

The simulation is intended to verify:

- Ultrasonic distance measurement.
- LCD distance display.
- Correct LED indication for each distance range.
- Audio alert behaviour under different proximity conditions.
- System response when no echo is received.
- Continuous operation of the main control loop.

### Simulation Screenshot

Add your actual Wokwi simulation screenshot to the `images` directory using the filename `wokwi-simulation.png`.



## 10. Repository Structure

```text
Ultrasonic-Smart-Parking-System/
│
├── src/
│   └── sketch.ino
│
├── simulation/
│   ├── diagram.json
│   ├── wokwi.toml
│   └── libraries.txt
│
├── images/
│   └── wokwi-simulation.png
│
├── README.md
│
└── LICENSE
```

The Wokwi simulation files should be copied from the original project. Include `wokwi.toml` and `libraries.txt` only if they are present or required by your project.

## 11. Applications

- Vehicle parking assistance.
- Garage parking systems.
- Obstacle proximity detection.
- Automated parking demonstrations.
- Embedded-system learning and experimentation.
- Ultrasonic sensor interfacing applications.

## 12. Future Scope

The project can be extended with the following improvements:

1. Add multiple ultrasonic sensors to monitor different sides of a vehicle.
2. Introduce wireless monitoring through Bluetooth or Wi-Fi.
3. Add a mobile application for remote distance monitoring.
4. Implement adaptive alert intervals based on vehicle movement.
5. Integrate a camera-based parking assistance system.
6. Develop a physical prototype using an ATmega328P-based board.
7. Add parking slot availability monitoring and indication.

## 13. Conclusion

The Ultrasonic Smart Parking Assistance and Proximity Alert System demonstrates the application of embedded systems in vehicle parking assistance.

By integrating ultrasonic distance measurement, an ATmega328P-based controller, an LCD, LED indicators and audio alerts, the system provides real-time information about nearby obstacles.

The Wokwi simulation provides a convenient environment for developing and testing the circuit and embedded software. The project demonstrates practical concepts involving sensor interfacing, microcontroller programming, distance measurement and real-time alert generation.

## 14. References

1. [Wokwi Electronics Simulator](https://wokwi.com/)
2. [Arduino Documentation](https://docs.arduino.cc/)
3. [Microchip ATmega328P Documentation](https://www.microchip.com/en-us/product/ATmega328P)
4. [LiquidCrystal Library Documentation](https://docs.arduino.cc/libraries/liquidcrystal/)
5. [Wokwi Documentation](https://docs.wokwi.com/)

---

\<p align="center">
&#x20; \*\*Developed as an Embedded Systems Project\*\*
\</p>

\<p align="center">
&#x20; Designed, programmed and simulated using Wokwi and Arduino C/C++.
\</p>

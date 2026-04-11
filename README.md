# 🦽 IoT-Based Smart Wheelchair for Disabled People

An assistive robotics system that enables physically challenged users to control a wheelchair using **eye blink detection**, with additional safety and IoT features like **obstacle avoidance** and **GPS-based emergency tracking**.



##  Overview

This project presents a **low-cost smart wheelchair prototype** that integrates:

*  Eye-blink based control (Computer Vision)
*  Embedded system using ESP32
*  IoT-based monitoring using Blynk
*  GPS tracking for emergency situations
*  Ultrasonic obstacle detection for safety

Due to hardware cost constraints, **eye-blink detection is implemented using a laptop webcam**, making the system modular and scalable.

## Diagram
![System Architecture Diagram](diagram.png)



##  Control Mechanism (Eye Blink Logic)

| Blink Pattern      | Action        |
| ------------------ | ------------- |
| 1 Blink            | Move Forward  |
| 2 Blinks           | Move Backward |
| 3 Blinks           | Turn Left     |
| 4 Blinks           | Turn Right    |
| No Blink (≥ 5 sec) | Stop          |

 This multi-blink approach reduces false triggers and improves usability.

##  Technologies Used

###  Software

* Python (OpenCV, dlib)
* Embedded C (Arduino IDE)
* Serial Communication

###  Hardware

* ESP32
* Ultrasonic Sensor (HC-SR04)
* GPS Module (NEO-6M)
* Motor Driver (L298N or similar)
* Joystick Module
* DC Motors + Wheels
* Laptop Webcam (for vision input)


##  Setup Instructions

###  1. Python Setup (Laptop)

```bash
pip install opencv-python dlib scipy pyserial
```

Download:

* `shape_predictor_68_face_landmarks.dat`

Update COM port in code:

```python
ser = serial.Serial('COM3', 9600)
```

---

###  2. ESP32 Setup

* Open `.ino` file in Arduino IDE
* Install required libraries:

  * TinyGPS
* Select board: ESP32
* Upload code

---

###  3. Hardware Connections

* Ultrasonic → GPIO pins
* Motor driver → GPIO pins
* GPS → UART
* Button → GPIO input
* Power → External battery




##  Limitations

* Requires external laptop (not fully embedded)
* Blink detection affected by lighting conditions
* GPS accuracy reduced indoors
* Prototype motors not suitable for real wheelchair load


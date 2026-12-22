# Otto-Inspired Biped Robot

Built and programmed an Otto-inspired biped robot capable of walking, obstacle detection, and interactive movements as part of a robotics project.

![Otto Biped Robot](otto_robot.jpeg)

## Technologies Used
- **Microcontroller:** Arduino Nano
- **Sensors:** HC-SR04 Ultrasonic Sensor
- **Actuators:** 4× Micro Servo Motors (SG90 / MG90S)
- **Programming:** Embedded C/C++ (Arduino IDE)
- **Mechanical Structure:** 3D-Printed Frame & Feet

## Key Highlights
- Developed a bipedal robot with four-servo locomotion
- Integrated ultrasonic sensing for obstacle detection and environmental awareness
- Programmed walking, turning, dancing, and gesture-based movements
- Calibrated servo motions (`trimYL`, `trimYR`, `trimRL`, `trimRR`) to improve balance and stability
- Assembled and tested the robot using low-cost and open-source hardware


<img width="360" height="640" alt="ottoo gif" src="https://github.com/user-attachments/assets/d683452c-779b-4c98-8be4-65b379181cbd" />



## Pinout / Wiring

| Component | Arduino Nano Pin |
| :--- | :--- |
| Left Leg Servo (`YL`) | `D2` |
| Right Leg Servo (`YR`) | `D3` |
| Left Foot Servo (`RL`) | `D4` |
| Right Foot Servo (`RR`) | `D5` |
| Ultrasonic `TRIG` | `D8` |
| Ultrasonic `ECHO` | `D9` |

## Code
- [`otto_biped_robot.ino`](otto_biped_robot.ino) — Main Arduino sketch with servo calibration, walking, turning, obstacle avoidance, dance, and gesture routines.

## Author
**Ruturaj Wagholikar** — Final-Year B.Tech Automation & Robotics Engineering Student  
[GitHub](https://github.com/rwagholikar) • [LinkedIn](https://www.linkedin.com/in/ruturaj-wagholikar-51a74128b)

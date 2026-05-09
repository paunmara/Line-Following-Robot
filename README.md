# Autonomous PID Line-Follower Robot 🤖🏆
**Award-Winning Project @ Automovio Hackathon 2026**

This repository contains the source code for an autonomous robot developed and awarded during the **Automovio 2026 Hackathon**. The robot is engineered for precision navigation using PID control and advanced probabilistic decision-making strategies.

---

## 🌟 Key Features

*   **PID Control System:** Implements a Proportional-Derivative (PD) algorithm ($K_p=0.08, K_d=0.8$) to ensure smooth trajectory corrections and high-speed stability.
*   **Epsilon-Greedy Algorithm ($\epsilon$-greedy):** Features a reinforcement learning-inspired exploration strategy. At intersections, the robot has a 20% probability ($\epsilon = 0.2$) to execute a random "exploration" turn, preventing it from getting stuck in deterministic loops.
*   **Obstacle Avoidance:** Real-time distance monitoring using ultrasonic sensors with a pre-programmed "backup and bypass" maneuver sequence.
*   **Loop Breaker Logic:** Intelligent counter-based system that monitors repetitive turns to detect and escape infinite maze loops.
*   **Visual Telemetry:** Integrated NeoPixel LED system for real-time state debugging:
    *   **Green:** Standard PID line following.
    *   **Blue:** Disciplined turn (Exploitation).
    *   **White:** Random turn (Exploration/$\epsilon$-action).
    *   **Red:** Obstacle detected.

---

## 🛠️ Hardware Stack

*   **Microcontroller:** Arduino (Atmega328P)
*   **Sensors:** 5-channel IR Reflectance Sensor, HC-SR04 Ultrasonic Sensor.
*   **Actuators:** Dual DC Motors with PWM speed control.
*   **Power:** L298N / Dual Bridge Driver.

---

## 🧠 Algorithmic Approach

### 1. Line Tracking (PID)
The robot calculates the error based on the sensors' position relative to the line and applies a correction:
$$Correction = (K_p \times error) + (K_d \times (error - lastError))$$

### 2. Decision Making ($\epsilon$-Greedy)
To solve the pathfinding challenge, the robot balances two states:
*   **Exploitation (80%):** Follows the optimal/learned path.
*   **Exploration (20%):** Takes a random direction to discover new routes.

---

## 🏆 Recognition & Development Process
*   **Development Cycle:** 2 weeks of initial prototyping, sensor calibration, and algorithm design.
*   **The Sprint:** 8-hour live hackathon session focused on real-time code optimization and adapting to track conditions.
*   **Result:** Awarded **Honorable Mention** at **Automovio Hackaton 2026**.

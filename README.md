# C++ PID Controller

![C++](https://img.shields.io/badge/C++-17-red)
![Platform](https://img.shields.io/badge/Platform-ESP32%20%7C%20ROS2-blue)
![Status](https://img.shields.io/badge/Status-Active-brightgreen)
![Ubuntu](https://img.shields.io/badge/Ubuntu-22.04-purple)

The PID controller I wrote in C++ as the control core for my drone project. I separated it from the hardware early on so I could test and tune the math before touching anything physical. Turned out to be a good call.

> **Used in production:** This exact class runs inside the ROS2 face tracking drone, correcting yaw, altitude and distance 30 times per second.

---

## Used In

| Project | What it controls |
|---------|-----------------|
| [Stealth Quadcopter — ROS2 + Gazebo](https://github.com/kryptonus/Drone-Projekt) | Yaw, altitude, forward/back at 30Hz |
| ESP32 Hardware FC *(in progress)* | Full attitude control at 500Hz on FreeRTOS |

---

## Why a Separate Repo

Debugging PID on a flying drone is a nightmare. So I pulled the algorithm into its own class, ran it in a simulation loop, and only moved it to the drone once the math checked out. Saved a lot of headaches.

Also means the same class works in ROS2, on a bare ESP32, or anywhere else — zero dependencies on any framework.

---

## How it Works

```
Setpoint (target position)
        ↓
  error = Setpoint - Current Value
        ↓
  P term → kp * error              (immediate correction)
  I term → ki * ∫error dt          (kills steady-state drift)
  D term → kd * d(error)/dt        (dampens overshoot)
        ↓
  Anti-windup clamp on integral
        ↓
  Output → motor correction / position command
```

---

## Features

- Clean C++ class — no global state, no framework dependencies
- Anti-windup integral clamping — without this the drone keeps drifting after correction
- Simulation loop included — tune Kp, Ki, Kd before touching hardware
- Portable — already running in ROS2 Humble, next target is FreeRTOS/ESP32 at 500Hz

---

## Quickstart

```bash
g++ main.cpp -o pid_sim
./pid_sim
```

Runs a 40-step simulation where the controller drives output toward a target setpoint. Tweak the gains in `main.cpp` and watch how the response changes — good way to understand what each term actually does.

---

## Roadmap

- [x] Core PID algorithm (P, I, D)
- [x] Anti-windup integral clamping
- [x] Simulation loop for tuning
- [x] Integrated into ROS2 drone node
- [x] Port to ESP32 / FreeRTOS at 500Hz
- [ ] Real sensor input (MPU6050 — hardware arriving soon)
- [ ] Real-time Serial Plotter visualization

---

## Related

- [Stealth Quadcopter — Drone-Projekt](https://github.com/kryptonus/Drone-Projekt) — the full drone project this feeds into

---

**Author:** Vaishnav Vinod — IEB, TH Mannheim  
**Focus:** Defense, Autonomous Systems, Embedded Systems

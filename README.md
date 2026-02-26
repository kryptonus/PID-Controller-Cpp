# C++ PID Controller (Simulation Module)

## Project Overview
This repository contains the core Proportional-Integral-Derivative (PID) control algorithm for my autonomous ESP32 drone project. 

Before deploying to physical hardware, I isolated the PID logic into a standard, encapsulated C++ class to simulate and verify the mathematical response and anti-windup mechanisms.

## Features (Current & Planned)
- [x] **Object-Oriented Design:** Encapsulated C++ class preventing accidental state modification.
- [x] **Anti-Windup:** Integral clamping to prevent motor saturation during extreme error spikes.
- [ ] **Hardware-Agnostic:** Pure C++ implementation that can be easily ported to FreeRTOS/ESP32 S3 zero version later.

- [x] Core PID algorithm implementation (P, I, and D components).
- [x] Simulation loop to model motor response.
- [ ] Integration with hardware sensors (Future Scope).
- [ ] real-time data visualization. 

## Usage
Compile and run `main.cpp` to see a simulated 40-step acceleration loop where the controller adjusts output to reach a target setpoint.

## How it Works
The controller calculates an `error` value (SetPoint - PV) and adjusts the control variable (output) based on:
1. **Proportional**: Immediate error correction.
2. **Integral**: Accumulates past errors to remove steady-state error.
3. **Derivative**: Predicts future error to dampen overshoot.

## Usage
Compile the project using G++:
```bash
g++ main.cpp -o pid_sim
./pid_sim

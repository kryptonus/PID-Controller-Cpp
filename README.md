# PID Controller Implementation in C++

## Project Overview
This project implements a Proportional-Integral-Derivative (PID) controller in C++ to regulate the speed of a DC motor in a simulated environment. The goal is to demonstrate control theory concepts and efficient C++ class design.

## Features (Current & Planned)
- [x] Core PID algorithm implementation (P, I, and D components).
- [x] Simulation loop to model motor response.
- [ ] Integration with hardware sensors (Future Scope).
- [ ] real-time data visualization.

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

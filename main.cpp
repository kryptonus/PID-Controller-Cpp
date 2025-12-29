#include <iostream>
#include <thread> // For Sleep Simulation - Multithreading for parallel rocessing
#include <chrono>
#include "pid.hpp"

using namespace std; 
// Implementation of PID class methods

PID::PID(double Kp, double Ki, double Kd, double dt) 
    : Kp(Kp), Ki(Ki), Kd(Kd), dt(dt), previousError(0), integral(0) {}

double PID::calculate(double setPoint, double pv) {
    // Calculate Error
    double error = setPoint - pv;

    // Proportional Term
    double Pout = Kp * error;

    // Integral Term
    integral += error * dt;
    double Iout = Ki * integral;

    // Derivative Term
    double derivative = (error - previousError) / dt;
    double Dout = Kd * derivative;

    // Total Output
    double output = Pout + Iout + Dout;

    // Save error for next loop
    previousError = error;

    return output;
}

int main() {
    // 1. Initialize PID (Tuning parameters - gain)
    // Kp=0.1, Ki=0.01, Kd=0.05, TimeStep=0.1s
    PID pid(0.1, 0.01, 0.05, 0.1);

    // 2. Simulation Parameters
    double targetSpeed = 100.0; // Goal: 100 RPM
    double currentSpeed = 0.0;  // Start at 0 RPM
    double output = 0.0;        // Control output (like voltage)

    cout << "Starting Motor Simulation..." << endl;
    cout << "Target Speed: " << targetSpeed << " RPM" << endl;

    // 3. Control Loop (Simulating 50 steps)
    for (int i = 0; i < 50; i++) {
        // Calculate control output
        output = pid.calculate(targetSpeed, currentSpeed);

        // Simulate "Physics" (The motor reacting to the voltage)
        // In real life, this would be reading a sensor.
        // Here, we add the output to speed, but with some "inertia" (drag)
        currentSpeed += output * 0.5; 

        // Print status
        cout << "Step " << i << " | Output: " << output 
             << " | Current Speed: " << currentSpeed << endl;
        
        // Waiting to simulate real time
        this_thread::sleep_for(chrono::milliseconds(100)); // this helps us to visualise the motor speeding
    }

    cout << "Simulation Complete." << endl;
    return 0;
}

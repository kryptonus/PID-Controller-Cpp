#include <iostream>
#include "pid.hpp"

//FreeRTOS version of the code made available in the FreeRTOS branch of the repository.
int main() {
    std::cout << "Starting basic PID simulation..." << std::endl;

    // initlize controller with test gains to prototype.
    PIDController my_pid(1.1f, 0.1f, 0.05f, 100.0f);
    
    float target_speed = 50.0f; 
    float current_speed = 0.0f;
    float dt = 0.1f; // simulated 100ms time step

    // run the simulation for 40 loops, to test.
    for (int i = 0; i < 40; i++) {
        float control_signal = my_pid.calculate(target_speed, current_speed, dt);
        
        // based on the controle signals, simulate the motor response. 
        current_speed += control_signal * 0.1f; 

        std::cout << "Step: " << i 
                  << " | Current Speed: " << current_speed 
                  << " | Control Output: " << control_signal << std::endl;
    }

    return 0;
}


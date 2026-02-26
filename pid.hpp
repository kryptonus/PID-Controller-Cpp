#ifndef PID_CONTROLLER_H
#define PID_CONTROLLER_H

class PIDController {
private:
    float kp, ki, kd;
    float integral;
    float prev_error;
    float output_limit; 

public:
    PIDController(float p, float i, float d, float limit = 255.0f) 
        : kp(p), ki(i), kd(d), integral(0.0f), prev_error(0.0f), output_limit(limit) {}

    float calculate(float setpoint, float measured_value, float dt) {
        float error = setpoint - measured_value;
        integral += error * dt;
        
        
        if (integral > output_limit) integral = output_limit;
        else if (integral < -output_limit) integral = -output_limit;

        float derivative = (error - prev_error) / dt;
        prev_error = error;

        float output = (kp * error) + (ki * integral) + (kd * derivative);
        
        if (output > output_limit) return output_limit;
        if (output < -output_limit) return -output_limit;
        
        return output;
    }

    void reset() {
        integral = 0.0f;
        prev_error = 0.0f;
    }
};

#endif
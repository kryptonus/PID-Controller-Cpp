#ifndef PID_HPP
#define PID_HPP

class PID {

private:
    double Kp; // Proportional Gain
    double Ki; // Integral Gain
    double Kd; // Derivative Gain
    double dt; // Time step (loop interval)

    double previousError;
    double integral;

public:
    // Constructor
    PID(double Kp, double Ki, double Kd, double dt);

    // the method to calculate the control output
    double calculate(double setPoint, double pv);

};

#endif

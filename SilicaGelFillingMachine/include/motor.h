#pragma once
#include <Arduino.h>
typedef struct MOTOR
{
    int gearMotor = 34;
    int in1 = 12;
    int in2 = 13;
    int pwm = 14;
    int encoderA = 5;
    int encoderB = 15;
    int pluseEncoder = 0;
    int ppr = 11;
    int pprOneRound = 11;
    float speed = 0;
    float f = 0;
    uint32_t deltaTimeP2PEncoder = 0;
    void motorSetPwm(int pwm);
    struct pid
    {
        float kp = 0;
        float ki = 0;
        float kd = 0;
        float error = 0;
        float pError = 0;
        float sumError = 0;
        float Maxsumerror = 0;
        float output = 0;
        float maxOutput = 0;
    }positioncontrol,speedcontrol;
    void speedControl(float speed);
    void positionControl(float position);
    void ControlSetparam();
    float calDistance();
};

extern MOTOR motor ;
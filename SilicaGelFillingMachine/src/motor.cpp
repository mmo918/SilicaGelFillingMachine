#include "motor.h"
void MOTOR::motorSetPwm(int pwm)
{
    if (pwm > 0)
    {
        digitalWrite(motor.in1, HIGH);
        digitalWrite(motor.in2, LOW);
        ledcWrite(2, abs(pwm));
    }
    else if (pwm < 0)
    {
        digitalWrite(motor.in1, LOW);
        digitalWrite(motor.in2, HIGH);
        ledcWrite(2, abs(pwm));
    }
    else
    {
        digitalWrite(motor.in1, LOW);
        digitalWrite(motor.in2, LOW);
        ledcWrite(2, abs(0));
    }
}

void MOTOR::ControlSetparam()
{
    pinMode(motor.in1, OUTPUT);
    pinMode(motor.in2, OUTPUT);
    pinMode(motor.encoderA, INPUT);
    pinMode(motor.encoderB, INPUT);

    speedcontrol.kp = 30.0f;
    speedcontrol.ki = 0.00;
    speedcontrol.kd = 0.100f;
    speedcontrol.Maxsumerror = 1000;
    speedcontrol.maxOutput = 1023;

    positioncontrol.kp = 15000.0;
    positioncontrol.ki = 0.0;
    positioncontrol.kd = 0.10;
    positioncontrol.Maxsumerror = 1000;
    positioncontrol.maxOutput = 100;
}

void MOTOR::speedControl(float speed)
{
    static uint32_t DT = 0;
    speed = constrain(speed, -350.0f, 350.0f);

    if (fabs(speed) < 50.0f)
    {
        speed = 0;
    }
    
    if (millis() - DT > 1)
    {
        speedcontrol.error = speed - motor.speed;
        speedcontrol.sumError += speedcontrol.error;
        speedcontrol.sumError = constrain(speedcontrol.sumError, -speedcontrol.Maxsumerror, speedcontrol.Maxsumerror);
        float P = speedcontrol.error * speedcontrol.kp;
        float I = speedcontrol.sumError * speedcontrol.ki;
        float D = (speedcontrol.error - speedcontrol.pError) * speedcontrol.kd;
        speedcontrol.output = P + I + D;
        speedcontrol.output = constrain(speedcontrol.output, -speedcontrol.maxOutput, speedcontrol.maxOutput);
        if (speed == 0 && fabs(speedcontrol.error) < 80)
        {
            speedcontrol.output = 0;
            speedcontrol.sumError = 0;
        }

        motor.motorSetPwm(int32_t(speedcontrol.output));
        speedcontrol.pError = speedcontrol.error;
    }
}

float MOTOR::calDistance()
{
    return ((float)motor.pluseEncoder / 374.0f) * (0.016 * 2 * PI); // 347 = pprencoder*gearmotor
}

void MOTOR::positionControl(float position)
{
    static uint32_t DT = 0;
    position = constrain(position, 0, 1.0f);
    float Distance = calDistance();
    if (millis() - DT > 10)
    {
        positioncontrol.error = position - Distance;
        positioncontrol.sumError += positioncontrol.error;
        positioncontrol.sumError = constrain(positioncontrol.sumError, -positioncontrol.Maxsumerror, positioncontrol.Maxsumerror);
        float P = positioncontrol.error * positioncontrol.kp;
        float I = positioncontrol.sumError * positioncontrol.ki;
        float D = (positioncontrol.error - positioncontrol.pError) * positioncontrol.kd;
        positioncontrol.output = P + I + D;
        positioncontrol.output = constrain(positioncontrol.output, -positioncontrol.maxOutput, positioncontrol.maxOutput);
        motor.speedControl(positioncontrol.output);
        positioncontrol.pError = positioncontrol.error;
        DT = millis();
    }
}
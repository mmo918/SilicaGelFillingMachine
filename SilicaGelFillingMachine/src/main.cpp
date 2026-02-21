#include <Arduino.h>
#include "motor.h"
#include "ESP32TimerInterrupt.h"
#include "sensor.h"
#include "HX711.h"
#include "ESP32Servo.h"

MOTOR motor;
SENSOR sensor;
HX711 loadcall;
Servo servoLoadcell, servo;

float freqTest = 0.00f;
float Readspeed = 0;
int32_t pulse = 0;
int32_t dir = 1;
uint32_t deltatime = 0;

const uint8_t LOADCELL_DOUT_PIN = 26;
const uint8_t LOADCELL_SCK_PIN = 27;

// int setSevo = 


float readloadcall()
{
  static float reading = 0;
  static uint32_t pt = 0;
  if (millis() - pt > 100)
  {
    if (loadcall.wait_ready_retry(10))
    {
      float reading = ((loadcall.get_units(10)) / -358.20) + 924.0f;
      // Serial.print("HX711 reading: ");
      // Serial.println(reading);
    }
    else
    {
      // Serial.println("HX711 not found.");
    }

    pt = millis();
  }
  return reading;
}

void Color_count()
{
  sensor.Color.pulse++;
}

void readEncoder()
{
  static uint32_t preTime = 0;
  int b = digitalRead(motor.encoderB);
  int a = digitalRead(motor.encoderA);
  if (b != a)
  {
    // motor.pluseEncoder++;
    dir = 1;
    pulse++;
  }
  else
  {
    dir = -1;
    pulse--;
  }
  deltatime = micros() - preTime;
  preTime = micros();
}

int previousPulse = 0;

bool callSpeed(void *timerNo)
{

  if (previousPulse == pulse) // motor.pluseEncoder)
  {
    freqTest = 0.0f;
  }
  else
  {
    freqTest = 1e6 / deltatime; //(motor.deltaTimeP2PEncoder);
  }

  Readspeed = (freqTest * 0.17291066282) * dir; // 60/(ppr*gear)
  previousPulse = pulse;
  return true;
}

void setvalue()
{

  motor.speed = Readspeed;
  motor.pluseEncoder = pulse;
}
int freq = 10000;
ESP32Timer ITimer0(2);

void setup()
{
  Serial.begin(115200);
  ledcSetup(2, freq, 10);
  ledcAttachPin(motor.pwm, 2);
  attachInterrupt(motor.encoderA, readEncoder, RISING);
  attachInterrupt(digitalPinToInterrupt(sensor.Color.sensorOut), Color_count, RISING);
  servoLoadcell.setPeriodHertz(50);
  servoLoadcell.attach(23, 1000, 2000);
  servo.setPeriodHertz(50);
  servo.attach(22, 1000, 2000);
  servo.write(90);
  motor.ControlSetparam();
  sensor.setup();
  loadcall.begin(LOADCELL_DOUT_PIN, LOADCELL_SCK_PIN);



  if (ITimer0.attachInterruptInterval(10000, callSpeed))
  {
    Serial.print(F("Starting  ITimer0 OK, millis() = "));
    Serial.println(millis());
  }
  else
  {
    Serial.println(F("Can't set ITimer0. Select another freq. or timer"));
  }

}



void looxp()
{
  static float speed = 0;
  static uint32_t DT = 0;
  setvalue();
  if (Serial.available())
  {
    speed = Serial.readStringUntil('\n').toFloat();
  }
  // sensor.readColor();
  // readloadcall();
  // servoLoadcell.writeMicroseconds(speed);
  // motor.speedControl(speed);
  motor.positionControl(speed);

  if (millis() - DT > 10)
  {

    Serial.print(speed);
    Serial.print(" : ");
    Serial.print(motor.speed);
    Serial.print(" : ");
    Serial.println(motor.calDistance());
    DT = millis();
  }
}

void loop(){
  
}


//0 หมุนขวา
//1450 หยุด
//3000 หมุนซ้าย
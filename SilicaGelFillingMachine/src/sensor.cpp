#include "sensor.h"
ColorState state = SET_RED;

void SENSOR::setup()
{
    // pinMode(this->Color.S0, OUTPUT);
    // pinMode(this->Color.S1, OUTPUT);
    pinMode(this->Color.S2, OUTPUT);
    pinMode(this->Color.S3, OUTPUT);
    pinMode(this->Color.sensorOut, INPUT);
    // digitalWrite(this->Color.S0, HIGH);
    // digitalWrite(this->Color.S1, LOW);
}

void SENSOR::readColor(){
  switch(state){
    case(SET_RED):
    digitalWrite(this->Color.S2, LOW);
    digitalWrite(this->Color.S3, LOW);
    this->Color.pulse = 0;
    this->Color.stateTime = millis();
    state = READ_RED;
    break;

    case(READ_RED):
    if(millis() - this->Color.stateTime > this->Color.MeasureTime){
      this->Color.r = this->Color.pulse;
      state = SET_GREEN;
    }
    break;

    case(SET_GREEN):
    digitalWrite(this->Color.S2, HIGH);
    digitalWrite(this->Color.S3, HIGH);
    this->Color.pulse = 0;
    this->Color.stateTime = millis();
    state = READ_GREEN;
    break;

    case(READ_GREEN):
    if(millis() - this->Color.stateTime > this->Color.MeasureTime){
      this->Color.g = this->Color.pulse;
      state = SET_BLUE;
    }
    break;

    case(SET_BLUE):
    digitalWrite(this->Color.S2, LOW);
    digitalWrite(this->Color.S3, HIGH);
    this->Color.pulse = 0;
    this->Color.stateTime = millis();
    state = READ_BLUE;
    break;

    case(READ_BLUE):
    if(millis() - this->Color.stateTime > this->Color.MeasureTime){
      this->Color.b = this->Color.pulse;
      state = SET_RED;
    }
    
  }
}
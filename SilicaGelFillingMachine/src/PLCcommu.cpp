#include "PLCcommu.h"

void PLCcommu_::setup(){
    pinMode(from_plc1,INPUT);
    pinMode(from_plc2,INPUT);
    pinMode(from_plc3,INPUT);
    pinMode(from_plc4,INPUT);
    pinMode(to_plc1,OUTPUT);
    pinMode(to_plc2,OUTPUT);
    pinMode(to_plc3,OUTPUT);
    
}

void PLCcommu_::formPLC(){
    plcBase10 = (digitalRead(from_plc3)*4)+(digitalRead(from_plc2)*2)+(digitalRead(from_plc1)*1);
}

#pragma once
#include <Arduino.h>

typedef struct PLCcommu_
{
    const uint8_t to_plc1 = 21;
    const uint8_t to_plc2 = 19;
    const uint8_t to_plc3 = 18;
    
    const uint8_t from_plc1 = 35;
    const uint8_t from_plc2 = 32;
    const uint8_t from_plc3 = 33;
    const uint8_t from_plc4 = 25;
    struct status
    {
        bool to_plc1 = 1;
        bool to_plc2 = 1;
        bool to_plc3 = 1;

        bool from_plc1 = 1;
        bool from_plc2 = 1;
        bool from_plc3 = 1;
        bool from_plc4 = 1;
        
    };
    int plcBase10 = 0;
    void setup();
    void formPLC();
    void toPLC(bool toPlc1 =1,bool toPlc2 =1,bool toPlc3 =1);
};

extern PLCcommu_ PLCcommu;
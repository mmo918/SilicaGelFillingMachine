#pragma once
#include <Arduino.h>


enum ColorState
{
    SET_RED,
    READ_RED,
    SET_GREEN,
    READ_GREEN,
    SET_BLUE,
    READ_BLUE
};

typedef struct SENSOR
{
    struct _Color
    {
        const uint8_t S2 = 4;
        const uint8_t S3 = 16;
        const uint8_t sensorOut = 17;
        uint32_t stateTime = 0;
        const uint32_t MeasureTime = 400;
        volatile unsigned long pulse = 0;
        unsigned long r = 0, g = 0, b = 0;
    } Color;

    void readColor();
    void readWeigh();
    void setup();
};

extern SENSOR sensor;
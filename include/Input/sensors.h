#pragma once
#include <Arduino.h>

typedef struct {
    int pin;
    bool rawLevel;
    bool isLevel;
    unsigned long lastRawChangeTime;
} floatSensor;

//call once in startup to initialize
void sensorBegin();

//call at every loop iteration to update the sensor reading
void sensorsUpdate();

//returns true is the reservoir is empty
bool reservoirIsEmpty();

//returns true if the tank is full
bool tankIsFull();

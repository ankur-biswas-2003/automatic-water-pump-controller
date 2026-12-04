#include "Input/sensors.h"
#include "config.h"

static floatSensor reservoirSensor = {};
static floatSensor tankSensor = {};

//returns sensor state
static bool sensorState(const floatSensor& sensor) {
    return (digitalRead(sensor.pin) == HIGH);                               //returns the current raw sensor level
}

//call once in startup to initialize
void sensorBegin() {
    tankSensor.pin = tankSensorPin;
    pinMode(tankSensor.pin, INPUT_PULLUP);
    tankSensor.rawLevel = sensorState(tankSensor);
    tankSensor.isLevel = tankSensor.rawLevel;
    tankSensor.lastRawChangeTime = millis();

    reservoirSensor.pin = reservoirSensorPin;
    pinMode(reservoirSensor.pin, INPUT_PULLUP);
    reservoirSensor.rawLevel = sensorState(reservoirSensor);
    reservoirSensor.isLevel = reservoirSensor.rawLevel;
    reservoirSensor.lastRawChangeTime = millis();
}

//declare sensorsUpdate(reservoirSensor) & sensorsUpdate(tankSensor) inside the loop
static void sensorsUpdateFunction(floatSensor& sensor) {
    const bool newRawActive = (digitalRead(sensor.pin) == HIGH);

    if (newRawActive != sensor.rawLevel) {                                  //update the current sensor raw value continuously and store the last value change time each time
        sensor.rawLevel = newRawActive;
        sensor.lastRawChangeTime = millis();
    }

    const bool floatSensorTimePassed = (millis() - sensor.lastRawChangeTime >= sensorDebounceTime);

    if (floatSensorTimePassed && sensor.rawLevel != sensor.isLevel) {       //check if the debounce time passed or not, also the value is updated or not
        sensor.isLevel = sensor.rawLevel;                                   //if the sensor calue is new, store it as final reading
    }
}

//call at every loop iteration to update the sensor reading
void sensorsUpdate() {
    sensorsUpdateFunction(reservoirSensor);
    sensorsUpdateFunction(tankSensor);
}

//returns true is the reservoir is empty
bool reservoirIsEmpty() {
    return (reservoirSensor.isLevel == reservoirEmptyLevel);
}

//returns true if the tank is full
bool tankIsFull() {
    return (tankSensor.isLevel == tankFullLevel);
}

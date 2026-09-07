#include "Output/indicators.h"
#include "config.h"

//call this inside setup() to initialize all the indicators
void indicatorsBegin(){

    pinMode(pumpLedPin, OUTPUT);                                    //set all led pins as output
    pinMode(faultLedPin, OUTPUT);
    pinMode(reservoirEmptyLedPin, OUTPUT);
    pinMode(reservoirFullLedPin, OUTPUT);
    pinMode(tankEmptyLedPin, OUTPUT);
    pinMode(tankFullLedPin, OUTPUT);


    setPumpLed(false);                                              //initially reset all leds
    setFaultLed(false);
    setReservoirEmptyLed(false);
    setReservoirFullLed(false);
    setTankEmptyLed(false);
    setTankFullLed(false);
}

//controlls pump status led
void setPumpLed(bool isOn){
    if(isOn){
        digitalWrite(pumpLedPin, HIGH);
    }
    else digitalWrite(pumpLedPin, LOW);
}

//controlls fault led
void setFaultLed(bool isOn){
    if(isOn){
        digitalWrite(faultLedPin, HIGH);
    }
    else digitalWrite(faultLedPin, LOW);
}

//controlls reservoir full led
void setReservoirFullLed(bool isOn){
    if(isOn){
        digitalWrite(reservoirFullLedPin, HIGH);
    }
    else digitalWrite(reservoirFullLedPin, LOW);
}

//controlls reservoir empty led
void setReservoirEmptyLed(bool isOn){
    if(isOn){
        digitalWrite(reservoirEmptyLedPin, HIGH);
    }
    else digitalWrite(reservoirEmptyLedPin, LOW);
}

//controlls tank full led
void setTankFullLed(bool isOn){
    if(isOn){
        digitalWrite(tankFullLedPin, HIGH);
    }
    else digitalWrite(tankFullLedPin, LOW);
}

//controlls tank empty led
void setTankEmptyLed(bool isOn){
    if(isOn){
        digitalWrite(tankEmptyLedPin, HIGH);
    }
    else digitalWrite(tankEmptyLedPin, LOW);
}
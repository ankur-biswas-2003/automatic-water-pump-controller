#pragma once

//call this inside setup() to initialize all the indicators
void indicatorsBegin();

//controlls pump status led
void setPumpLed(bool isOn);

//controlls fault led
void setFaultLed(bool isOn);

//controlls reservoir full led
void setReservoirFullLed(bool isOn);

//controlls reservoir empty led
void setReservoirEmptyLed(bool isOn);

//controlls tank full led
void setTankFullLed(bool isOn);

//controlls tank empty led
void setTankEmptyLed(bool isOn);


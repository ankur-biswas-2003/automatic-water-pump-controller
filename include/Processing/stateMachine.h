#pragma once
#include "system_types.h"

//initializes the state machine
void stateMachineBegin();

//updates the state machine every loop
void stateMachineUpdate();

//returns the state machine name
stateName stateMachineGetState();

//return true only when current state is set to running
bool shouldPumpRun();

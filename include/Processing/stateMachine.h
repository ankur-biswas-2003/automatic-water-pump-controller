#pragma once
#include "system_types.h"

//initializes the state machine
void stateMachineBegin();

//updates the state machine every loop
void stateMachineUpdate();

//latches fault state immediately if a fault became active after stateMachineUpdate()
void stateMachineSyncFault();

//returns the state machine name
stateName stateMachineGetState();

//return true only when current state is running and no fault is active
bool shouldPumpRun();

#pragma once
#include "system_types.h"

//call once at startup for initialization
void faultsBegin();

//call inside loop, so that the fault state gets updated every loop
void faultsUpdate();

//returns true is any fault is active
bool faultIsActive();

//clear the fault only when the physical cause is gone
void faultsAcknowledge();

//Returns the currently active fault name for LCD display.
faultStateName faultsGetActive();

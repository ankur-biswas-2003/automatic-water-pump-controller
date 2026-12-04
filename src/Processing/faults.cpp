#include "Processing/faults.h"
#include "Input/sensors.h"
#include "Processing/runTimeMonitor.h"
#include "config.h"
#include "Processing/stateMachine.h"

static faultStateName activeFault = fault_none;

//call once at startup for initialization
void faultsBegin() {
    activeFault = fault_none;                               //initialize with no fault state
}

//call inside loop, so that the fault state gets updated every loop
void faultsUpdate() {
    if (activeFault != fault_none) {
        return;                                             //if fault is already there , do nothing
    }

    if (reservoirIsEmpty() && shouldPumpRun()) {
        activeFault = fault_reservoirEmpty;
        return;
    }

    if (runtimeMonitorIsRunning() && getRuntimeMonitorSeconds() >= pumpMaxRuntimeSeconds) {
        activeFault = fault_pumpTimeout;
        return;
    }
}

//returns true is any fault is active
bool faultIsActive() {
    return (activeFault != fault_none);
}

//clear the fault only when the physical cause is gone
void faultsAcknowledge() {
    if (activeFault == fault_reservoirEmpty) {
        if (!reservoirIsEmpty()) {                          //only clear once reservoir is no longer empty
            activeFault = fault_none;
        }
    }
    else if (activeFault == fault_pumpTimeout) {
        activeFault = fault_none;
    }
    else {
        activeFault = fault_none;
    }
}

//Returns the actual fault name, so LCD can display it.
faultStateName faultsGetActive() {
    return activeFault;                                     //Return saved fault code.
}

#include "Processing/runTimeMonitor.h"

static bool previousPumpShouldRun= false;
static unsigned long pumpStartTime= 0;
static unsigned long pumpRunTimeMs= 0;

//call inside startup once, for initialization
void runTimeMonitorBegin(){                                                                     //for initilization of the module
    previousPumpShouldRun= false;                                                               
    pumpStartTime= 0;
    pumpRunTimeMs= 0;
}

//call inside loop, so that the runtime gets updated
//Call every loop after the pump decision is known.
void runtimeMonitorUpdate(bool pumpShouldRun) {

    const unsigned long currentTime = millis();                  //Read time once.

    if (pumpShouldRun && !previousPumpShouldRun) {               //Pump just started.
        pumpStartTime = currentTime;                             //Remember start time.
        pumpRunTimeMs = 0;                                       //New run begins at zero.
    }

    if (pumpShouldRun) {                                         //Only count while pump runs.
        pumpRunTimeMs = currentTime - pumpStartTime;             //Calculate current run duration.
    }

    previousPumpShouldRun = pumpShouldRun;                       //Remember state for next loop.
}
//returns the current runtime
unsigned long getRuntimeMonitorSeconds(){                                                       //converts the total runtime in Ms to seconds after dividing by 1000
    return pumpRunTimeMs/ 1000UL;
}

//return true while runtime monitor is actively counting
bool runtimeMonitorIsRunning(){                                                                 
    return previousPumpShouldRun;
}
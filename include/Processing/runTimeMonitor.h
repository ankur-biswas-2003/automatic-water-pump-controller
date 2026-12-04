#pragma once
#include <Arduino.h>

//call inside startup once, for initialization
void runTimeMonitorBegin();

//call inside loop, so that the runtime gets updated
void runtimeMonitorUpdate(bool pumpShouldRun);

//returns the current runtime
unsigned long getRuntimeMonitorSeconds();

//return true while runtime monitor is actively counting
bool runtimeMonitorIsRunning();

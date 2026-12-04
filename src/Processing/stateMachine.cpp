#include "Processing/stateMachine.h"
#include "Input/buttons.h"
#include "Processing/modeControl.h"
#include "Processing/faults.h"
#include "Input/sensors.h"
#include "Processing/timers.h"

static stateName currentState = state_idle;                                     //initialized the default state to idle state
static bool autoEnabled = false;                                                //detects whether current mode is auto or not
static modeName previousMode = mode_auto;                                       //initializes the previous mode to auto mode

static void enterFaultState() {
    timerStop();                                                                //cancel timer
    autoEnabled = false;                                                        //disable auto mode when entering fault
    currentState = state_fault;                                                 //change the state to fault state
}

//initializes the state machine call inside the setup
void stateMachineBegin() {
    currentState = state_idle;                                                  //initialized the default state to idle state
    autoEnabled = false;                                                        //initializes the auto mode detector to false
    previousMode = getMode();                                                   //remembers the initial selected mode
    timerStop();                                                                //so that no old countdown active
}

//updates the state machine every loop
/*
Boot                  → AUTO selected, IDLE, pump OFF
Pause once            → AUTO enabled
Tank not full         → RUNNING, pump ON
Tank full             → STANDBY, pump OFF
Tank becomes not full → RUNNING, pump ON automatically
Pause                 → PAUSED, pump OFF
Pause again           → AUTO resumes
*/
void stateMachineUpdate() {
    const modeName currentMode = getMode();

    if (currentMode != previousMode) {                                          //stops the pump, during sudden mode changes
        currentState = state_idle;                                              //jumps back to idle state
        autoEnabled = false;                                                    //auto mode detector= false
        timerStop();
        previousMode = currentMode;                                             //updates the previous and current mode
    }

    if (currentState == state_fault) {                                          //fault state
        if (wasPauseButtonLongPressed()) {                                      //fault corrected physically, acknowledged by pressing pause button long press
            faultsAcknowledge();
            if (faultIsActive() == false) {                                     //if fault removed after acknowledge
                currentState = state_idle;                                      //jump to idle state
                autoEnabled = false;                                            //require fresh enable after fault recovery
            }
        }
        return;
    }

    if (faultIsActive()) {                                                      //if any fault is active, it gets handled outside the state machine
        enterFaultState();
        return;
    }

    if (wasPauseButtonLongPressed()) {                                          //pause button long press
        currentState = state_idle;                                              //jump to idle state
        autoEnabled = false;                                                    //auto mode detector= false
    }

    switch (currentMode) {
        case mode_auto:                                                         //auto mode
            if (wasPauseButtonPressed()) {                                      //pause button pressed in auto mode
                if (autoEnabled == true) {                                      //if auto enabled (which it should be as inside auto mode)
                    autoEnabled = false;                                        //make the auto false and change the state to pause state
                    currentState = state_paused;                                //state -> pause state
                }
                else {
                    autoEnabled = true;                                         //if auto was disabled (by any chance), pause enables it
                }
            }
            else if (wasStartButtonPressed()) {                                 //start/stop button pressed in auto mode
                if (autoEnabled == true) {                                      //if auto is enabled, stop back to idle
                    autoEnabled = false;
                    currentState = state_idle;
                }
                else {                                                          //if idle or paused, enable auto mode
                    autoEnabled = true;
                }
            }

            if (autoEnabled == false) {                                         //if auto disabled
                if (currentState != state_paused) {                             //and machine not in pause state (after boot or unusual start)
                    currentState = state_idle;                                  //state -> idle state
                }
                break;
            }

            if (tankIsFull()) {                                                 //auto mode & tank full
                currentState = state_standby;                                   //change the current state to standby state
            }
            else {
                currentState = state_running;                                   //auto enabled, tank empty
            }
            break;

        case (mode_bypass):                                                     //bypass mode
            autoEnabled = false;                                                //auto made false

            if (tankIsFull()) {                                                 //tank is full, state -> standby
                currentState = state_standby;
            }
            else if (wasPauseButtonPressed()) {                                 //pause button pressed -> paused
                currentState = state_paused;
            }
            else if (wasStartButtonPressed()) {                                 //bypass mode, start button pressed
                if (currentState == state_running) {                            //running -> idle state
                    currentState = state_idle;
                }
                else {
                    currentState = state_running;                               //if not already running make the state running
                }
            }
            break;

        case mode_timer:                                                        //timer mode
            autoEnabled = false;
            if (tankIsFull()) {                                                 //tank full
                timerStop();                                                    //stop the timer
                currentState = state_standby;                                   //state-> standby
                break;
            }
            if (wasPauseButtonPressed()) {                                      //pause button presssed
                timerStop();                                                    //stop timer
                currentState = state_paused;                                    //state-> paused state
                break;
            }
            if (wasStartButtonPressed()) {                                      //start button pressed
                if (timerIsRunning()) {                                         //if countdown previously running
                    timerStop();                                                //cancel the previous countdown
                    currentState = state_idle;                                  //pump off
                }
                else {                                                          //if no countdown active
                    timerStart(getTimerSeconds());                              //start using selected time settings
                    currentState = state_running;                               //pump on
                }
                break;
            }
            if (timerIsFinished()) {                                            //Countdown reached zero.
                currentState = state_idle;                                      //Pump turns OFF.
            }
            else if (timerIsRunning()) {                                        //Countdown is still active.
                currentState = state_running;                                   //Keep pump ON.
            }
            else if (currentState == state_standby) {                           //Tank is no longer full.
                currentState = state_idle;                                      //Wait for a new Start press.
            }
            break;                                                              //End Timer-mode case.

        default:
            currentState = state_idle;                                          //default state -> idle state
            autoEnabled = false;
            break;
    }
}

//latches fault state immediately if a fault became active after stateMachineUpdate()
void stateMachineSyncFault() {
    if (faultIsActive()) {
        enterFaultState();
    }
}

//returns the state machine name
stateName stateMachineGetState() {
    return currentState;
}

//return true only when current state is running and no fault is active
bool shouldPumpRun() {
    return (currentState == state_running) && !faultIsActive();
}

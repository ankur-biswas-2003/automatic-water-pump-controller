#include <Arduino.h>
#include "config.h"
#include "Input/debounce.h"
#include "Input/buttons.h"
#include "Output/relayOutput.h"
#include "Processing/stateMachine.h"
#include "Output/indicators.h"
#include "Output/lcdDisplay.h"
#include "Processing/modeControl.h"
#include "Input/sensors.h"
#include "Processing/faults.h"
#include "Processing/timers.h"
#include "Output/buzzer.h"
#include "Processing/runTimeMonitor.h"

void setup() {
    Serial.begin(9600);                                 //Start Serial Monitor.
    Serial.println("1: Arduino started");

    buttonsBegin();                                     //Initialize all push buttons.
    Serial.println("2: Buttons done");

    sensorBegin();                                      //Initialize tank and reservoir sensors.
    Serial.println("3: Sensors done");

    initializeRelayOutput();                            //Initialize relay in safe OFF state.
    Serial.println("4: Relay done");

    indicatorsBegin();                                  //Initialize all LEDs.
    Serial.println("5: Indicators done");

    buzzerBegin();                                      //Initialize buzzer in OFF state.
    Serial.println("6: Buzzer done");

    lcdDisplayBegin();                                  //Initialize LCD.
    Serial.println("7: LCD done");

    modeControlBegin();                                 //Set default mode and timer setting.
    Serial.println("8: Mode control done");

    timersBegin();                                      //Initialize Timer-mode countdown.
    Serial.println("9: Timers done");

    runTimeMonitorBegin();                              //Initialize pump runtime monitor.
    Serial.println("10: Runtime monitor done");

    faultsBegin();                                      //Initialize safety-fault module.
    Serial.println("11: Faults done");

    stateMachineBegin();                                //Initialize controller state last.
    Serial.println("12: State machine done");

    Serial.println("Setup complete");
}

void loop() {
    buttonsUpdate();                                    //Read and debounce every button.
    sensorsUpdate();                                    //Read and debounce both float sensors.
    lcdbacklightTimeout();                              //turns of the screen if no interaction for 30s

    //Make one short beep for any valid normal button press.
    if (wasStartButtonPressed() ||
        wasPauseButtonPressed() ||
        wasModeButtonPressed() ||
        (getMode() == mode_timer && (wasTimerUpButtonPressed() || wasTimerDownButtonPressed()))) {
        buzzerPlayButtonPress();                        //Request a short button-feedback beep.
    }

    modeDetailUpdate();                                 //Update AUTO/BYPASS/TIMER selection and timer setting.
    timerUpdate();                                      //Update Timer-mode countdown.
    stateMachineUpdate();                               //Decide IDLE/RUNNING/PAUSED/STANDBY/FAULT.
    faultsUpdate();                                     //Check reservoir-empty and timeout safety faults.
    stateMachineSyncFault();                            //Latch FAULT immediately before driving outputs.

    //Play the Timer-finished pattern only once, not continuously.
    static bool timerWasFinishedPreviously = false;     //Remembers timer status from previous loop.
    const bool timerFinishedNow = timerIsFinished();    //Read current timer-finished status.

    if (timerFinishedNow && !timerWasFinishedPreviously) {
        buzzerPlayTimerFinished();                      //Play three short beeps once.
    }

    timerWasFinishedPreviously = timerFinishedNow;      //Save timer status for next loop.

    const bool pumpShouldRun = shouldPumpRun();         //Read final safe pump command.

    runtimeMonitorUpdate(pumpShouldRun);                //Start, update, or freeze pump runtime.

    relayOutputSet(pumpShouldRun);                      //Control physical pump relay.
    setPumpLed(pumpShouldRun);                          //Pump LED follows the relay.
    setFaultLed(faultIsActive());                       //Fault LED follows safety-fault status.
    setReservoirEmptyLed(reservoirIsEmpty());           //ON when reservoir is empty.
    setReservoirFullLed(!reservoirIsEmpty());           //ON when reservoir is not empty.

    setTankFullLed(tankIsFull());                       //ON when tank is full.
    setTankEmptyLed(!tankIsFull());                     //ON when tank is not full.

    buzzerSetFaultActive(faultIsActive());              //Enable/disable repeating fault alarm.
    buzzerUpdate();                                     //Keep buzzer patterns running without delay().

    displayData DisplayData = {};                                   //Create LCD information package.

    DisplayData.currentMode = getMode();                            //AUTO, BYPASS, or TIMER.
    DisplayData.pumpIsRunning = pumpShouldRun;                      //Actual pump command.
    DisplayData.tankIsFull = tankIsFull();                          //Final tank sensor reading.
    DisplayData.reservoirIsfull = !reservoirIsEmpty();              //Reservoir is full when it is not empty.
    DisplayData.pumpRuntimeSeconds = getRuntimeMonitorSeconds();    //Actual runtime in seconds.
    DisplayData.timerRemainingSeconds = timerGetRemainingSeconds(); //Countdown value.
    DisplayData.timerSetSeconds = getTimerSeconds();                //Value selected using Up/Down.
    DisplayData.currentState = stateMachineGetState();              //Controller state.
    DisplayData.activeFault = faultsGetActive();                    //Current fault code for LCD.

    lcdDisplayUpdate(DisplayData);                                  //Draw or rotate LCD pages.
}

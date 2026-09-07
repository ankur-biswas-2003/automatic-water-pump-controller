#include "Processing/timers.h"
#include <Arduino.h>

static bool timerRunning= false;
static bool timerFinished= false;
static unsigned long startTime= 0;
static unsigned long durationMs= 0;

//call this once at setup to get the initial time value
void timersBegin(){
    timerRunning= false;
    timerFinished= false;
    startTime= 0;
    durationMs= 0;
}

//start a new countdown
void timerStart(unsigned long durationSeconds){
    durationMs= durationSeconds* 1000UL;                                            //converts seconds to millisecond
    startTime= millis();                                                            //remembers when the countdown started
    timerRunning= true;                                                             //timer started
    timerFinished= false;                                                           //stop any unfinished countdown
}

//call inside loop to update
void timerUpdate(){

    if (!timerRunning){                                                             //timer not running, do nothing
        return;
    }

    const unsigned long elapsedTime=millis()- startTime;                            //calculate the total elapsed time

    if (elapsedTime>= durationMs){                                                  //countdown reached zero
        timerRunning= false;                                                        //stop timer
        timerFinished= true;                                                        //make the timer finished flag true
    }
}

//stops the countdown
void timerStop(){
    timerRunning= false;                                                            //stop immediately
    timerFinished= false;                                                           //timer was cancelled, not completed
}

//returns true if countdown is running
bool timerIsRunning(){
    return timerRunning;
}

//returns true if countdown is finished
bool timerIsFinished(){
    return timerFinished;
}

//returns the lest countdown time in seconds
unsigned long timerGetRemainingSeconds(){

    if(!timerRunning){                                                              //timer was not running, return 0
        return 0;
    }

    const unsigned long elapsedMs= millis()- startTime;

    if (elapsedMs>= durationMs){
        return 0;
    }

    const unsigned long remainingMs= durationMs- elapsedMs;

    return (remainingMs+ 999UL)/ 1000UL;                                            //Round up: show 10, 9, 8... seconds.
}
#pragma once

//call this once at setup to get the initial time value
void timersBegin();

//start a new countdown
void timerStart(unsigned long durationSeconds);

//call inside loop to update
void timerUpdate();

//stops the countdown
void timerStop();

//returns true if countdown is running
bool timerIsRunning();

//returns true if countdown is finished
bool timerIsFinished();

//returns the lest countdown time in seconds
unsigned long timerGetRemainingSeconds();

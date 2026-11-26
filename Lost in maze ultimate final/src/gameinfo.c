// this file is responsible for managing the game timer and contains game statistics
#include <stdio.h>
#include <time.h>
#include "gameinfo.h"


int seconds = 0; // stored time in seconds
int score = 0; // stores players current score 

static time_t startTime = 0;  // time when the level began 
static int timerRunning = 0; // tell whether the game is running or nut currently (timer-0 stopped, timer-1 running)
static int frozenSeconds = 0; // stores the time when the player paused the game

// start the timer from the begiinning of the game

void startTimer(void) 
{
    startTime = time(NULL);
    timerRunning = 1;
}

// stop the timer when player completes the level

void stopTimer(void) {
    frozenSeconds = getSeconds();
    timerRunning = 0;
}

//calculates time spent by player on current level
int getSeconds(void) 
{
    int s;
    if (timerRunning == 0)
        return frozenSeconds;

    s = (int)(time(NULL) - startTime);
    if (s < 0)
        {s = 0;}

    seconds = s;
    return s;
}
// converts seconds into readable time format 
void formatTime(int totalSeconds, char text[]) // Convert seconds into MM:SS
{
    int mins = totalSeconds / 60;
    int secs = totalSeconds % 60;
    sprintf(text, "%02d:%02d", mins, secs);
}

// increment the move counter after every successful movemnt 
void addMove(void) 
{moves++;}

/*Score = base + keys*100 - moves*2 - seconds*3
base is 3000, 6000 or 9000 for level 1, 2, 3*/

int calcScore(void) // Calculate final score
{
    int base;

    if (level == 1)
       { base = 3000;}
    else if (level == 2)
        {base = 6000;}
    else
        {base = 9000;}

    seconds = getSeconds();

    score= base + (keys *100) - (moves* 2) - (seconds* 3);
    if (score < 0) // checking negatve score
        score = 0;

    return score;
}
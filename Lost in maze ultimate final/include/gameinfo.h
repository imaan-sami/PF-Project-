
#ifndef GAMEINFO_H
#define GAMEINFO_H

extern int seconds;
extern int score;
extern int moves;
extern int keys;
extern int level;

void startTimer(void);
void stopTimer(void);
int getSeconds(void);
void formatTime(int totalSeconds, char text[]);
void addMove(void);
int calcScore(void);

#endif

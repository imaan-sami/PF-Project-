
#ifndef GAME_H
#define GAME_H

extern int hasKey;
extern int keysCollected;
extern int totalKeysInMaze;

void InitializeSelectedMaze(int currentLevel);
void CountMazeKeys(void);
void CheckForKey(void);
int CheckForExit(void);

#endif

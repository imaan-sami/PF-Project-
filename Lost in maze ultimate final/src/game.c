// This file contain code that is responsible for managing keys and checking whether the player has reached the exit 
#include <string.h>
#include "game.h"
#include "maze.h"
#include "player.h"
#include "doors.h"
#include "gameinfo.h"

int hasKey = 0;
int keysCollected = 0;
int totalKeysInMaze = 0;

void CountMazeKeys(void) // count number of keys in current level
{
    int i, j;
    totalKeysInMaze = 0;

    for (i = 0; i < rows; i++)
    {
        for (j = 0; j < cols; j++)
        {
            if (maze[i][j] == 'K')
                totalKeysInMaze++;
        }
    }
}

// this initializes the current maze before the player starts playing a particular level
void InitializeSelectedMaze(int currentLevel)
{
    level = currentLevel;
    hasKey = 0;
    keysCollected = 0;

    loadLevel(currentLevel);
    CountMazeKeys();
    InitializePlayer();
    resetDoorEffects();
}

void CheckForKey(void) // Check if player collects a key
{
    if (playerRow < 0 || playerRow >= rows || playerCol < 0 || playerCol >= cols)
        return;

    if (maze[playerRow][playerCol] == 'K')
    {
        keysCollected++;
        keys++;
        hasKey = 1;

        maze[playerRow][playerCol] = '.';

        strcpy(doorMessage, "Key collected!");
    }
}

int CheckForExit(void)// Check whether player reached exit
{
    if (playerRow < 0 || playerRow >= rows || playerCol < 0 || playerCol >= cols)
        return 0;

    if (maze[playerRow][playerCol] == 'E')
    {
        if (keysCollected < totalKeysInMaze)
            strcpy(doorMessage, "Exit reached! Missing keys will affect your score.");
        else
            strcpy(doorMessage, "Exit reached! All keys collected!");
        return 1;
    }
    return 0;
}
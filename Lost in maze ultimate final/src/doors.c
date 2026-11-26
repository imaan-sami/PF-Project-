#include <string.h>
#include "raylib.h"
#include "doors.h"
#include "player.h"
#include "maze.h"

char doorMessage[100] = ""; // to diplay message after every door is discovered 

// Purple door - structure stores coordinates od the two teleport locations 
typedef struct 
{
   int level, row1, col1, row2, col2;
} TeleportPair;

/* Wall door - some walls will disappear 
colour is blue 
Format: blue door (B or b) where B- First Endpoint (Dark blue) b- Second endpoint (Light Blue)
which level, row, col (start from 0)*/

typedef struct
{
    int level, doorRow, doorCol, wallCount, wallRows[2], wallCols[2];
} WallDoor;

/*structure stores information about the disappearing wall animation
active- tells whether the animation is active  (active - 0 no animation, active - 1 animation happening)
startTime- records when the animation stated*/
typedef struct
{
    int row, col, active; double startTime;
} WallEffect;

#define MAX_WALL_EFFECTS 20 // object like macro stores value 

static WallEffect wallEffects[MAX_WALL_EFFECTS]; // array created containing 20 elelments representing one possible wall animation
static TeleportPair teleportPairs[] = {{1, 5, 6, 9, 7}, {1, 3, 7, 9, 3}, {2, 9, 1, 11, 1}, {3, 1, 17, 13, 7}, {3, 15, 1, 9, 1}}; // Teleport locations
static int totalTeleportPairs = 5; // stores number of teleport pairs
static WallDoor wallDoors[] = {{1, 1, 3, 1, {8, 0}, {2, 0}}, {1, 1, 9, 1, {8, 0}, {5, 0}}, {2, 7, 1, 2, {10, 7}, {7, 13}}, {2, 13, 8, 1, {1, 0}, {2, 0}}, {3, 19, 1, 1, {19, 0}, {12, 0}}}; // Blue door locations and the walls they remove
static int totalWallEntries = 5; // stores total number of blu e door entries in the array

// mark a door and update the journal
void markFound(int which)
{
    if (which >= 0 && which < TOTAL_DOOR_TYPES)
        doorFound[which] = 1;
}

void resetDoorEffects(void)// Reset pending visual effects when a new maze loads
{
    int i;
    for (i = 0; i < MAX_WALL_EFFECTS; i++)
    {
        wallEffects[i].active = 0;
    }
    reversed = 0; // Controls always start normal in a new maze
}

//--------LEVEL 1 ( The Tutorial ) Doors ----------
// Return door function send the player back to the starting cooridinates
void returnDoor(void)// Yellow return door
{
    playerRow = startRow;
    playerCol = startCol;
    markFound(RETURN_D);
    strcpy(doorMessage, "Yellow door! Returned to the starting point.");
}

/* Teleport door
 Format : (purple dors) T - first end point ( Dark purple ) t - second end point (Light purple) 
 If a maze has more than one pair, the 1st T goes with the 1st t,
the 2nd T with the 2nd t, and so on (counting row by row).*/
void teleportDoor(char symbol)
{
    int i;
    (void)symbol;
    for (i = 0; i < totalTeleportPairs; i++)
    {
        if (teleportPairs[i].level == level)
        {
            if (playerRow == teleportPairs[i].row1 && playerCol == teleportPairs[i].col1)
            {
                playerRow = teleportPairs[i].row2;
                playerCol = teleportPairs[i].col2;

                markFound(TELEPORT_D);
                strcpy(doorMessage, "Purple door! You have been teleported!");
                return;
            }

            if (playerRow == teleportPairs[i].row2 && playerCol == teleportPairs[i].col2)
            {
                playerRow = teleportPairs[i].row1;
                playerCol = teleportPairs[i].col1;

                markFound(TELEPORT_D);
                strcpy(doorMessage, "Purple door! You have been teleported!");
                return;
            }
        }
    }

    strcpy(doorMessage, "Teleport door has no matching partner!");
}

// Wall door fuction removes some walls from the maze(Blue in colour)
void wallDoor(char symbol)
{
    int i, j, found = 0;
    (void)symbol;

    for (i = 0; i < totalWallEntries; i++)
    {
        if (wallDoors[i].level == level &&wallDoors[i].doorRow == playerRow && wallDoors[i].doorCol == playerCol) // checks whether the plyer is in correct position
        {
            for (j = 0; j < wallDoors[i].wallCount; j++) // run for n number of doors to remove
            {
                int r = wallDoors[i].wallRows[j], c = wallDoors[i].wallCols[j], k;
  
                if (r >= 0 && r < rows && c >= 0 && c < cols && maze[r][c] == '#') // checks whether row and column are within the boundaries and there is a wall at that position
                {
                    for (k = 0; k < MAX_WALL_EFFECTS; k++)
                    {
                        if (wallEffects[k].active == 0)
                        {
                            wallEffects[k].row = r;
                            wallEffects[k].col = c;
                            wallEffects[k].startTime = GetTime();
                            wallEffects[k].active = 1;
                            break;
                        }
                    }
                }
            }
            found = 1;
            break;
        }
    }
    if (found)
    {
        markFound(WALL_D);
        strcpy(doorMessage, "Blue door activated! Watch the walls disappear!");
    }
    else
    {
        strcpy(doorMessage, "Blue door activated, but no walls are assigned!");
    }
}

//Pink Door- Reverse door  flips the controls (stepping on it again fixes them)
void reverseDoor(void)
{
    /*reverse=0 controls normal, reverse=1 controls reversed*/
    if (reversed == 0) 

    {
        reversed = 1;// changes normal control to reverse control
        strcpy(doorMessage, "Pink door! Your controls are reversed!");
    }
    else // controls are reversed so it changes them to normal
    {
        reversed = 0;
        strcpy(doorMessage, "Pink door! Your controls are normal again!");
    }

    markFound(REVERSE_D);
}

// movePlayer() should use this on dr and dc so the reverse works
int fixDirection(int d)
{
    if (reversed == 1)
        return -d;
    return d;
}

// Mirror door: flips the whole maze left <-> right
void mirrorDoor(void)
{
    int r, c, i;
    char temp;

    for (r = 0; r < rows; r++) 
    {
         /*we only swap half the maze column Because we swap 
        the left side with the right side. If we swapped every column, we would undo the changes.*/
        for (c = 0; c < cols / 2; c++)
        {
            temp = maze[r][c];
            maze[r][c] = maze[r][cols - 1 - c];
            maze[r][cols - 1 - c] = temp;
        }
    }
    // coordinates of the wall in wall door to be also mirrored that are supposed to be removed
    playerCol = cols - 1 - playerCol; 
    startCol = cols - 1 - startCol;
    for (i = 0; i < totalTeleportPairs; i++) // Update teleport coordinates
    {
        if (teleportPairs[i].level == level)
        {
            teleportPairs[i].col1 = cols - 1 - teleportPairs[i].col1;
            teleportPairs[i].col2 = cols - 1 - teleportPairs[i].col2;
        }
    }
    for (i = 0; i < totalWallEntries; i++) // Update blue door coordinates
    {
        int j;

        if (wallDoors[i].level == level)
        {
            wallDoors[i].doorCol = cols - 1 - wallDoors[i].doorCol;
            for (j = 0; j < wallDoors[i].wallCount; j++)
            {
                wallDoors[i].wallCols[j] = cols - 1 - wallDoors[i].wallCols[j];
            }
        }
    }

    markFound(MIRROR_D);
    strcpy(doorMessage, "Green door! The maze has been mirrored!");
}

// main function that connects the maze symbol to their corresponding functions
void handleDoor(char symbol)
{
    switch (symbol)
    {
        case 'Y':
            returnDoor();
            break;

        case 'T':
        case 't':
            teleportDoor(symbol);
            break;

        case 'B':
        case 'b':
            wallDoor(symbol);
            break;

        case 'R':
            reverseDoor();
            break;

        case 'M':
            mirrorDoor();
            break;
    }
}

void UpdateDoorEffects(void)// Update disappearing-wall animations
{
    int i;

    for (i = 0; i < MAX_WALL_EFFECTS; i++)
    {
        if (wallEffects[i].active == 1)
        {
            if (GetTime() - wallEffects[i].startTime >= 0.75)
            {
                int r = wallEffects[i].row;
                int c = wallEffects[i].col;

                if (r >= 0 && r < rows && c >= 0 && c < cols)
                    maze[r][c] = '.';
                wallEffects[i].active = 0;
            }
        }
    }
}
//Raylib animation 
void DrawDoorEffects(int offsetX, int offsetY, int cellSize) // Draw disappearing-wall cloud effects
{
    int i;
    double elapsed;

    for (i = 0; i < MAX_WALL_EFFECTS; i++)
    {
        if (wallEffects[i].active == 1)
        {
            int x = offsetX + wallEffects[i].col * cellSize;
            int y = offsetY + wallEffects[i].row * cellSize;

            elapsed = GetTime() - wallEffects[i].startTime;

            float radius = 5.0f + (float)elapsed * 18.0f; // Cloud grows and fades
            float alpha = 1.0f - (float)(elapsed / 0.75);

            if (alpha < 0)
                alpha = 0;

            DrawCircle(x + cellSize / 2, y + cellSize / 2, radius, Fade(LIGHTGRAY, alpha));
            DrawCircle(x + cellSize / 2 - 5, y + cellSize / 2, radius * 0.55f, Fade(WHITE, alpha));
            DrawCircle(x + cellSize / 2 + 6, y + cellSize / 2 - 4, radius * 0.45f, Fade(SKYBLUE, alpha));
        }
    }
}
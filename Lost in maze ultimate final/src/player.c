#include "player.h"
#include "maze.h"
#include "doors.h"
#include "gameinfo.h"

int playerRow = -1, playerCol = -1;
int startRow = -1, startCol = -1;

// look for 'S' on the board to set spawn point
void InitializePlayer(void) {
    playerRow = -1;
    playerCol = -1;

    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (maze[i][j] == 'S') {
                playerRow = startRow = i;
                playerCol = startCol = j;
                return;
            }
        }
    }
}

// returns 1 if valid spot, 0 if out of bounds or wall
int CheckCollision(int newRow, int newCol) {
    if (newRow < 0 || newRow >= rows || newCol < 0 || newCol >= cols)
        return 0;

    return maze[newRow][newCol] != '#';
}

void MovePlayer(char direction) {
    if (playerRow < 0 || playerRow >= rows || playerCol < 0 || playerCol >= cols)
        return;

    int dr = 0, dc = 0;

    if (direction == 'u' || direction == 'U') dr = -1;
    else if (direction == 'd' || direction == 'D') dr = 1;
    else if (direction == 'l' || direction == 'L') dc = -1;
    else if (direction == 'r' || direction == 'R') dc = 1;
    else return;

    // handle inverted controls if active
    dr = fixDirection(dr);
    dc = fixDirection(dc);

    int newRow = playerRow + dr;
    int newCol = playerCol + dc;

    if (!CheckCollision(newRow, newCol))
        return;

    char tile = maze[newRow][newCol];
    playerRow = newRow;
    playerCol = newCol;

    handleDoor(tile);
    addMove();
}

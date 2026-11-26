
#ifndef PLAYER_H
#define PLAYER_H

extern int playerRow;
extern int playerCol;

extern int startRow;
extern int startCol;

void InitializePlayer(void);
void MovePlayer(char direction);
int CheckCollision(int newRow, int newCol);

#endif

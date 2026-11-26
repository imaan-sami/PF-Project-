
#ifndef MAZE_H
#define MAZE_H

#define MAXSIZE 21

#define LEVEL1_ROWS 11
#define LEVEL1_COLS 11

#define LEVEL2_ROWS 15
#define LEVEL2_COLS 15

#define LEVEL3_ROWS 21
#define LEVEL3_COLS 21

extern char mazeLevel1[LEVEL1_ROWS][LEVEL1_COLS];
extern char mazeLevel2[LEVEL2_ROWS][LEVEL2_COLS];
extern char mazeLevel3[LEVEL3_ROWS][LEVEL3_COLS];

extern char maze[MAXSIZE][MAXSIZE];

extern int size;
extern int rows;
extern int cols;

void loadLevel(int lvl);

#endif

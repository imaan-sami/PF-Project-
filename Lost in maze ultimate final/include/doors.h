
#ifndef DOORS_H
#define DOORS_H

#define RETURN_D 0
#define TELEPORT_D 1
#define WALL_D 2
#define REVERSE_D 3
#define MIRROR_D 4

#define TOTAL_DOOR_TYPES 5

extern int level;
extern int playerRow;
extern int playerCol;
extern int startRow;
extern int startCol;
extern int reversed;

extern int doorFound[TOTAL_DOOR_TYPES];

extern char doorMessage[100];

void markFound(int which);

void returnDoor(void);
void teleportDoor(char symbol);
void wallDoor(char symbol);

void reverseDoor(void);
int fixDirection(int d);
void mirrorDoor(void);

void handleDoor(char symbol);

void UpdateDoorEffects(void);
void DrawDoorEffects(int offsetX, int offsetY, int cellSize);
void resetDoorEffects(void);

#endif

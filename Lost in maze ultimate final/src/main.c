
#include "raylib.h"
#include <stdlib.h>
#include <time.h>
#include "maze.h"
#include "player.h"
#include "game.h"
#include "doors.h"
#include "gameinfo.h"
#include "screens.h"

#define CELL_SIZE 32
#define WINDOW_WIDTH 900
#define WINDOW_HEIGHT 900

int level = 1, moves = 0, keys = 0, reversed = 0, doorFound[TOTAL_DOOR_TYPES] = {0};

void DrawPlayer(int offsetX, int offsetY) // Draw the astronaut
{
    int x = offsetX + playerCol * CELL_SIZE + CELL_SIZE / 2;
    int y = offsetY + playerRow * CELL_SIZE + CELL_SIZE / 2;
    DrawCircle(x, y, 10, WHITE); // Helmet
    DrawCircle(x, y, 5, SKYBLUE); // Visor
}

void DrawKey(int x, int y) // Draw a key symbol
{
    DrawCircleLines(x + 10, y + 10, 5, GOLD); // Key ring
    DrawLine(x + 14, y + 14, x + 25, y + 25, GOLD); // Key shaft
    DrawLine(x + 21, y + 21, x + 24, y + 18, GOLD); // Key teeth
}

void DrawMaze(int mazeRows, int mazeCols, char currentMaze[MAXSIZE][MAXSIZE], int offsetX, int offsetY) // Draw the maze
{
    int row, col, x, y;
    char tile;
    Color cellColor;
    for (row = 0; row < mazeRows; row++)
    {
        for (col = 0; col < mazeCols; col++)
        {
            tile = currentMaze[row][col];
            switch (tile)
            {
                case '#':
                    cellColor = (Color){25, 35, 50, 255};
                    break;
                case '.':
                    cellColor = (Color){235, 241, 247, 255};
                    break;
                case 'S':
                    cellColor = DARKGREEN;
                    break;
                case 'E':
                    cellColor = RED;
                    break;
                case 'R':
                    cellColor = PINK;
                    break;
                case 'M':
                    cellColor = LIME;
                    break;
                case 'K':
                    cellColor = (Color){70, 57, 25, 255};
                    break;
                case 'Y':
                    cellColor = YELLOW;
                    break;
                case 'B':
                case 'b':
                    cellColor = BLUE;
                    break;
                case 'T':
                case 't':
                    cellColor = PURPLE;
                    break;
                default:
                    cellColor = RAYWHITE;
                    break;
            }
            x = offsetX + col * CELL_SIZE;
            y = offsetY + row * CELL_SIZE;
            DrawRectangle(x, y, CELL_SIZE, CELL_SIZE, cellColor); // Cell background
            DrawRectangleLines(x, y, CELL_SIZE, CELL_SIZE, LIGHTGRAY); // Cell border
            if (tile == 'S') // Starting position
                DrawText("S", x + 10, y + 6, 20, WHITE);
            else if (tile == 'E') // Exit
                DrawText("E", x + 10, y + 6, 20, WHITE);
            else if (tile == 'K') // Key symbol
                DrawKey(x + 1, y);
        }
    }
}

void DrawVictoryScreen(int finalScore) // Draw the final victory screen
{
    int baseScore = 9000, keyPoints = keys * 100, movePenalty = moves * 2, timePenalty = seconds * 3;
    DrawRectangle(0, 0, WINDOW_WIDTH, WINDOW_HEIGHT, Fade(BLACK, 0.80));
    DrawRectangleRounded((Rectangle){120, 155, 660, 540}, 0.06, 12, (Color){25, 48, 65, 255});
    DrawRectangleLinesEx((Rectangle){120, 155, 660, 540}, 3, SKYBLUE);
    DrawText("MAZE COMPLETED!", 285, 185, 32, WHITE);
    DrawText("You made it through all three levels!", 245, 225, 19, LIGHTGRAY);
    DrawRectangleRounded((Rectangle){190, 270, 520, 95}, 0.15, 10, DARKGREEN); // Final score
    DrawText("YOUR FINAL SCORE", 350, 282, 18, WHITE);
    DrawText(TextFormat("%d", finalScore), 365, 310, 38, GOLD);
    DrawText("SCORE BREAKDOWN", 175, 390, 22, SKYBLUE); // Score breakdown
    DrawText("Base Score", 185, 435, 20, WHITE);
    DrawText(TextFormat("+ %d", baseScore), 590, 435, 20, LIME);
    DrawLine(180, 465, 720, 465, GRAY);
    DrawText(TextFormat("Keys Collected (%d)", keys), 185, 480, 20, WHITE);
    DrawText(TextFormat("+ %d", keyPoints), 590, 480, 20, LIME);
    DrawLine(180, 510, 720, 510, GRAY);
    DrawText(TextFormat("Total Moves (%d)", moves), 185, 525, 20, WHITE);
    DrawText(TextFormat("- %d", movePenalty), 590, 525, 20, RED);
    DrawLine(180, 555, 720, 555, GRAY);
    DrawText(TextFormat("Time Taken (%02d:%02d)", seconds / 60, seconds % 60), 185, 570, 20, WHITE);
    DrawText(TextFormat("- %d", timePenalty), 590, 570, 20, RED);
    DrawLine(180, 605, 720, 605, SKYBLUE);
    DrawText("CONGRATULATIONS!", 330, 630, 25, GOLD);
}

int main(void) // Main function
{
    int currentLevel = 1, screenState = 0, finalScore = 0, offsetX, offsetY, direction;
    char timeText[20]; // Timer text
    srand((unsigned int)time(NULL));
    InitWindow(WINDOW_WIDTH, WINDOW_HEIGHT, "Lost in the Maze");
    SetTargetFPS(60);
    while (!WindowShouldClose())
    {
        direction = '\0';
        if (screenState == 0) // MENU
        {
            if (IsKeyPressed(KEY_ENTER))
            {
                InitializeSelectedMaze(currentLevel);
                startTimer();
                screenState = 1;
            }
        }
        else if (screenState == 1) // GAMEPLAY
        {
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) // Detect movement
                direction = 'u';
            else if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S))
                direction = 'd';
            else if (IsKeyPressed(KEY_LEFT) || IsKeyPressed(KEY_A))
                direction = 'l';
            else if (IsKeyPressed(KEY_RIGHT) || IsKeyPressed(KEY_D))
                direction = 'r';
            if (direction != '\0') // Process movement
            {
                MovePlayer(direction);
                CheckForKey();
                if (CheckForExit()) // Check exit
                {
                    stopTimer();
                    if (currentLevel < 3)
                        screenState = 2;
                    else
                    {
                        finalScore = calcScore();
                        screenState = 3;
                    }
                }
            }
            UpdateDoorEffects(); // Update disappearing walls
        }
        else if (screenState == 2) // LEVEL COMPLETE
        {
            if (IsKeyPressed(KEY_ENTER))
            {
                currentLevel++;
                InitializeSelectedMaze(currentLevel);
                startTimer();
                screenState = 1;
            }
        }
        formatTime(getSeconds(), timeText); // Update timer
        BeginDrawing(); // Begin drawing
        ClearBackground((Color){218, 228, 238, 255});
        if (screenState == 0) // MENU
            drawMenu();
        else if (screenState == 1) // GAMEPLAY
        {
            offsetX = (GetScreenWidth() - cols * CELL_SIZE) / 2; // Center the maze horizontally and vertically
            offsetY = (GetScreenHeight() - rows * CELL_SIZE) / 2 + 25;
            drawHUD(); // HUD
            DrawMaze(rows, cols, maze, offsetX, offsetY); // Maze
            DrawDoorEffects(offsetX, offsetY, CELL_SIZE); // Blue door animations
            if (playerRow >= 0 && playerCol >= 0) // Player
                DrawPlayer(offsetX, offsetY);
            showJournal(); // Door journal
        }
        else if (screenState == 2) // LEVEL COMPLETE
            drawLevelComplete();
        else if (screenState == 3) // VICTORY
            DrawVictoryScreen(finalScore);
        EndDrawing();
    }
    CloseWindow();
    return 0;
}

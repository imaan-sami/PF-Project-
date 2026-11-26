#include <stdio.h>
#include <string.h>
#include "raylib.h"
#include "screens.h"
#include "game.h"
#include "gameinfo.h"
#include "doors.h"

int journalOpen = 0;
static char lastMessage[100] = "";
static double messageStart = 0;

void drawHUD(void) // Draw the HUD
{
    char timeText[20];
    formatTime(getSeconds(), timeText);
    DrawRectangle(0, 0, GetScreenWidth(), 45, (Color){22, 35, 52, 255});
    DrawText(TextFormat("LEVEL %d", level), 25, 13, 20, GOLD);
    DrawText(TextFormat("TIME: %s", timeText), 180, 13, 20, WHITE);
    DrawText(TextFormat("MOVES: %d", moves), 350, 13, 20, WHITE);
    DrawText(TextFormat("KEYS: %d/%d", keysCollected, totalKeysInMaze), 520, 13, 20, WHITE);
    DrawText("J - DOOR JOURNAL", GetScreenWidth() - 200, 13, 18, SKYBLUE);
    if (strcmp(doorMessage, lastMessage) != 0) // Detect a new notification
    {
        strcpy(lastMessage, doorMessage);
        messageStart = GetTime();
    }
    if (doorMessage[0] != '\0') // Display notifications for 3.5 seconds
    {
        if (GetTime() - messageStart < 3.5)
        {
            int messageWidth = MeasureText(doorMessage, 19);
            DrawRectangleRounded((Rectangle){80, 55, 740, 42}, 0.25, 8, (Color){30, 65, 91, 245});
            DrawRectangleLinesEx((Rectangle){80, 55, 740, 42}, 1, SKYBLUE);
            DrawText(doorMessage, (GetScreenWidth() - messageWidth) / 2, 66, 19, WHITE);
        }
        else
        {
            doorMessage[0] = '\0';
            lastMessage[0] = '\0';
        }
    }
}

void showJournal(void) // Draw the door journal
{
    const char *names[TOTAL_DOOR_TYPES] = {"RETURN DOOR", "TELEPORT DOOR", "DISAPPEARING WALL", "REVERSE DOOR", "MIRROR DOOR"};
    const char *descriptions[TOTAL_DOOR_TYPES] = {"Returns you to the starting position.", "Teleports you to its matching purple door.", "Makes selected walls disappear.", "Reverses your movement controls.", "Flips the maze horizontally."};
    Color doorColors[TOTAL_DOOR_TYPES] = {YELLOW, PURPLE, BLUE, PINK, LIME};

    int i, found = 0, x = GetScreenWidth() / 2 - 325, y = (GetScreenHeight() - 420) / 2;

    if (IsKeyPressed(KEY_J)) // Open or close journal
        journalOpen = !journalOpen;

    if (journalOpen == 0)
        return;

    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.70)); // Dark overlay
    DrawRectangleRounded((Rectangle){(float)x, (float)y, 650, 420}, 0.04, 12, (Color){24, 39, 57, 255}); // Journal panel
    DrawRectangleLinesEx((Rectangle){(float)x, (float)y, 650, 420}, 2, SKYBLUE);
    DrawText("DOOR JOURNAL", x + 25, y + 18, 30, GOLD);
    DrawText("Discover each door to learn its effect.", x + 25, y + 55, 17, LIGHTGRAY);

    for (i = 0; i < TOTAL_DOOR_TYPES; i++)
    {
        int rowY = y + 100 + i * 48;

        DrawRectangleRounded((Rectangle){(float)(x + 25), (float)(rowY + 5), 30, 27}, 0.2, 5, doorColors[i]); // Door color swatch
        DrawRectangleLines(x + 25, rowY + 5, 30, 27, WHITE);

        if (doorFound[i] == 1)
        {
            DrawText(names[i], x + 75, rowY, 17, WHITE);
            DrawText(descriptions[i], x + 75, rowY + 21, 14, LIGHTGRAY);
            DrawText("FOUND", x + 555, rowY + 7, 14, LIME);
            found++;
        }
        else
        {
            DrawText("UNDISCOVERED DOOR", x + 75, rowY, 17, GRAY);
            DrawText("Find this door to reveal its effect.", x + 75, rowY + 21, 14, DARKGRAY);
            DrawText("???", x + 575, rowY + 7, 14, GRAY);
        }
    }

    DrawLine(x + 25, y + 360, x + 625, y + 360, GRAY);
    DrawText(TextFormat("%d / %d doors discovered", found, TOTAL_DOOR_TYPES), x + 25, y + 377, 18, SKYBLUE);
    DrawText("Press J to close", x + 450, y + 377, 17, LIGHTGRAY);
}

void drawLevelComplete(void) // Level completion screen
{
    int x = GetScreenWidth() / 2 - 250, y = GetScreenHeight() / 2 - 190;

    DrawRectangle(0, 0, GetScreenWidth(), GetScreenHeight(), Fade(BLACK, 0.75));
    DrawRectangleRounded((Rectangle){(float)x, (float)y, 500, 380}, 0.05, 12, (Color){24, 44, 65, 255});
    DrawRectangleLinesEx((Rectangle){(float)x, (float)y, 500, 380}, 3, SKYBLUE);
    DrawText("LEVEL COMPLETE!", x + 105, y + 35, 32, GOLD);
    DrawText(TextFormat("Time: %02d:%02d", getSeconds() / 60, getSeconds() % 60), x + 65, y + 115, 23, WHITE);
    DrawText(TextFormat("Moves: %d", moves), x + 65, y + 160, 23, WHITE);
    DrawText(TextFormat("Keys collected: %d/%d", keysCollected, totalKeysInMaze), x + 65, y + 205, 23, WHITE);
    DrawText("Get ready for the next maze!", x + 75, y + 275, 20, LIME);
    DrawText("Press ENTER to continue", x + 120, y + 325, 20, LIGHTGRAY);
}

void drawMenu(void) // Starting menu
{
    int w = GetScreenWidth();
    DrawRectangle(0, 0, w, GetScreenHeight(), (Color){16, 29, 45, 255});
    DrawText("LOST IN THE MAZE", w / 2 - MeasureText("LOST IN THE MAZE", 48) / 2, 190, 48, GOLD);
    DrawText("Three levels. Five mysterious doors. One way out.", w / 2 - MeasureText("Three levels. Five mysterious doors. One way out.", 19) / 2, 270, 19, LIGHTGRAY);
    DrawRectangleRounded((Rectangle){w / 2.0f - 155, 350, 310, 65}, 0.2, 10, DARKGREEN);
    DrawText("PRESS ENTER TO START", w / 2 - MeasureText("PRESS ENTER TO START", 20) / 2, 372, 20, WHITE);
    DrawText("Movement: W A S D or arrow keys", w / 2 - MeasureText("Movement: W A S D or arrow keys", 19) / 2, 480, 19, LIGHTGRAY);
    DrawText("J: Door Journal", w / 2 - MeasureText("J: Door Journal", 19) / 2, 515, 19, LIGHTGRAY);
    DrawText("ESC: Quit", w / 2 - MeasureText("ESC: Quit", 19) / 2, 550, 19, LIGHTGRAY);
}
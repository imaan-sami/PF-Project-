# 🧩 Lost in Maze

**Lost in Maze** is an interactive 2D maze-puzzle adventure game built in **C** using the **Raylib** graphics library. Players navigate through three progressively challenging mazes, collect all keys, and discover special color-coded doors that dynamically alter the maze, teleport the player, or invert movement controls—all while racing against time and move penalties.

> **Course:** Programming Fundamentals (Section D)  
> **Institution:** National University of Computer & Emerging Sciences (FAST-NUCES), Karachi Campus  
> **Group Members:**  
> - **Imaan Sami** (`26k-0675`)  
> - **Isbah Usman** (`26k-0664`)  

---

## 🎮 Gameplay Overview

Unlike traditional maze games where only the grid size increases, **Lost in Maze** introduces dynamic rule-changing doors and key-collection objectives across **3 levels**:

1. **Level 1 — The Tutorial:** Introduces basic navigation, key collection (`2 Keys`), and foundational door mechanics.
2. **Level 2 — The Trick:** Increases grid complexity (`3 Keys`) and introduces doors that reverse movement controls and flip the maze horizontally.
3. **Level 3 — The Chaos:** Features a larger, intricate grid (`4 Keys`) combining multiple doors and disorienting navigation paths.

To complete a level, you must collect **all keys** in the maze and reach the red **`E` (Exit)** tile.

---

## 🚪 Interactive Doors & Door Journal

Press **`J`** at any time during gameplay to open the **Door Journal**, which tracks the **5 special door types** as you discover them:

| Color | Door Name | Effect |
| :--- | :--- | :--- |
| 🟨 **Yellow** | **Return Door** | Instantly sends the player back to the starting position. |
| 🟪 **Purple** | **Teleport Door** | Teleports the player to its matching purple pair elsewhere in the maze. |
| 🟦 **Blue** | **Disappearing Wall** | Causes selected maze walls to vanish, opening new pathways. |
| 🩷 **Pink** | **Reverse Door** | Inverts the player's directional movement controls. |
| 🟩 **Green** | **Mirror Door** | Flips the maze layout horizontally. |

---

## 🏆 Scoring System

At the end of all three levels, your final score is calculated based on your base completion points, keys collected, total moves taken, and total elapsed time:

$$\text{Final Score} = \text{Base Score} + (\text{Keys Collected} \times 100) - (\text{Total Moves} \times 2) - (\text{Time in Seconds} \times 3)$$

- **Base Score:** `9000` (upon completing all 3 levels)
- **Keys Bonus:** `+100` points per key (`9` total keys across all levels = `+900` max bonus)
- **Move Penalty:** `-2` points per move
- **Time Penalty:** `-3` points per second

---

## ⌨️ Controls

| Key | Action |
| :--- | :--- |
| **Arrow Keys** / **W A S D** | Move player through the maze |
| **`J`** | Open / Close the **Door Journal** |
| **`ENTER`** | Proceed to the next maze after completing a level |

---

## 🛠️ Tech Stack & Architecture

- **Language:** C
- **Graphics & Audio Library:** [Raylib](https://raylib.com)
- **IDE:** Visual Studio Code
- **Core Concepts Used:** 2D Arrays (grid representation), Structs, State Machines (Menu, Gameplay, Door Journal, Level Complete, Game Summary), Dynamic Grid Transformations, and Collision Handling.

---

## 🚀 How to Build and Run

### Prerequisites
- A C compiler (`GCC` / `MinGW` on Windows)
- **Raylib** installed and configured in your compiler's include/lib paths

### Compile & Run (Windows / MinGW)
1. Clone the repository:
   ```bash
   git clone https://github.com
   cd PF-Project-
   ```
2. Compile the source files (adjust `-I` and `-L` paths if Raylib is installed in a custom directory):
   ```bash
   gcc src/*.c -Iinclude -o LostInMaze.exe -lraylib -lopengl32 -lgdi32 -lwinmm
   ```
3. Run the executable:
   ```bash
   ./LostInMaze.exe
   ```

---

## 📝 Changes From Initial Proposal
- **Streamlined Door Mechanics:** Narrowed down from 9 proposed doors to **5 core, polished door types** (*Return, Teleport, Disappearing Wall, Reverse, and Mirror*) to keep gameplay balanced and intuitive.
- **Graphics Framework:** Implemented using **Raylib** in **C** instead of SFML in C++.
- **Unified Final Score Breakdown:** Added a comprehensive end-of-game summary screen displaying base score, key bonuses, move deductions, and time deductions across all three levels.

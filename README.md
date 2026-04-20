# C++ Battleship Game Engine with Heuristic AI
A terminal-based implementation of the classic Battleship game, featuring a custom game engine and a heuristic artificial intelligence. The project demonstrates object-oriented design, advanced decision-making algorithms, and robust state management in C++.

## Core Features
- **Heuristic AI Opponent:** A non-random computer player that utilizes advanced search and target strategies.
- **Dynamic Board Management:** Support for multiple cell states including EMPTY, SHIP, HIT, MISS, SUNK, and EXCLUDED.
- **Placement Validation:** Advanced collision detection for both manual and random ship placement, ensuring ships do not touch even diagonally.
- **Proximity Exclusion:** Automatic marking of "safe zones" around sunken ships and diagonal cells to optimize the game flow.
- **External Configuration:** Game rules and instructions are loaded dynamically from an external rules.txt file using File I/O.

## Artificial Intelligence Methodology
The AI is designed to simulate human-like strategic thinking through the following algorithms:

1. **Hunt and Target**
When the AI scores a hit, it switches from "Hunt" to "Target" mode. It utilizes a stack-based approach (LIFO) to store potential adjacent targets. To prevent predictability, the order of adjacent cells is randomized before being pushed onto the stack.

2. **Space Evaluation**
Before firing a random shot, the AI evaluates the surrounding empty space. It calculates if the smallest remaining ship in the player's fleet can physically fit in the targeted area. If the gap is too small, the AI discards the shot and recalibrates, significantly increasing its efficiency.

3. **Diagonal and Proximity Exclusion**
The AI understands game geometry. Upon hitting a ship, it automatically excludes diagonal cells from its search path. Once a ship is confirmed as SUNK, the engine marks all surrounding cells as EXCLUDED, preventing the AI from wasting turns on impossible targets.

4. **Parity Scanning**
In the initial "Hunt" phase, the AI can utilize a parity-based grid search (checkerboard pattern), which reduces the number of required moves to find a ship by approximately 50%.

## Technical Implementation
- **Language:** C++17
- **Architecture:** Object-Oriented Programming (OOP) with clear separation between game logic (Game), board state (Board), and entity properties (Ship).
- **Data Structures:**
  - **std::vector** for dynamic entity management and coordinate stacks.
  - **std::map** for real-time tracking of remaining fleet counts by ship length.
  
## Project Structure
- `main.cpp`: Entry point of the application.
- `Game.h` / `Game.cpp`: Orchestrates the game loop, player turns, and AI decision-making.
- `Board.h` / `Board.cpp`: Handles the 10x10 grid, shot validation, and ship placement logic.
- `Ship.h`: Defines ship properties, health, and sinking conditions.
- `rules.txt`: External text resource for game documentation.

## Requirements
- C++17 compliant compiler
- CMake (optional, if using a build system).

---

Developed as a demonstration of algorithmic thinking and clean code practices in C++.

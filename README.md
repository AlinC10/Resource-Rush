[![en](https://img.shields.io/badge/lang-en-red.svg)](https://github.com/AlinC10/Resource-Rush/blob/master/README.md)
[![ro](https://img.shields.io/badge/lang-ro-blue.svg)](https://github.com/AlinC10/Resource-Rush/blob/master/README.ro.md)

# Resource Rush
- **OS:** WSL Ubuntu
- **IDE:** Visual Studio Code

## Compilation and Execution
- `make` - compiles and runs all tests from the `teste/input` directory
- `make build` - compiles only
- `make test5` - runs only test 5
- `make test-all` - runs all tests (test1 to test20)

## Program Structure
The program is divided into 6 main components:
- `fisier.h`/ `.cpp` - contains functions for handling file operations;
- `Jucator.h`/ `.cpp` (Player) - contains the `Jucator` class, which defines the properties of a player/ opponent:
    - position on the map;
    - accumulated points;
    - score multiplier;
    - jump availability

    Besides the constructor and getters, the class includes 2 main methods:
    - `int miscare()` - handles resource collection and player movement on the map;
    - `operator>>` - overloads the extraction operator to read player information

- `Patrat.h`/ `.cpp` (Cell) - contains the `Patrat` class along with its properties:
    - the value of that specific tile (F - fire, W - wall, E - empty, J - jump, D - double, T - triple, or a number from 0-99);
    - distances to the 3 important points (finish line, 3x multiplier, 2x multiplier);

    Key methods and functions include:
    - `operator>>` - reading data;
    - `void initializareDistante()` - initializes the distance to all important points with a specific value or, by default -1;
    - `bool compararePozitii()` - decides which neighboring cell the player should move to while navigating towards an important point;
    - `int getScore()` - assigns a score to each tile value to minimize the use of multiple `if` statements for comparisons.

- `Harta.h` / `.cpp` (Map) - the largest class in this project, containing:
    - `n, m` - map dimensions;
    - important points - the positions of all critical points on the map;
    - cells (`patrate`) - the grid where the game action takes place;
    - empty map flag (`hartaGoala`) - if true, there are no more resources to collect, meaning the player can head straight to the finish line.

    Key methods and functions: 
    - `std::pair<std::vector<int>, std::vector<int>> miscariPosibile()` - returns the valid directions the player can move in;
    - `void BFS()` - Breadth-First Search algorithm used to calculate the distance from important points to any other cell on the map. This helps determine the shortest path to a multiplier or the finish line;
    - `std::pair<int, int> BFSResurse()` -  a custom Breadth-First Search adapted to find nearby resources when there's no rush to reach the finish line, or when multipliers are unavailable/ already collected. It uses queues to store neighboring positions for path exploration. At each step, it pops the first position and checks for resources. This `BFS` also utilizes a matrix to store the previous position for every visited cell, allowing the algorithm to backtrack and determine the exact next move for a specific TICK once a valuable resource is found;
    - `bool pozitieValida()` - checks the project constraints to ensure a position is valid: the player cannot walk or jump over fire (if jump is active, it checks if the jump was made over a fire), cannot pass through walls or empty spaces, and cannot go out of bounds.
    - `std::string verificarePozitiiVecine()` - evaluates all surrounding positions (including 2 cells away if jump is active) and determines the best neighboring cells to move to. If no immediate good move exists, it calls `BFSResurse()` to search further and return the optimal adjacent position.

- `Joc.h`/ `.cpp` (Game) - handles the game state:
    - number of rounds;
    - the game map;
    - the bot-controlled player and the opponent.

    Methods used:
    - `void calculDistante()` - triggers `BFS` for all important points;
    - `std::pair<std::string, std::pair<int, int>> strategieMiscare()` - evaluates the player's priority for the current TICK:
        - if running out of rounds, it goes towards the finish line;
        - if a 3x multiplier exists, targets it;
        - if a 2x multiplier exists (and no 3x is left), targets it;
        - otherwise, roams to find the most valuable resources (jump ability, if not already acquired and points)
        - if the map is depleted of points, heads to the finish line
    - `void startJoc()` - reads the opponent's inputs from the file until the end of the game and outputs the bot's response for every processed TICK

- `main.cpp` - acts as the entry point, used for calling the core functions defined in the other files.

## Program Description
The application handles parsing input data and calculates the optimal response based on the player's current environment. The main goal is to gather enough points to pass the test cases, outscore the opponent and reach the finish line within the allocated round limit. The core movement and decision-making logic relies heavily on Breadth-First Search algorithms to calculate the shortest paths to resources and objectives across the grid. The Standard Template Library (STL) was utilized to ensure efficient memory management and data structure handling. 
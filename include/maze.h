#ifndef MAZE_H
#define MAZE_H

#include "raylib.h"

// Maze configuration
#define MAZE_ROWS 15
#define MAZE_COLS 20

// Maze structure
typedef struct Maze {
    int layout[MAZE_ROWS][MAZE_COLS];
    float cellWidth;
    float cellHeight;
} Maze;

// Initialize maze with screen dimensions
Maze InitMaze(int screenWidth, int screenHeight);

// Initialize maze with specific seed
Maze InitMazeWithSeed(int screenWidth, int screenHeight, unsigned int seed);

// Draw the maze
void DrawMaze(Maze maze);

// Get cell rectangle for given row and column
Rectangle GetCellRect(Maze maze, int row, int col);

// Check if a cell is a wall
int IsWall(Maze maze, int row, int col);

#endif // MAZE_H


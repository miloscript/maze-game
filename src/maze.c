#include "maze.h"
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Direction vectors for maze generation (N, E, S, W)
static const int dx[] = {0, 1, 0, -1};
static const int dy[] = {-1, 0, 1, 0};

// Stack for DFS maze generation
typedef struct {
    int row;
    int col;
} Cell;

static Cell stack[MAZE_ROWS * MAZE_COLS];
static int stackTop = -1;

static void push(int row, int col) {
    stackTop++;
    stack[stackTop].row = row;
    stack[stackTop].col = col;
}

static Cell pop() {
    Cell cell = stack[stackTop];
    stackTop--;
    return cell;
}

static int isEmpty() {
    return stackTop == -1;
}

// Shuffle directions array for randomness
static void shuffleDirections(int* directions) {
    for (int i = 3; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = directions[i];
        directions[i] = directions[j];
        directions[j] = temp;
    }
}

// Generate maze using recursive backtracking (DFS)
static void generateMaze(int layout[MAZE_ROWS][MAZE_COLS]) {
    // Initialize all cells as walls
    for (int row = 0; row < MAZE_ROWS; row++) {
        for (int col = 0; col < MAZE_COLS; col++) {
            layout[row][col] = 1;
        }
    }
    
    // Visited array
    int visited[MAZE_ROWS][MAZE_COLS];
    memset(visited, 0, sizeof(visited));
    
    // Start from (1, 1) - leave borders as walls
    int startRow = 1;
    int startCol = 1;
    
    push(startRow, startCol);
    visited[startRow][startCol] = 1;
    layout[startRow][startCol] = 0;
    
    while (!isEmpty()) {
        Cell current = stack[stackTop]; // Peek, don't pop yet
        int row = current.row;
        int col = current.col;
        
        // Find unvisited neighbors (2 cells away to leave walls between)
        int directions[4] = {0, 1, 2, 3};
        shuffleDirections(directions);
        
        int foundNeighbor = 0;
        
        for (int i = 0; i < 4; i++) {
            int dir = directions[i];
            int newRow = row + dy[dir] * 2;
            int newCol = col + dx[dir] * 2;
            
            // Check if the new cell is within bounds and unvisited
            if (newRow > 0 && newRow < MAZE_ROWS - 1 &&
                newCol > 0 && newCol < MAZE_COLS - 1 &&
                !visited[newRow][newCol]) {
                
                // Carve path to the new cell
                layout[row + dy[dir]][col + dx[dir]] = 0; // Remove wall between
                layout[newRow][newCol] = 0; // Make new cell a path
                visited[newRow][newCol] = 1;
                
                push(newRow, newCol);
                foundNeighbor = 1;
                break;
            }
        }
        
        if (!foundNeighbor) {
            pop(); // Backtrack
        }
    }
    
    // Ensure start position (top-left area) is accessible for Player 1
    layout[1][1] = 0;
    layout[1][2] = 0;
    layout[2][1] = 0;
    
    // Ensure start position (bottom-right area) is accessible for Player 2
    layout[MAZE_ROWS - 2][MAZE_COLS - 2] = 0;
    layout[MAZE_ROWS - 2][MAZE_COLS - 3] = 0;
    layout[MAZE_ROWS - 3][MAZE_COLS - 2] = 0;
    
    // Ensure goal position (center) is accessible
    int centerRow = MAZE_ROWS / 2;
    int centerCol = MAZE_COLS / 2;
    layout[centerRow][centerCol] = 0;
    
    // Create some additional openings for better gameplay
    for (int i = 0; i < 10; i++) {
        int row = 1 + rand() % (MAZE_ROWS - 2);
        int col = 1 + rand() % (MAZE_COLS - 2);
        layout[row][col] = 0;
    }
}

// Initialize maze with screen dimensions
Maze InitMaze(int screenWidth, int screenHeight) {
    // Seed random number generator with current time
    unsigned int seed = (unsigned int)time(NULL);
    return InitMazeWithSeed(screenWidth, screenHeight, seed);
}

// Initialize maze with specific seed
Maze InitMazeWithSeed(int screenWidth, int screenHeight, unsigned int seed) {
    // Seed random number generator with provided seed
    srand(seed);
    
    Maze maze;
    maze.cellWidth = (float)screenWidth / MAZE_COLS;
    maze.cellHeight = (float)screenHeight / MAZE_ROWS;
    
    // Generate random maze
    generateMaze(maze.layout);
    
    return maze;
}

// Draw the maze
void DrawMaze(Maze maze) {
    for (int row = 0; row < MAZE_ROWS; row++) {
        for (int col = 0; col < MAZE_COLS; col++) {
            Rectangle cell = GetCellRect(maze, row, col);
            
            if (maze.layout[row][col] == 1) {
                // Draw wall
                DrawRectangleRec(cell, DARKGRAY);
                DrawRectangleLinesEx(cell, 2, GRAY);
            } else {
                // Draw path
                DrawRectangleRec(cell, LIGHTGRAY);
            }
        }
    }
}

// Get cell rectangle for given row and column
Rectangle GetCellRect(Maze maze, int row, int col) {
    Rectangle cell = {
        col * maze.cellWidth,
        row * maze.cellHeight,
        maze.cellWidth,
        maze.cellHeight
    };
    return cell;
}

// Check if a cell is a wall
int IsWall(Maze maze, int row, int col) {
    if (row < 0 || row >= MAZE_ROWS || col < 0 || col >= MAZE_COLS) {
        return 1; // Out of bounds = wall
    }
    return maze.layout[row][col] == 1;
}


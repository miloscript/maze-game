#ifndef COLLISION_H
#define COLLISION_H

#include "raylib.h"
#include "maze.h"
#include <stdbool.h>

// Check collision between circle and rectangle
bool CheckCircleRectCollision(Vector2 center, float radius, Rectangle rect);

// Check if position would collide with maze walls
bool WouldCollideWithMaze(Vector2 position, float size, Maze maze);

// Check collision between two circles
bool CheckCircleCollision(Vector2 center1, float radius1, Vector2 center2, float radius2);

#endif // COLLISION_H


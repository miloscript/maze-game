#include "collision.h"

// Check collision between circle and rectangle
bool CheckCircleRectCollision(Vector2 center, float radius, Rectangle rect) {
    // Find the closest point on the rectangle to the circle center
    float closestX = (center.x < rect.x) ? rect.x : (center.x > rect.x + rect.width) ? rect.x + rect.width : center.x;
    float closestY = (center.y < rect.y) ? rect.y : (center.y > rect.y + rect.height) ? rect.y + rect.height : center.y;
    
    // Calculate distance between circle center and closest point
    float distanceX = center.x - closestX;
    float distanceY = center.y - closestY;
    float distanceSquared = (distanceX * distanceX) + (distanceY * distanceY);
    
    return distanceSquared < (radius * radius);
}

// Check if position would collide with maze walls
bool WouldCollideWithMaze(Vector2 position, float size, Maze maze) {
    for (int row = 0; row < MAZE_ROWS; row++) {
        for (int col = 0; col < MAZE_COLS; col++) {
            if (IsWall(maze, row, col)) {
                Rectangle wallRect = GetCellRect(maze, row, col);
                
                if (CheckCircleRectCollision(position, size, wallRect)) {
                    return true;
                }
            }
        }
    }
    return false;
}

// Check collision between two circles
bool CheckCircleCollision(Vector2 center1, float radius1, Vector2 center2, float radius2) {
    float distanceX = center1.x - center2.x;
    float distanceY = center1.y - center2.y;
    float distanceSquared = (distanceX * distanceX) + (distanceY * distanceY);
    float radiusSum = radius1 + radius2;
    
    return distanceSquared < (radiusSum * radiusSum);
}


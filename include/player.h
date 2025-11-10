#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"

// Player structure
typedef struct Player {
    Vector2 position;
    float speed;
    float size;
    Color color;
} Player;

// Initialize player at given position
Player InitPlayer(float x, float y, float size);

// Draw the player
void DrawPlayer(Player player);

#endif // PLAYER_H


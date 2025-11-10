#include "player.h"

// Initialize player at given position
Player InitPlayer(float x, float y, float size) {
    Player player = {
        .position = { x, y },
        .speed = 250.0f,
        .size = size,
        .color = BLUE
    };
    return player;
}

// Draw the player
void DrawPlayer(Player player) {
    DrawCircleV(player.position, player.size, player.color);
    DrawCircleLines(player.position.x, player.position.y, player.size, DARKBLUE);
}


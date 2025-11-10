#ifndef PICKUP_H
#define PICKUP_H

#include "raylib.h"
#include <stdbool.h>

// Pickup structure
typedef struct Pickup {
    Vector2 position;
    float size;
    Color color;
    bool collected;
    float animationTime;
} Pickup;

// Initialize pickup at given position
Pickup InitPickup(float x, float y, float size);

// Update pickup animation
void UpdatePickup(Pickup* pickup);

// Draw the pickup
void DrawPickup(Pickup pickup);

#endif // PICKUP_H


#include "pickup.h"
#include <math.h>

// Initialize pickup at given position
Pickup InitPickup(float x, float y, float size) {
    Pickup pickup = {
        .position = { x, y },
        .size = size,
        .color = GOLD,
        .collected = false,
        .animationTime = 0.0f
    };
    return pickup;
}

// Update pickup animation
void UpdatePickup(Pickup* pickup) {
    if (!(*pickup).collected) {
        (*pickup).animationTime += GetFrameTime() * 3.0f; // Animation speed
    }
}

// Draw the pickup
void DrawPickup(Pickup pickup) {
    if (!pickup.collected) {
        // Pulsing animation
        float pulse = sinf(pickup.animationTime) * 0.2f + 1.0f;
        float currentSize = pickup.size * pulse;
        
        // Draw outer glow
        DrawCircleV(pickup.position, currentSize + 5, Fade(YELLOW, 0.3f));
        
        // Draw main pickup
        DrawCircleV(pickup.position, currentSize, pickup.color);
        
        // Draw star shape in center
        DrawCircleLinesV(pickup.position, currentSize * 0.5f, ORANGE);
        
        // Draw sparkle effect
        float sparkleSize = currentSize * 0.3f;
        DrawCircleV((Vector2){pickup.position.x, pickup.position.y - currentSize * 0.6f}, sparkleSize * 0.5f, WHITE);
        DrawCircleV((Vector2){pickup.position.x + currentSize * 0.5f, pickup.position.y}, sparkleSize * 0.5f, WHITE);
        DrawCircleV((Vector2){pickup.position.x - currentSize * 0.5f, pickup.position.y}, sparkleSize * 0.5f, WHITE);
        DrawCircleV((Vector2){pickup.position.x, pickup.position.y + currentSize * 0.6f}, sparkleSize * 0.5f, WHITE);
    }
}


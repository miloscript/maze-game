#include "raylib.h"
#include "player.h"
#include "maze.h"
#include "collision.h"
#include "pickup.h"
#include "network.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Game states
typedef enum {
    PLAYING,
    WON
} GameState;

// Default network settings
#define DEFAULT_PORT 7777
#define DEFAULT_SERVER_IP "192.168.0.14"

int main(int argc, char* argv[])
{
    // Parse command line arguments for multiplayer
    NetworkMode netMode = NET_MODE_NONE;
    const char* serverIP = DEFAULT_SERVER_IP;
    int port = DEFAULT_PORT;
    
    if (argc > 1) {
        if (strcmp(argv[1], "server") == 0) {
            netMode = NET_MODE_SERVER;
            printf("Starting as SERVER\n");
        } else if (strcmp(argv[1], "client") == 0) {
            netMode = NET_MODE_CLIENT;
            if (argc > 2) {
                serverIP = argv[2];
            }
            printf("Starting as CLIENT, connecting to %s\n", serverIP);
        }
    }
    
    // Get screen size (fullscreen windowed)
    InitWindow(0, 0, "Maze Game - Multiplayer");
    ToggleFullscreen();
    
    const int screenWidth = GetScreenWidth();
    const int screenHeight = GetScreenHeight();
    
    SetTargetFPS(60);
    
    // Initialize network if multiplayer mode
    NetworkConnection netConn = {0};
    bool isMultiplayer = (netMode != NET_MODE_NONE);
    unsigned int mazeSeed = (unsigned int)time(NULL);
    
    if (isMultiplayer) {
        netConn = InitNetwork(netMode, serverIP, port);
        
        if (netMode == NET_MODE_SERVER) {
            // Server generates the seed
            mazeSeed = (unsigned int)time(NULL);
        } else {
            // Client waits for seed, use placeholder for now
            mazeSeed = 0;
        }
    }
    
    // Initialize maze (client will regenerate after receiving seed)
    Maze maze = InitMazeWithSeed(screenWidth, screenHeight, mazeSeed);
    
    // Initialize players based on network mode
    Player player;
    Player otherPlayer;
    
    if (netMode == NET_MODE_CLIENT) {
        // Client (Player 2) starts at bottom-right and is BLUE
        player = InitPlayer(
            maze.cellWidth * (MAZE_COLS - 1.5f), 
            maze.cellHeight * (MAZE_ROWS - 1.5f), 
            maze.cellWidth * 0.3f
        );
        player.color = BLUE;
        
        // Server (Player 1) is shown at top-left and is RED
        otherPlayer = InitPlayer(maze.cellWidth * 1.5f, maze.cellHeight * 1.5f, maze.cellWidth * 0.3f);
        otherPlayer.color = RED;
    } else {
        // Server (Player 1) starts at top-left
        player = InitPlayer(maze.cellWidth * 1.5f, maze.cellHeight * 1.5f, maze.cellWidth * 0.3f);
        
        // Client (Player 2) is shown at bottom-right and is BLUE
        otherPlayer = InitPlayer(
            maze.cellWidth * (MAZE_COLS - 1.5f), 
            maze.cellHeight * (MAZE_ROWS - 1.5f), 
            maze.cellWidth * 0.3f
        );
        otherPlayer.color = BLUE;
    }
    
    // Initialize pickup at center of maze
    float pickupX = maze.cellWidth * (MAZE_COLS / 2.0f);
    float pickupY = maze.cellHeight * (MAZE_ROWS / 2.0f);
    Pickup pickup = InitPickup(pickupX, pickupY, maze.cellWidth * 0.4f);
    
    // Game state
    GameState gameState = PLAYING;
    
    // Multiplayer sync
    bool seedSent = false;
    bool waitingForSeed = (netMode == NET_MODE_CLIENT);
    unsigned int pendingRestartSeed = 0;
    
    // Main game loop
    while (!WindowShouldClose())    // Detect window close button or ESC key
    {
        // Update
        float deltaTime = GetFrameTime();
        
        // Handle network communication
        if (isMultiplayer) {
            ReceiveNetworkData(&netConn);
            
            // Server: send maze seed when client connects
            if (netMode == NET_MODE_SERVER && netConn.connected && !seedSent) {
                SendMazeSeed(&netConn, mazeSeed);
                seedSent = true;
            }
            
            // Client: receive and apply maze seed
            if (netMode == NET_MODE_CLIENT && waitingForSeed) {
                if (ReceiveMazeSeed(&netConn, &mazeSeed)) {
                    // Regenerate maze with server's seed
                    maze = InitMazeWithSeed(screenWidth, screenHeight, mazeSeed);
                    
                    // Reset player positions after maze is generated
                    player.position.x = maze.cellWidth * (MAZE_COLS - 1.5f);
                    player.position.y = maze.cellHeight * (MAZE_ROWS - 1.5f);
                    otherPlayer.position.x = maze.cellWidth * 1.5f;
                    otherPlayer.position.y = maze.cellHeight * 1.5f;
                    
                    // Reset pickup
                    pickupX = maze.cellWidth * (MAZE_COLS / 2.0f);
                    pickupY = maze.cellHeight * (MAZE_ROWS / 2.0f);
                    pickup = InitPickup(pickupX, pickupY, maze.cellWidth * 0.4f);
                    
                    waitingForSeed = false;
                }
            }
            
            // Update other player's position from network
            if (netConn.connected) {
                otherPlayer.position = netConn.otherPlayerPos;
            }
            
            // Handle restart received from other player
            if (netConn.restartReceived) {
                mazeSeed = netConn.restartSeed;
                maze = InitMazeWithSeed(screenWidth, screenHeight, mazeSeed);
                
                // Reset player positions based on mode
                if (netMode == NET_MODE_CLIENT) {
                    // Client stays at bottom-right
                    player.position.x = maze.cellWidth * (MAZE_COLS - 1.5f);
                    player.position.y = maze.cellHeight * (MAZE_ROWS - 1.5f);
                    // Server position (top-left)
                    otherPlayer.position.x = maze.cellWidth * 1.5f;
                    otherPlayer.position.y = maze.cellHeight * 1.5f;
                } else {
                    // Server stays at top-left
                    player.position.x = maze.cellWidth * 1.5f;
                    player.position.y = maze.cellHeight * 1.5f;
                    // Client position (bottom-right)
                    otherPlayer.position.x = maze.cellWidth * (MAZE_COLS - 1.5f);
                    otherPlayer.position.y = maze.cellHeight * (MAZE_ROWS - 1.5f);
                }
                
                // Reset pickup
                pickupX = maze.cellWidth * (MAZE_COLS / 2.0f);
                pickupY = maze.cellHeight * (MAZE_ROWS / 2.0f);
                pickup = InitPickup(pickupX, pickupY, maze.cellWidth * 0.4f);
                
                // Reset game state
                gameState = PLAYING;
                
                // Send ACK back to confirm we've restarted
                SendRestartAck(&netConn);
                
                // Clear the restart flag
                netConn.restartReceived = false;
            }
            
            // Handle restart ACK received - apply pending restart
            if (netConn.restartAckReceived && netConn.waitingForRestartAck) {
                mazeSeed = pendingRestartSeed;
                maze = InitMazeWithSeed(screenWidth, screenHeight, mazeSeed);
                
                // Reset player positions based on mode
                if (netMode == NET_MODE_CLIENT) {
                    // Client stays at bottom-right
                    player.position.x = maze.cellWidth * (MAZE_COLS - 1.5f);
                    player.position.y = maze.cellHeight * (MAZE_ROWS - 1.5f);
                    // Server position (top-left)
                    otherPlayer.position.x = maze.cellWidth * 1.5f;
                    otherPlayer.position.y = maze.cellHeight * 1.5f;
                } else {
                    // Server stays at top-left
                    player.position.x = maze.cellWidth * 1.5f;
                    player.position.y = maze.cellHeight * 1.5f;
                    // Client position (bottom-right)
                    otherPlayer.position.x = maze.cellWidth * (MAZE_COLS - 1.5f);
                    otherPlayer.position.y = maze.cellHeight * (MAZE_ROWS - 1.5f);
                }
                
                // Reset pickup
                pickupX = maze.cellWidth * (MAZE_COLS / 2.0f);
                pickupY = maze.cellHeight * (MAZE_ROWS / 2.0f);
                pickup = InitPickup(pickupX, pickupY, maze.cellWidth * 0.4f);
                
                // Reset game state
                gameState = PLAYING;
                
                // Clear the flags
                netConn.waitingForRestartAck = false;
                netConn.restartAckReceived = false;
            }
        }
        
        // Check for restart key (R) - only if not already waiting for ACK
        if (IsKeyPressed(KEY_R) && !netConn.waitingForRestartAck) {
            // Generate new maze seed
            unsigned int newMazeSeed = (unsigned int)time(NULL);
            
            if (isMultiplayer && netConn.connected) {
                // In multiplayer, wait for ACK before applying restart
                pendingRestartSeed = newMazeSeed;
                netConn.waitingForRestartAck = true;
                SendRestart(&netConn, newMazeSeed);
                printf("Waiting for other player to acknowledge restart...\n");
            } else {
                // Single player - apply immediately
                mazeSeed = newMazeSeed;
                maze = InitMazeWithSeed(screenWidth, screenHeight, mazeSeed);
                
                // Reset player positions based on mode
                if (netMode == NET_MODE_CLIENT) {
                    // Client stays at bottom-right
                    player.position.x = maze.cellWidth * (MAZE_COLS - 1.5f);
                    player.position.y = maze.cellHeight * (MAZE_ROWS - 1.5f);
                    // Server position (top-left)
                    otherPlayer.position.x = maze.cellWidth * 1.5f;
                    otherPlayer.position.y = maze.cellHeight * 1.5f;
                } else {
                    // Server stays at top-left
                    player.position.x = maze.cellWidth * 1.5f;
                    player.position.y = maze.cellHeight * 1.5f;
                    // Client position (bottom-right)
                    otherPlayer.position.x = maze.cellWidth * (MAZE_COLS - 1.5f);
                    otherPlayer.position.y = maze.cellHeight * (MAZE_ROWS - 1.5f);
                }
                
                // Reset pickup
                pickupX = maze.cellWidth * (MAZE_COLS / 2.0f);
                pickupY = maze.cellHeight * (MAZE_ROWS / 2.0f);
                pickup = InitPickup(pickupX, pickupY, maze.cellWidth * 0.4f);
                
                // Reset game state
                gameState = PLAYING;
            }
        }
        
        if (gameState == PLAYING && !netConn.waitingForRestartAck && !waitingForSeed) {
            // Store old position for collision resolution
            Vector2 oldPosition = player.position;
            Vector2 newPosition = player.position;
            
            // Movement input (WASD or Arrow keys)
            if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D)) newPosition.x += player.speed * deltaTime;
            if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A)) newPosition.x -= player.speed * deltaTime;
            if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S)) newPosition.y += player.speed * deltaTime;
            if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W)) newPosition.y -= player.speed * deltaTime;
            
            // Check collision with maze walls
            if (!WouldCollideWithMaze(newPosition, player.size, maze)) {
                player.position = newPosition;
            } else {
                // Try moving only horizontally
                Vector2 horizontalPosition = oldPosition;
                horizontalPosition.x = newPosition.x;
                if (!WouldCollideWithMaze(horizontalPosition, player.size, maze)) {
                    player.position = horizontalPosition;
                } else {
                    // Try moving only vertically
                    Vector2 verticalPosition = oldPosition;
                    verticalPosition.y = newPosition.y;
                    if (!WouldCollideWithMaze(verticalPosition, player.size, maze)) {
                        player.position = verticalPosition;
                    }
                }
            }
            
            // Update pickup animation
            UpdatePickup(&pickup);
            
            // Check if player collected the pickup
            if (!pickup.collected && CheckCircleCollision(player.position, player.size, pickup.position, pickup.size)) {
                pickup.collected = true;
                gameState = WON;
            }
            
            // Send position to other player
            if (isMultiplayer && netConn.connected) {
                SendPosition(&netConn, player.position);
            }
        }
        
        // Draw
        BeginDrawing();
        
            ClearBackground(BLACK);
            
            // Draw maze
            DrawMaze(maze);
            
            // Draw pickup (if not collected)
            DrawPickup(pickup);
            
            // Draw players
            DrawPlayer(player);
            
            // Draw other player if in multiplayer mode
            if (isMultiplayer && netConn.connected) {
                DrawPlayer(otherPlayer);
            }
            
            // Draw UI based on game state
            if (gameState == PLAYING) {
                DrawText("Use WASD or Arrow Keys to navigate the maze", 10, 10, 20, WHITE);
                DrawText("Find the golden pickup in the center!", 10, 35, 20, YELLOW);
                DrawText("Press R to restart with a new maze", 10, 60, 20, GREEN);
                DrawText("Press ESC to exit", 10, 85, 20, WHITE);
                
                // Show connection status
                if (isMultiplayer) {
                    if (netConn.connected) {
                        if (netConn.waitingForRestartAck) {
                            DrawText("Waiting for other player to sync...", 10, 110, 20, YELLOW);
                        } else {
                            const char* modeText = (netMode == NET_MODE_SERVER) ? "SERVER - Connected" : "CLIENT - Connected";
                            DrawText(modeText, 10, 110, 20, LIME);
                        }
                    } else {
                        const char* modeText = (netMode == NET_MODE_SERVER) ? "SERVER - Waiting..." : "CLIENT - Connecting...";
                        DrawText(modeText, 10, 110, 20, ORANGE);
                    }
                    
                    // Show waiting for seed status
                    if (waitingForSeed) {
                        DrawText("Receiving maze from server...", 10, 135, 20, YELLOW);
                    }
                }
            } else if (gameState == WON) {
                // Win screen overlay
                DrawRectangle(0, 0, screenWidth, screenHeight, Fade(BLACK, 0.7f));
                
                // Win message
                const char* winText = "YOU WIN!";
                int fontSize = 80;
                int textWidth = MeasureText(winText, fontSize);
                DrawText(winText, screenWidth/2 - textWidth/2, screenHeight/2 - 100, fontSize, GOLD);
                
                const char* congratsText = "You found the treasure!";
                int congratsFontSize = 30;
                int congratsWidth = MeasureText(congratsText, congratsFontSize);
                DrawText(congratsText, screenWidth/2 - congratsWidth/2, screenHeight/2, congratsFontSize, WHITE);
                
                const char* restartText = "Press R for a new maze";
                int restartFontSize = 25;
                int restartWidth = MeasureText(restartText, restartFontSize);
                DrawText(restartText, screenWidth/2 - restartWidth/2, screenHeight/2 + 60, restartFontSize, GREEN);
                
                const char* exitText = "Press ESC to exit";
                int exitFontSize = 25;
                int exitWidth = MeasureText(exitText, exitFontSize);
                DrawText(exitText, screenWidth/2 - exitWidth/2, screenHeight/2 + 95, exitFontSize, LIGHTGRAY);
            }
            
            // Draw FPS counter
            DrawFPS(screenWidth - 100, 10);
        
        EndDrawing();
    }
    
    // Cleanup
    if (isMultiplayer) {
        CloseNetwork(&netConn);
    }
    
    CloseWindow();
    
    return 0;
}


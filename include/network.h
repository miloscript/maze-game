#ifndef NETWORK_H
#define NETWORK_H

#include "raylib.h"
#include <stdbool.h>

// Network modes
typedef enum {
    NET_MODE_NONE,
    NET_MODE_SERVER,
    NET_MODE_CLIENT
} NetworkMode;

// Network packet types
typedef enum {
    PACKET_POSITION = 1,
    PACKET_MAZE_SEED = 2,
    PACKET_RESTART = 3,
    PACKET_WIN = 4
} PacketType;

// Position packet
typedef struct {
    PacketType type;
    float x;
    float y;
} PositionPacket;

// Maze seed packet
typedef struct {
    PacketType type;
    unsigned int seed;
} MazeSeedPacket;

// Restart packet
typedef struct {
    PacketType type;
    unsigned int newSeed;
} RestartPacket;

// Network connection
typedef struct {
    int socket;
    int clientSocket;
    NetworkMode mode;
    bool connected;
    Vector2 otherPlayerPos;
    bool restartReceived;
    unsigned int restartSeed;
} NetworkConnection;

// Initialize network (server or client)
NetworkConnection InitNetwork(NetworkMode mode, const char* address, int port);

// Send player position
void SendPosition(NetworkConnection* conn, Vector2 position);

// Receive updates from other player (non-blocking)
void ReceiveNetworkData(NetworkConnection* conn);

// Send maze seed to client
void SendMazeSeed(NetworkConnection* conn, unsigned int seed);

// Receive maze seed from server
bool ReceiveMazeSeed(NetworkConnection* conn, unsigned int* seed);

// Send restart signal with new seed
void SendRestart(NetworkConnection* conn, unsigned int newSeed);

// Close network connection
void CloseNetwork(NetworkConnection* conn);

#endif // NETWORK_H


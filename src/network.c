#include "network.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <errno.h>

// Set socket to non-blocking mode
static void setNonBlocking(int sock) {
    int flags = fcntl(sock, F_GETFL, 0);
    fcntl(sock, F_SETFL, flags | O_NONBLOCK);
}

// Initialize network connection
NetworkConnection InitNetwork(NetworkMode mode, const char* address, int port) {
    NetworkConnection conn = {0};
    conn.mode = mode;
    conn.connected = false;
    conn.socket = -1;
    conn.clientSocket = -1;
    conn.otherPlayerPos = (Vector2){0, 0};
    conn.restartReceived = false;
    conn.restartSeed = 0;
    conn.waitingForRestartAck = false;
    conn.restartAckReceived = false;
    
    if (mode == NET_MODE_SERVER) {
        // Create server socket
        conn.socket = socket(AF_INET, SOCK_STREAM, 0);
        if (conn.socket < 0) {
            printf("ERROR: Failed to create server socket\n");
            return conn;
        }
        
        // Set socket options
        int opt = 1;
        setsockopt(conn.socket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));
        
        // Bind to port
        struct sockaddr_in serverAddr = {0};
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_addr.s_addr = INADDR_ANY;
        serverAddr.sin_port = htons(port);
        
        if (bind(conn.socket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
            printf("ERROR: Failed to bind server socket\n");
            close(conn.socket);
            conn.socket = -1;
            return conn;
        }
        
        // Listen for connections
        listen(conn.socket, 1);
        setNonBlocking(conn.socket);
        
        printf("SERVER: Waiting for client connection on port %d...\n", port);
        
    } else if (mode == NET_MODE_CLIENT) {
        // Create client socket
        conn.socket = socket(AF_INET, SOCK_STREAM, 0);
        if (conn.socket < 0) {
            printf("ERROR: Failed to create client socket\n");
            return conn;
        }
        
        // Connect to server
        struct sockaddr_in serverAddr = {0};
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_port = htons(port);
        inet_pton(AF_INET, address, &serverAddr.sin_addr);
        
        printf("CLIENT: Connecting to %s:%d...\n", address, port);
        
        if (connect(conn.socket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0) {
            printf("ERROR: Failed to connect to server\n");
            close(conn.socket);
            conn.socket = -1;
            return conn;
        }
        
        setNonBlocking(conn.socket);
        conn.connected = true;
        printf("CLIENT: Connected to server!\n");
    }
    
    return conn;
}

// Send player position
void SendPosition(NetworkConnection* conn, Vector2 position) {
    if (!conn->connected) return;
    
    PositionPacket packet = {0};
    packet.type = PACKET_POSITION;
    packet.x = position.x;
    packet.y = position.y;
    
    int sock = (conn->mode == NET_MODE_SERVER && conn->clientSocket >= 0) ? 
                conn->clientSocket : conn->socket;
    
    if (sock >= 0) {
        send(sock, &packet, sizeof(packet), 0);
    }
}

// Send maze seed to client
void SendMazeSeed(NetworkConnection* conn, unsigned int seed) {
    if (conn->mode != NET_MODE_SERVER || !conn->connected) return;
    
    MazeSeedPacket packet = {0};
    packet.type = PACKET_MAZE_SEED;
    packet.seed = seed;
    
    if (conn->clientSocket >= 0) {
        send(conn->clientSocket, &packet, sizeof(packet), 0);
        printf("SERVER: Sent maze seed: %u\n", seed);
    }
}

// Receive maze seed from server
bool ReceiveMazeSeed(NetworkConnection* conn, unsigned int* seed) {
    if (conn->mode != NET_MODE_CLIENT || !conn->connected) return false;
    
    MazeSeedPacket packet = {0};
    ssize_t received = recv(conn->socket, &packet, sizeof(packet), 0);
    
    if (received == sizeof(packet) && packet.type == PACKET_MAZE_SEED) {
        *seed = packet.seed;
        printf("CLIENT: Received maze seed: %u\n", *seed);
        return true;
    }
    
    return false;
}

// Send restart signal
void SendRestart(NetworkConnection* conn, unsigned int newSeed) {
    if (!conn->connected) return;
    
    RestartPacket packet = {0};
    packet.type = PACKET_RESTART;
    packet.newSeed = newSeed;
    
    int sock = (conn->mode == NET_MODE_SERVER && conn->clientSocket >= 0) ? 
                conn->clientSocket : conn->socket;
    
    if (sock >= 0) {
        send(sock, &packet, sizeof(packet), 0);
        printf("Sent restart request with seed: %u\n", newSeed);
    }
}

// Send restart acknowledgment
void SendRestartAck(NetworkConnection* conn) {
    if (!conn->connected) return;
    
    RestartAckPacket packet = {0};
    packet.type = PACKET_RESTART_ACK;
    
    int sock = (conn->mode == NET_MODE_SERVER && conn->clientSocket >= 0) ? 
                conn->clientSocket : conn->socket;
    
    if (sock >= 0) {
        send(sock, &packet, sizeof(packet), 0);
        printf("Sent restart ACK\n");
    }
}

// Receive network data (non-blocking)
void ReceiveNetworkData(NetworkConnection* conn) {
    // Server: check for new client connection
    if (conn->mode == NET_MODE_SERVER && !conn->connected && conn->socket >= 0) {
        struct sockaddr_in clientAddr;
        socklen_t clientLen = sizeof(clientAddr);
        conn->clientSocket = accept(conn->socket, (struct sockaddr*)&clientAddr, &clientLen);
        
        if (conn->clientSocket >= 0) {
            setNonBlocking(conn->clientSocket);
            conn->connected = true;
            printf("SERVER: Client connected!\n");
        }
    }
    
    // Receive data
    if (conn->connected) {
        int sock = (conn->mode == NET_MODE_SERVER && conn->clientSocket >= 0) ? 
                    conn->clientSocket : conn->socket;
        
        if (sock >= 0) {
            char buffer[256];
            ssize_t received = recv(sock, buffer, sizeof(buffer), 0);
            
            if (received > 0) {
                // Process packets
                PacketType* type = (PacketType*)buffer;
                
                if (*type == PACKET_POSITION && received >= (ssize_t)sizeof(PositionPacket)) {
                    PositionPacket* packet = (PositionPacket*)buffer;
                    conn->otherPlayerPos.x = packet->x;
                    conn->otherPlayerPos.y = packet->y;
                } else if (*type == PACKET_RESTART && received >= (ssize_t)sizeof(RestartPacket)) {
                    RestartPacket* packet = (RestartPacket*)buffer;
                    conn->restartReceived = true;
                    conn->restartSeed = packet->newSeed;
                    printf("Received restart with seed: %u\n", packet->newSeed);
                } else if (*type == PACKET_RESTART_ACK && received >= (ssize_t)sizeof(RestartAckPacket)) {
                    conn->restartAckReceived = true;
                    printf("Received restart ACK\n");
                }
            } else if (received == 0) {
                // Connection closed
                printf("Connection closed by other player\n");
                conn->connected = false;
            }
        }
    }
}

// Close network connection
void CloseNetwork(NetworkConnection* conn) {
    if (conn->clientSocket >= 0) {
        close(conn->clientSocket);
        conn->clientSocket = -1;
    }
    if (conn->socket >= 0) {
        close(conn->socket);
        conn->socket = -1;
    }
    conn->connected = false;
}


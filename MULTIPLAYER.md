# Multiplayer Setup Guide

## Overview

The maze game now supports 2-player multiplayer over local network (WiFi). One player hosts as a **server**, and the other connects as a **client**.

## How It Works

- **Server (Host)**: Generates the maze and waits for client to connect
- **Client**: Connects to server and receives the maze seed
- **Synchronization**:
  - Both players see the same randomly generated maze
  - Player positions are synchronized in real-time
  - Both players start at opposite corners (Player 1: top-left, Player 2: bottom-right)
  - Both players can see each other moving
  - First player to reach the treasure wins

## Network Configuration

### Default Settings

- **Port**: `7777`
- **Default Server IP**: `192.168.1.100` (you need to change this)

### Changing the Server IP Address

Edit the file `main.c` and find this line (line 21):

```c
#define DEFAULT_SERVER_IP "192.168.1.100"
```

Replace `192.168.1.100` with the actual IP address of the server computer.

## Finding Your IP Address

### On macOS (Server computer):

```bash
ifconfig | grep "inet " | grep -v 127.0.0.1
```

Or go to **System Settings → Network** and look for your local IP address.

### On Linux (Client computer):

```bash
ip addr show | grep "inet " | grep -v 127.0.0.1
```

Or use:

```bash
hostname -I
```

Typical local network IPs start with:

- `192.168.x.x`
- `10.0.x.x`
- `172.16.x.x` through `172.31.x.x`

## Step-by-Step Setup

### 1. Compile the Game

**On macOS (your computer):**

```bash
cd /Users/user/www/mare/game
make clean && make
```

**On Linux (other computer):**

```bash
cd /path/to/game
make clean && make
```

### 2. Update the Server IP

On **both computers**, edit `main.c` line 21 to set the correct server IP:

```c
#define DEFAULT_SERVER_IP "192.168.1.XXX"  // Replace with actual server IP
```

Then recompile:

```bash
make clean && make
```

### 3. Start the Server (macOS)

On your macOS computer:

```bash
./game server
```

You should see:

```
Starting as SERVER
SERVER: Waiting for client connection on port 7777...
```

The game window will open, showing "SERVER - Waiting..." status.

### 4. Start the Client (Linux)

On the Linux computer:

```bash
./game client
```

Or explicitly specify the server IP:

```bash
./game client 192.168.1.XXX
```

You should see:

```
Starting as CLIENT, connecting to 192.168.1.XXX
CLIENT: Connected to server!
```

### 5. Play!

Once connected:

- Both players will see "Connected" status in green
- Both players share the same maze (synced by seed)
- **Blue circle**: Player 1 (server/you)
- **Red circle**: Player 2 (client/other player)
- Both players can move independently
- First to reach the golden treasure wins!
- Press **R** to restart with a new maze (syncs to both players)

## Troubleshooting

### Connection Issues

**1. "Failed to connect to server"**

- Verify both computers are on the same WiFi network
- Check the server IP address is correct
- Make sure the server is running first
- Check firewall settings (port 7777 must be open)

**2. Firewall Configuration**

**macOS:**

```bash
# Allow incoming connections on port 7777
# Go to: System Settings → Network → Firewall
# Add exception for the game or allow incoming connections
```

**Linux:**

```bash
# Allow port 7777
sudo ufw allow 7777/tcp
# Or temporarily disable firewall for testing
sudo ufw disable
```

**3. Test Network Connectivity**

From the Linux computer, test if you can reach the macOS server:

```bash
ping 192.168.1.XXX
telnet 192.168.1.XXX 7777  # Should connect when server is running
```

### Performance Issues

- Both computers should be on the same local network for best performance
- Avoid using VPN which may introduce latency
- Close unnecessary applications to free up bandwidth

### Re-synchronization

If players get out of sync:

- Press **R** to restart with a new maze
- The server will send the new maze seed to the client
- Both players return to their starting positions

## Advanced Configuration

### Changing the Port

Edit `main.c` line 20:

```c
#define DEFAULT_PORT 7777  // Change to your preferred port
```

### Running as Client with Custom IP

You can specify a different server IP when starting:

```bash
./game client 192.168.1.50  # Connect to specific IP
```

## Technical Details

### Network Protocol

- **Transport**: TCP (reliable, connection-oriented)
- **Packets**:
  - Position updates: Sent continuously during gameplay
  - Maze seed: Sent once when client connects
  - Restart signal: Sent when either player presses R

### Architecture

- **Server-Client model**: Server authoritative for maze generation
- **P2P communication**: Direct position updates between players
- **Non-blocking I/O**: Game doesn't freeze waiting for network
- **Cross-platform**: Uses BSD sockets (works on macOS, Linux, Windows)

## Playing Solo

To play without multiplayer, just run:

```bash
./game
```

(No arguments = single-player mode)

## Tips

1. **Start server first**: Always start the server before the client
2. **Same network**: Ensure both computers are on the same WiFi
3. **Firewall**: Port 7777 must be accessible
4. **IP address**: Use `192.168.x.x` format for local networks
5. **Testing**: Test connection with `ping` before starting the game

## Example Session

**Computer 1 (macOS - Server):**

```bash
$ ifconfig | grep "inet "
        inet 192.168.1.105 netmask 0xffffff00 broadcast 192.168.1.255
$ ./game server
Starting as SERVER
SERVER: Waiting for client connection on port 7777...
SERVER: Client connected!
SERVER: Sent maze seed: 1699876543
```

**Computer 2 (Linux - Client):**

```bash
$ hostname -I
192.168.1.120
$ ./game client 192.168.1.105
Starting as CLIENT, connecting to 192.168.1.105
CLIENT: Connected to server!
CLIENT: Received maze seed: 1699876543
```

Both players now see the same maze and can race to the treasure!

# minitalk

## 📖 About

**minitalk** is a project from the 42 School curriculum. The goal of the project is to create a small client-server communication system using only UNIX signals.

The client sends a string to the server by encoding each character into bits and transmitting those bits one by one using `SIGUSR1` and `SIGUSR2`. The server receives the signals, reconstructs the original characters, and prints the complete message.

The project provides practical experience with UNIX signals, process communication, bitwise operations, process IDs, and asynchronous event handling in C.

## ⚙️ How It Works

The program consists of two executables:

- `server` — Receives and reconstructs messages.
- `client` — Converts a message into bits and sends them to the server.

The server first displays its **PID (Process ID)**:

```text
Server PID: 4242
```

The client uses this PID to send signals to the correct server process:

```bash
./client 4242 "Hello 42!"
```

The server then receives and prints:

```text
Hello 42!
```

## 🧠 Communication Process

Communication is performed entirely using two UNIX signals:

| Signal    | Bit |
| --------- | --- |
| `SIGUSR1` | `0` |
| `SIGUSR2` | `1` |

Each character is represented by its binary value and transmitted bit by bit.

For example, the character:

```text
'A'
```

has the ASCII value:

```text
65
```

which is represented in binary as:

```text
01000001
```

The client sends the corresponding sequence of `SIGUSR1` and `SIGUSR2` signals to the server.

Conceptually:

```text
Client                               Server

"Hi"
 │
 ▼
Convert characters to bits
 │
 ▼
01001000 01101001
 │
 ▼
SIGUSR1 / SIGUSR2  ───────────────► Receive signals
                                      │
                                      ▼
                                 Rebuild bits
                                      │
                                      ▼
                                 Rebuild chars
                                      │
                                      ▼
                                    "Hi"
```

## 🔢 Bitwise Operations

Bitwise operations are used to extract and reconstruct individual bits.

On the client side, each bit of a character can be inspected using bit shifting and masking.

Conceptually:

```c
(character >> bit_position) & 1
```

The server performs the reverse operation by combining the received bits until a complete character has been reconstructed.

This makes `minitalk` a practical introduction to binary data representation and bit manipulation.

## 📡 UNIX Signals

The project uses:

```c
SIGUSR1
SIGUSR2
```

Signals are sent using:

```c
kill()
```

and handled by the server using signal-handling mechanisms such as:

```c
sigaction()
```

Unlike normal function calls, signals can arrive asynchronously. The server therefore needs to maintain enough state to reconstruct the message correctly across multiple signal-handler executions.

## 🔄 Message Transmission

A message is transmitted character by character:

```text
Message
   │
   ▼
Character
   │
   ▼
8 Bits
   │
   ▼
Signals
   │
   ▼
Server
   │
   ▼
Character
   │
   ▼
Message
```

After all eight bits of a character have been received, the server reconstructs and prints that character.

The process continues until the complete message has been transmitted.

## ⭐ Bonus

The bonus implementation improves communication reliability and supports extended character sets.

### Server Acknowledgment

After receiving data from the client, the server sends an acknowledgment signal back to confirm successful reception.

Conceptually:

```text
CLIENT                         SERVER

   │                              │
   │────── Send bit ─────────────►│
   │                              │
   │◄──── Acknowledgment ─────────│
   │                              │
   │────── Send next bit ────────►│
   │                              │
```

This synchronization prevents the client from sending signals faster than the server can reliably process them.

The client waits for the server's acknowledgment before continuing with the next transmission.

### Unicode Support

The bonus version also supports Unicode characters represented using UTF-8.

For example:

```bash
./client 4242 "Hello 👋 42!"
```

The server can reconstruct and display the transmitted UTF-8 byte sequence correctly.

Since the communication operates on bytes, UTF-8 characters consisting of multiple bytes are transmitted byte by byte.

### Multiple Clients

The server can receive messages from different client processes while keeping track of the sender through its PID.

This requires careful handling of communication state so that signals are associated with the correct client.

## 🚀 Getting Started

### Prerequisites

You will need:

- A C compiler such as `cc` or `gcc`
- `make`
- A UNIX-like operating system with POSIX signal support

### Compilation

Clone the repository:

```bash
git clone <repository-url>
cd minitalk
```

Compile the mandatory version:

```bash
make
```

Compile the bonus version:

```bash
make bonus
```

Other available commands:

```bash
make clean
make fclean
make re
```

## 💻 Usage

First, start the server:

```bash
./server
```

The server will display its PID:

```text
Server PID: 4242
```

Open another terminal and start the client using the server PID:

```bash
./client 4242 "Hello 42!"
```

The message will appear in the server terminal:

```text
Hello 42!
```

### Bonus

Run the bonus server:

```bash
./server_bonus
```

Then send a message using the bonus client:

```bash
./client_bonus <SERVER_PID> "Hello 👋 from minitalk!"
```

## 🧪 Concepts Practiced

This project focuses on several important system programming concepts:

- UNIX signals
- Inter-process communication (IPC)
- Process IDs
- Signal handlers
- `sigaction()`
- `kill()`
- Bitwise operations
- Binary representation
- Static state
- Asynchronous communication
- Client-server architecture

The bonus part additionally introduces:

- Client-server synchronization
- Signal acknowledgments
- More reliable data transmission
- UTF-8 / Unicode handling
- Multiple client handling

## 🛠️ Built With

- C
- POSIX signals
- Make
- CC

## 🎓 42 Project

This project was developed as part of the curriculum at **42 School**.

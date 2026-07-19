# NITTALK – Secure File Transfer System (Levels 1–4)

## Overview

Nittalk is a lightweight, terminal-based file transfer tool built entirely in C using low-level system programming concepts. The goal of this project was to progressively build a system starting from a simple shell and ending with a secure, encrypted communication protocol without relying on external libraries.

Each level added a new layer of functionality, ultimately resulting in a secure file transfer system capable of resisting basic network sniffing.


## Level 1 – Custom Shell

We began by implementing a basic interactive shell:
- Used `fgets()` and `strtok()` to parse user input
- Built a loop to continuously accept commands
- Introduced a custom command: `nittalk`

This level established the structure for integrating networking commands later.

## Level 2 – File Transfer over TCP

In this stage, we implemented file transfer using sockets:
- Used TCP socket APIs such as `socket()`, `bind()`, `listen()`, `accept()`, and `connect()`
- Sender reads a file using `fopen()` and transmits it byte-by-byte
- Receiver writes incoming data to a file

### Commands:
- `nittalk -listen <port>` starts the receiver
- `nittalk -s <IP> -f <file>` sends a file

At this point, file transfer was functional but all data was transmitted in plaintext.


## Level 3 – Encryption Layer

This level focused on securing communication using basic cryptographic techniques.

### Diffie-Hellman Key Exchange
Instead of sending a secret key directly:
- Each side generates a private value (`a`, `b`)
- Public values (`A`, `B`) are exchanged
- Both sides independently compute the same shared key `K`

This ensures the key is never transmitted over the network.

### Modular Exponentiation
To handle large exponentiation safely:
- Implemented the square-and-multiply algorithm
- Avoided using `pow()` due to overflow risks


### Keystream Generator
- Used a Linear Congruential Generator (LCG)
- Seeded using the shared key `K`
- Generates a deterministic sequence of pseudo-random bytes


### XOR Stream Cipher
Encryption and decryption are performed using XOR:

- Encryption:
  `cipher = data ^ keystream`

- Decryption:
  `data = cipher ^ keystream`

After this step, transmitted data appears as random noise to any network observer.

---

## Level 4 – Protocol Enhancement (Header Support)

To improve reliability and structure, a simple protocol was introduced.

### File Header
Before sending file data, the sender transmits:
- Filename
- File size

### Improvements:
- Receiver knows exactly how many bytes to read
- Prevents incomplete or infinite reads
- Preserves original filename during transfer

This makes the system closer to a real-world file transfer protocol.


## Security Analysis

- Data is encrypted before transmission
- Shared key is never transmitted directly
- Resistant to basic packet sniffing
- Diffie-Hellman prevents straightforward key interception


## Limitations

- Uses small prime values, not suitable for real-world cryptographic security
- LCG is not cryptographically strong
- No protection against Man-in-the-Middle (MITM) attacks
- No authentication mechanism


## Conclusion

This project demonstrates how low-level networking and basic cryptographic concepts can be combined to build a secure communication system from scratch in C. It highlights practical understanding of sockets, data handling, and encryption techniques, while providing insight into how secure communication systems function internally.

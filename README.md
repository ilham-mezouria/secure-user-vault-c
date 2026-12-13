# Secure User Vault (C)

A lightweight user authentication and credential management system developed in **C**. This project demonstrates binary file handling, bitwise encryption, and security event logging.

## Features
- **Binary Storage (`users.dat`):** Fast serialization and deserialization of user structures (`fread` / `fwrite`).
- **Bitwise XOR Encryption:** Passwords are encrypted in memory before being written to disk (never stored in plaintext).
- **Security Audit Trail (`audit.log`):** Automated timestamped logging of account creations, successful logins, and failed authentication attempts.

## How to Compile & Run
```bash
gcc vault.c -o vault
./vault
```

## Concepts Applied
- C Structures (`struct`) & Pointers
- Binary & Text File I/O (`fopen`, `fwrite`, `fread`, `fprintf`)
- Bitwise Operations (`^` XOR) & System Time (`<time.h>`)
-

# C++ Password Management System

A console-based password manager built in modern C++ (C++17). Stores credentials in an
encrypted vault file protected by a master password.

## Features

- **Master password login** — hashed with SHA-256 (self-implemented), never stored in plain text
- **Encrypted vault storage** — entries encrypted with a key-stream cipher derived from your master password before being written to disk
- **Add / View / Search / Update / Delete** credentials
- **Random password generator** — customizable length, symbols, numbers
- **Password strength checker** — Weak / Medium / Strong rating
- **Duplicate password detection** — warns if the same password is reused across sites
- **Login attempt limiting** — locks after 3 failed attempts
- **Auto-lock on inactivity** — re-asks for the master password after idle timeout
- **Category tagging** — organize entries (Social, Banking, Work, etc.)

## File Structure

```
PasswordManager/
├── main.cpp                 // CLI menu + login flow
├── vault.h / vault.cpp       // Entry struct + VaultManager (add/view/update/delete/search, save/load)
├── encryption.h / encryption.cpp   // Key-derived cipher + master password hashing
├── sha256.h / sha256.cpp     // Self-contained SHA-256 implementation
├── password_generator.h / .cpp     // Random password generator + strength checker
├── file_handler.h / .cpp     // Raw file read/write helpers
├── data/                     // vault.dat and master.hash get created here at runtime
└── README.md
```

## Build

```bash
g++ -std=c++17 -Wall main.cpp vault.cpp encryption.cpp sha256.cpp password_generator.cpp file_handler.cpp -o password_manager
```

## Run

```bash
./password_manager
```

On first run it will ask you to create a master password. On later runs it will ask you to
log in with that same master password.

## Security Notes (important for your README/portfolio writeup)

- Passwords are **never** written to disk in plain text — they are encrypted using a key
  stream derived from repeated SHA-256 hashing of your master password before being hex-encoded
  and saved to `data/vault.dat`.
- The master password itself is never stored — only its salted SHA-256 hash is saved to
  `data/master.hash`, and login compares hashes, not raw passwords.
- **This is a portfolio-grade encryption scheme, not production-grade.** For a real product
  you'd swap the custom cipher for a vetted library implementation like AES-256-GCM
  (e.g. via OpenSSL), and use a unique random salt per user instead of the static salt used here.
- Being upfront about this tradeoff in your README/interview talking points shows maturity —
  it's exactly the kind of detail that stands out in a portfolio review.

## Possible Future Enhancements

- Swap custom cipher for OpenSSL AES-256-GCM
- Per-user random salt instead of static salt
- Clipboard copy with auto-clear after N seconds
- Encrypted export/import for backups
- GUI (Qt) or web frontend with this as the backend

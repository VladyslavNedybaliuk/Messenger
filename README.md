# Messenger

A client-server messenger written in C++ with Qt 6. The client is a Qt Quick (QML) application built with the MVVM pattern, the server is a Qt `QSslServer` with an SQLite database. All traffic is encrypted with TLS 1.2.

## Features

- Registration, login by password and by token, logout, password recovery by a shared code
- Direct and group chats, group avatar, description, owner and administrators, membership service messages
- Message history loaded in pages, unread counters, read receipts, typing indicator, online status and last seen
- Reply, copy, forward, emoji panel
- Search by users, chats and messages (in the current chat and across all chats) with highlighting
- User profiles with avatars, about and birthday
- Light and dark themes, adjustable text size, desktop notifications
- Android build of the client (emulator or phone)

## Architecture

```
Messenger
|-- Client    Qt Quick client: QML views, view models, models, services, local SQLite cache
|-- Server    TLS server: session, handlers, services, SQLite tables
`-- common    Shared protocol types and serialization
```

The protocol is a binary stream over TLS: a 32-bit big-endian frame length, a message type byte and a payload written with `QDataStream`. The `Action` enum in `common/inc/MessageTypes.hpp` is append-only.

The server authenticates every session, stores passwords as PBKDF2 hashes with a random salt and pushes updates (new messages, presence, read marks, typing) to connected members.

## Requirements

- Qt 6.8 or newer (developed with Qt 6.10.1), modules Core, Gui, Network, Sql, Quick, QuickControls2, Widgets
- CMake 3.16 or newer and a C++17 compiler (MinGW 64-bit on Windows)
- OpenSSL command line tool to generate a certificate
- For Android: the Android Qt kit, NDK and SDK

## Build

```
cmake -S . -B build -DCMAKE_PREFIX_PATH=<path to Qt>
cmake --build build
```

Qt Creator can open the root `CMakeLists.txt` directly. After adding or removing source files run CMake again.

## Certificate

The server needs `server.crt` and `server.key` in its working directory. The client trusts the self-signed certificate `server.crt` placed next to the executable. Generate them for the address the clients use:

```
scripts\gen-cert.ps1 -Host <server IP or name>
```

The certificate covers the given address, `127.0.0.1`, `10.0.2.2` and `localhost`. Never commit `server.key`. After the certificate is regenerated, rebuild the client so that it contains the new copy.

## Run

Server (listens on port 1234 by default):

```
appServer
```

Client:

```
appClient
```

The client connects to the host from `MESSENGER_HOST`. On the Android emulator the default host is `10.0.2.2`, which points to the computer running the server.

## Configuration

| Variable | Used by | Meaning |
|---|---|---|
| `MESSENGER_TLS_CERT`, `MESSENGER_TLS_KEY` | server | Paths to the certificate and the private key |
| `MESSENGER_TLS13` | server | Set to `1` to allow TLS 1.2 and newer instead of TLS 1.2 only |
| `MESSENGER_RESET_CODE` | server | Shared code for password recovery. An empty value disables recovery |
| `MESSENGER_HOST`, `MESSENGER_PORT` | client | Server address and port |
| `MESSENGER_CA` | client | Path to the trusted `server.crt` |
| `MESSENGER_TLS_INSECURE` | client | Set to `1` to disable certificate verification, for debugging only |

Set your own `MESSENGER_RESET_CODE` before running the server anywhere other than a local machine.

## Android

Select the Android kit in Qt Creator and run the client on an emulator or a device. The certificate `certs/server.crt` is embedded into the application, so generate it before building. OpenSSL libraries for the application are fetched with the KDAB `android_openssl` package during CMake configuration, or taken from the folder in the `ANDROID_OPENSSL_DIR` environment variable. The server is not built for Android.

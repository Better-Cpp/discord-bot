# discord-bot

A C++ discord bot for the Better-Cpp discord server

## Requirements

- GCC 16 or later for C++ 26
- CMake 4.0 or later
- Ninja 1.5 or higher
- Conan 2 or later

## Build

```bash
conan build . --build=missing -pr:a profiles/gcc-16
```

## Configuration

Copy `config.example.toml` to `config.toml` and set your bot token:

```toml
token = "BOT_TOKEN"
```

`config.toml` is ignored by git. On POSIX, the bot warns if its permissions are not `0600` when loading.

## Run
### POSIX
```bash
./build/Release/src/bot --config config.toml
```
### Windows
```bash
.\build\Release\src\bot --config config.toml
```
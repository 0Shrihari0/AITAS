# AITAS – AI-Powered Terminal Automation System

> A C++ terminal application that converts **natural language instructions** into Linux shell commands and executes them safely.

---

## 📋 Table of Contents

- [Overview](#overview)
- [Architecture](#architecture)
- [Project Structure](#project-structure)
- [Installation](#installation)
- [Usage](#usage)
- [Supported Commands](#supported-commands)
- [Safety Features](#safety-features)
- [Python NLP Fallback](#python-nlp-fallback)
- [Future Improvements](#future-improvements)

---

## Overview

AITAS lets you interact with your terminal using **plain English**. Instead of memorising shell syntax you can type commands like:

```
AITAS> create folder project
AITAS> list files
AITAS> move file a.txt to docs
```

The system parses your intent, maps it to the correct shell command, validates it against a safety blacklist, and executes it.

---

## Architecture

```
┌──────────────┐
│   User Input │  (natural language)
└──────┬───────┘
       │
       ▼
┌──────────────┐     ┌────────────────┐
│  parser.cpp  │────►│   Python NLP   │  (fallback)
│  (C++ NLP)   │     │  nlp_parser.py │
└──────┬───────┘     └───────┬────────┘
       │                     │
       ▼                     ▼
┌──────────────────────────────────────┐
│         command_mapper.cpp           │
│  intent + params → shell command     │
└──────────────┬───────────────────────┘
               │
               ▼
┌──────────────────────────────────────┐
│           executor.cpp               │
│  safety check → system() execution   │
└──────────────────────────────────────┘
```

| Module | Responsibility |
|--------|---------------|
| **main.cpp** | Interactive REPL loop, banner, help, history display |
| **parser.cpp / .h** | Tokenises input, extracts intent + parameters |
| **command_mapper.cpp / .h** | `unordered_map` of intent → shell template; edit-distance suggestions |
| **executor.cpp / .h** | Blacklist check, `system()` execution, command history (`vector`) |
| **nlp_parser.py** | Regex-based Python fallback called via `popen()` |
| **commands.json** | Reference file listing intents, patterns, and dangerous commands |

---

## Project Structure

```
AITAS/
├── main.cpp               # Entry point & REPL
├── parser.cpp              # NL intent extraction
├── parser.h                # Parser header
├── command_mapper.cpp      # Intent → shell mapping
├── command_mapper.h        # Mapper header
├── executor.cpp            # Safe command execution
├── executor.h              # Executor header
├── nlp_parser.py           # Python NLP fallback
├── commands.json           # Command definitions
├── Makefile                # Build system
└── README.md               # This file
```

---

## Installation

### Prerequisites

- **g++** with C++17 support
- **make**
- **Python 3** (optional – for the NLP fallback)

### Build

```bash
cd AITAS
make
```

This produces an executable called `aitas`.

### Run

```bash
./aitas
```

---

## Usage

```
AITAS> list files
[EXEC] ls -la
--------------------------------------------------
total 64
drwxr-xr-x  12 user  staff   384 Mar 13 01:00 .
...
--------------------------------------------------

AITAS> create folder project
[EXEC] mkdir -p project
--------------------------------------------------
--------------------------------------------------

AITAS> delete file test.txt
[EXEC] rm -i test.txt
--------------------------------------------------
--------------------------------------------------

AITAS> history
Command History:
  1. ls -la
  2. mkdir -p project
  3. rm -i test.txt

AITAS> exit
Goodbye! 👋
```

### Special Commands

| Command | Action |
|---------|--------|
| `help` | Show all supported natural language commands |
| `history` | List previously executed shell commands |
| `clear` | Clear the terminal screen |
| `exit` / `quit` | Exit AITAS |

---

## Supported Commands

| Natural Language | Shell Command |
|-----------------|--------------|
| `list files` | `ls -la` |
| `show current directory` | `pwd` |
| `create folder <name>` | `mkdir -p <name>` |
| `create file <name>` | `touch <name>` |
| `delete file <name>` | `rm -i <name>` |
| `delete folder <name>` | `rm -ri <name>` |
| `move file <src> to <dst>` | `mv <src> <dst>` |
| `copy file <src> to <dst>` | `cp <src> <dst>` |
| `rename <old> to <new>` | `mv <old> <new>` |
| `find file <name>` | `find . -name "<name>"` |
| `read file <name>` | `cat <name>` |

---

## Safety Features

The executor maintains a **blacklist** of dangerous patterns. Any command matching these is **blocked** before execution:

- `rm -rf /` / `rm -rf /*` / `sudo rm -rf /`
- `shutdown` / `reboot` / `halt`
- `mkfs` / `dd if=`
- Fork bombs (`:(){:|:&};:`)
- `chmod -R 777 /`

Blocked commands produce a red `[BLOCKED]` warning with an explanation.

---

## Python NLP Fallback

When the built-in C++ parser cannot recognise a command, AITAS automatically invokes `nlp_parser.py` via `popen()`. The Python script uses **regex-based** pattern matching to handle varied phrasing.

```bash
# Standalone test
python3 nlp_parser.py "create a folder called data"
# Output: mkdir -p data
```

---

## Future Improvements

- 🤖 Integrate a real NLP model (spaCy / Hugging Face) for richer understanding
- 📝 Persistent command history saved to `~/.aitas_history`
- 🔌 Plugin system for user-defined command mappings
- 🌐 Support for piped / chained commands (`|`, `&&`, `;`)
- 🛡️ Sandboxed execution environment for untrusted commands
- 📊 Command usage analytics and suggestions
- 🎨 Configurable themes and prompt customisation

---

## License

This project is provided for educational purposes. Feel free to modify and extend it.

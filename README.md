# F6 — Mini Interpreter & File-Based Database

A lightweight **C11 database engine and command-line interpreter** built from scratch.

F6 is a systems-programming project that combines a persistent key-value database with a custom command interpreter. It demonstrates how database operations, hash-table indexing, file persistence, transaction management, and command parsing can be implemented using the C programming language.

---

## Overview

The project provides an interactive command-line environment where users can manage records using simple database commands.

Each record consists of a unique key and an associated value. The database stores records in memory, indexes them for efficient lookup, and supports saving and restoring data from files.

The interpreter acts as the interface between the user and the database engine.

## Features

### Database Engine
- Create, read, update, and delete records (CRUD).
- Key-value data storage.
- FNV-1a hash function for indexing.
- Hash-table collision handling.
- Fixed-capacity storage of up to 100 records.
- Input validation and error handling.
- Database persistence through file storage.
- Safe saving using temporary files and atomic replacement.

### Transaction Management
- Begin a transaction.
- Commit changes to persistent storage.
- Roll back changes using a database snapshot.
- Prevent nested transactions.
- Handle invalid transaction operations.

### Command Interpreter
- Interactive command-line interface.
- Command parsing and execution.
- Built-in help instructions.
- Clear error messages.
- Automatic saving after changes outside an active transaction.

### Backup and Recovery
- Create database backups.
- Restore data from backups.
- Handle invalid or corrupted database files.

---

## Commands

| Command | Description |
|---|---|
| `SET key value` | Create a new record |
| `GET key` | Retrieve a record |
| `UPDATE key value` | Update an existing record |
| `DELETE key` | Delete a record |
| `LIST` | Display stored records |
| `SAVE` | Save database data |
| `BACKUP` | Create a backup |
| `RESTORE` | Restore a backup |
| `BEGIN` | Start a transaction |
| `COMMIT` | Save transaction changes |
| `ROLLBACK` | Undo transaction changes |
| `HELP` | Display available commands |
| `EXIT` | Exit the interpreter |

## Example Session

```text
====================================
     F6 DATABASE COMMAND ENGINE
====================================

Type HELP to see available commands.

F6> SET language C
Record created successfully.

F6> GET language
language = C

F6> UPDATE language C11
Record updated successfully.

F6> BEGIN
Transaction started.

F6> SET project F6
Record created successfully.

F6> COMMIT
Transaction committed successfully.

F6> LIST
```

*Example output is illustrative; exact application messages may vary.*

---

## Technology Stack

| Technology | Purpose |
|---|---|
| C11 | Core programming language |
| GCC | C compiler |
| CMake | Build configuration |
| Ninja | Build system |
| CTest | Automated testing |
| Git & GitHub | Version control |

---

## Project Structure

```text
Mini-Interpreter-or-File-Based-Database-in-C/
│
├── database/
│   ├── src/
│   ├── tests/
│   ├── CMakeLists.txt
│   └── build/
│
├── interpreter/
│   ├── src/
│   └── tests/
│
├── README.md
└── .gitignore
```

The `database` directory contains the database engine and its tests. The `interpreter` directory contains the command-processing system and its tests.

---

## Installation & Build

### Requirements

- GCC with C11 support
- CMake
- Ninja

### 1. Clone the repository

```bash
git clone https://github.com/fahimaAzizi/Mini-Interpreter-or-File-Based-Database-in-C.git
```

### 2. Open the project directory

```bash
cd Mini-Interpreter-or-File-Based-Database-in-C
```

### 3. Configure the project

```bash
cmake -S database -B database/build -G Ninja
```

### 4. Build the project

```bash
cmake --build database/build
```

### 5. Run the interpreter

**Windows PowerShell:**

```powershell
.\database\build\f6_interpreter.exe
```

**Linux:**

```bash
./database/build/f6_interpreter
```

---

## Testing

Run the automated test suites with:

```bash
ctest --test-dir database/build --output-on-failure
```

The tests cover:

- Record creation and retrieval.
- Duplicate and missing keys.
- Updating and deleting records.
- Invalid input handling.
- Maximum database capacity.
- Hash collisions.
- Insufficient output-buffer handling.
- Saving and loading database files.
- Corrupted-file handling.
- Transaction rollback.
- Transaction commit and persistence.

**Latest verified result:** Both registered test suites passed (2/2).

---

## Concepts Demonstrated

This project explores practical systems-programming concepts:

- Structures, arrays, and pointers in C.
- Hash tables and collision handling.
- File input/output and persistent storage.
- Memory management and input validation.
- Error handling with status codes.
- Command parsing and execution.
- Transaction snapshots and rollback.
- Automated testing with CTest.

---

## Project Status

**Core implementation and automated tests are working.**

The database engine and command interpreter build successfully, and both registered test suites have passed.

---

## Author

Developed as an advanced C11 systems-programming project.

**Repository:** [Mini Interpreter & File-Based Database in C](https://github.com/fahimaAzizi/Mini-Interpreter-or-File-Based-Database-in-C)
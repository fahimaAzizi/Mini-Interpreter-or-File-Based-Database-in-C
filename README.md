
# F6 - Mini Interpreter & File-Based Database in C

A command-line database system and mini command interpreter built using **C11**.

This project combines a file-based key-value database with a command engine that allows users to create, read, update, delete, save, restore, and manage records through simple commands.

## Features

### Database
- Create, read, update, and delete records (CRUD).
- Key-value storage.
- Hash-table indexing using FNV-1a hashing.
- Collision handling.
- Maximum record capacity of 100.
- Input validation and error handling.
- Persistent file storage.
- Safe file saving using temporary files and atomic replacement.
- Database backup and restore.
- Transaction support.

### Interpreter
- Command-line interface.
- Command parsing and execution.
- Helpful command instructions.
- Error messages for invalid commands.
- Automatic saving after changes outside transactions.

### Transactions
- `BEGIN` — Start a transaction.
- `COMMIT` — Save transaction changes.
- `ROLLBACK` — Undo transaction changes.

## Supported Commands

| Command | Description |
|---|---|
| `SET key value` | Create a record |
| `GET key` | Read a record |
| `UPDATE key value` | Update a record |
| `DELETE key` | Delete a record |
| `LIST` | Display all records |
| `SAVE` | Save database |
| `BACKUP` | Create a backup |
| `RESTORE` | Restore a backup |
| `BEGIN` | Start a transaction |
| `COMMIT` | Commit transaction |
| `ROLLBACK` | Roll back transaction |
| `HELP` | Show available commands |
| `EXIT` | Exit the application |

## Technologies

- C11
- CMake
- GCC
- Ninja
- CTest

## Project Structure

```text
Mini Interpreter or File-Based Database in C/
│
├── database/
│   ├── src/
│   │   ├── database.c
│   │   └── other database source files
│   │
│   ├── tests/
│   │   └── test_database.c
│   │
│   └── CMakeLists.txt
│
├── interpreter/
│   ├── src/
│   │   ├── commands.c
│   │   ├── parser.c
│   │   └── main.c
│   │
│   └── tests/
│
├── README.md
└── .gitignore
```

## Build Instructions

### Requirements

- GCC compiler
- CMake
- Ninja build system

### Configure

```bash
cmake -S database -B database/build -G Ninja
```

### Build

```bash
cmake --build database/build
```

### Run the Interpreter

```bash
./database/build/f6_interpreter
```

On Windows PowerShell:

```powershell
.\database\build\f6_interpreter.exe
```

## Run Tests

```bash
ctest --test-dir database/build --output-on-failure
```

The test suites cover database operations, input validation, capacity, hash collisions, persistence, corrupted files, output-buffer handling, and transaction behavior.

## Learning Objectives

This project demonstrates practical use of:

- C programming and memory management.
- Structures and arrays.
- Hash tables and collision handling.
- File handling and data persistence.
- Error handling.
- Command parsing.
- Transaction management.
- Unit testing with CTest.

## Project Status

The database and interpreter build successfully, and both registered CTest suites pass.

## Author

Created as an advanced C programming project.

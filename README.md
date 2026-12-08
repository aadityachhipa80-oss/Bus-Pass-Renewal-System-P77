# Bus Pass Renewal & Concession Registry (P77)

A beginner-friendly C++17 console project to issue and renew bus passes, manage concession categories, view pass records, and check passes expiring soon.

## Features
- Issue new passes with a unique Pass ID
- Renew an existing pass by ID
- Student, Senior, and General categories with sample monthly fares
- Display all registered passes
- List passes expiring within the next 30 days
- Save records to `passes.txt` and load them on startup

## Files
- `main.cpp` — C++ source code
- `passes.txt` — sample pass data (updated by the program)
- `.gitignore` — ignores compiled files

## Run
Requires a C++17 compiler such as GCC / MinGW.

```bash
g++ main.cpp -std=c++17 -o bus_pass
./bus_pass
```

On Windows:

```bash
g++ main.cpp -std=c++17 -o bus_pass.exe
bus_pass.exe
```

## Concepts
Structs, classes, vectors, functions, function overloading, and file handling.

> College demo project. Fare amounts and date handling are simplified for learning purposes.

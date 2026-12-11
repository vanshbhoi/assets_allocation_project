# assets_allocation_project
 Office Asset Allocation Register

A C++ console application for registering office assets and allocating them to employees.

## Concepts used

- Classes and objects
- Constructors
- Arrays of objects
- Static members and an automatic asset tag counter
- File handling with append operations
- Exception handling

## Build and run

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o asset_register.exe
.\asset_register.exe
```

Allocation and return actions are appended to `assets.txt`.
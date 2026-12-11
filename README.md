# Office Asset Allocation Register

![Language](https://img.shields.io/badge/Language-C%2B%2B17-blue)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-lightgrey)
![Course](https://img.shields.io/badge/Subject-OOPs-green)

A menu-driven C++ console application for managing office equipment in Corporate
Services. It registers assets, creates unique asset tags, maintains employee
records, tracks allocations and returns, and displays currently assigned assets.

## Problem Statement

Build an **Office Asset Allocation Register** that:

- Registers employees and office assets.
- Generates a unique asset tag for every asset.
- Allocates an available asset to an employee.
- Records allocations and returns in `assets.txt`.
- Prevents allocation of an asset that is already issued.
- Reports the assets currently assigned to each employee.

## Features

- Automatic tags beginning at `AST-1001`.
- Static counter shared by all `Asset` objects.
- Fixed employee array with a maximum capacity of 50 employees.
- Dynamic collection of assets using `std::vector`.
- Append-only persistent allocation and return log.
- Exception handling for invalid assets, employees, duplicate allocations,
  and unavailable returns.
- Interactive console menu for every register operation.
- Employee-wise report generated from the contents of `assets.txt`.
- Demonstration employees and assets loaded on startup.

## Application Flow

1. Start the application.
2. The program loads two demo employees and two demo assets.
3. Choose an operation from the menu.
4. Enter the asset tag or employee ID when prompted.
5. The program updates the in-memory status.
6. Allocation and return operations are appended to `assets.txt`.
7. Choose the report option to view current assignments.

## Console Menu

```text
========================================
  Office Asset Allocation Register
========================================
1. Add asset
2. Add employee
3. Allocate asset
4. Return asset
5. Print all assets
6. Print assets per employee
7. Exit
```

## Sample Usage

```text
Choose an option: 3
Asset tag: AST-1001
Employee ID: 101
Allocated AST-1001 to Aarav Sharma
```

Example employee report:

```text
Assets currently per employee:
Aarav Sharma (ID 101): AST-1001
```

Attempting to allocate the same asset twice produces an error:

```text
Error: Asset AST-1001 is already issued.
```

## File Format

The application stores one transaction per line in `assets.txt`.

### Allocation

```text
ALLOCATION|AST-1001|101|Aarav Sharma
```

| Field | Meaning |
|---|---|
| `ALLOCATION` | Transaction type |
| `AST-1001` | Asset tag |
| `101` | Employee ID |
| `Aarav Sharma` | Employee name |

### Return

```text
RETURN|AST-1001
```

The report reads the complete log, applies allocations and returns in order,
and prints only assets that remain issued.

## Object-Oriented Design

### `Asset`

- Stores an asset tag, name, category, and issued status.
- Uses `static int nextAssetNumber` to generate tags.
- Creates tags in the format `AST-1001`, `AST-1002`, and so on.

### `Employee`

- Stores an employee ID, name, and department.
- Used to associate allocations with employee information.

### `AssetRegister`

- Manages employees and assets.
- Searches for employees and asset tags.
- Allocates and returns assets.
- Opens `assets.txt` in append mode.
- Generates the asset and employee reports.

## OOP and C++ Concepts

| Concept | Implementation |
|---|---|
| Classes and objects | `Asset`, `Employee`, and `AssetRegister` |
| Constructors | Parameterized and default constructors |
| Static member | `Asset::nextAssetNumber` |
| Array of objects | `std::array<Employee, 50>` |
| Array-like dynamic collection | `std::vector<Asset>` |
| File handling | `std::ifstream` and `std::ofstream` |
| Append mode | `std::ios::app` |
| Exception handling | `try`, `catch`, and `std::runtime_error` |
| Encapsulation | Private data with public accessor methods |
| String processing | `std::getline` and pipe-delimited parsing |

## Project Structure

```text
assets_allocation_project/
|-- main.cpp
|-- README.md
|-- Makefile
|-- .gitignore
|-- test_asset_register.ps1
|-- asset_register.exe        (generated after compilation)
`-- assets.txt                (generated after allocation or return)
```

## Requirements

- A C++17-compatible compiler
- Recommended: MinGW g++
- PowerShell for running the included test script
- Windows, Linux, or macOS

Verify the compiler:

```powershell
g++ --version
```

## Build and Run

### Windows, Linux, or macOS

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o asset_register.exe
.\asset_register.exe
```

On Linux or macOS, the executable is usually run with:

```bash
./asset_register.exe
```

### Using the Makefile

```text
make
make clean
```

The Makefile compiles `main.cpp` with C++17 and warning flags.

## Run the Test

From PowerShell:

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File .\test_asset_register.ps1
```

The test compiles the application, allocates `AST-1001` to employee `101`,
prints the employee report, returns the asset, and verifies that both
file records were created.

## Example Demonstration Data

| Employee ID | Name | Department |
|---|---|---|
| 101 | Aarav Sharma | Corporate Services |
| 102 | Meera Patel | Finance |

| Asset Tag | Name | Category |
|---|---|---|
| AST-1001 | Dell Laptop | Laptop |
| AST-1002 | HP Monitor | Monitor |

## Error Handling

The application reports errors instead of terminating unexpectedly:

| Situation | Error |
|---|---|
| Unknown asset tag | `Asset not found: <tag>` |
| Unknown employee ID | `Employee not found: <id>` |
| Already allocated asset | `Asset <tag> is already issued.` |
| Asset not currently issued | `Asset <tag> is not currently issued.` |
| Employee array full | `Employee capacity reached.` |
| Log file cannot be opened | `Could not open assets.txt for writing.` |

## Known Limitations

- Asset and allocation data is memory-based until transaction lines are logged.
- Employee data is not stored in a separate file.
- The employee array is limited to 50 entries.
- Asset data is not reloaded from disk when the program starts.
- The demonstration creates only two employees and two assets on startup.

## Possible Future Improvements

- Add deletion and search operations.
- Load employees and assets from separate files.
- Add dates and return timestamps.
- Sort reports and add file export options.
- Add employee and asset ID validation.
- Use a database for larger organizations.

## Author

Vansh Bhoi

## License

This project is developed for educational purposes.

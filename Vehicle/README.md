## Vehicle Monitoring (C++17)

### Introduction
This console-based project monitors a fleet of vehicles from CSV input, computes fleet metrics, and prints safety alerts. It demonstrates SOLID design and modern C++17 practices using clean OOP, STL containers, RAII, and a pluggable alert strategy.

It also includes a simple concurrency demo: multiple threads simulate vehicles updating telemetry in parallel, while `FleetManager` protects shared data with a `std::mutex`. For demo purposes, each run prints a unique Run ID and Timestamp, and applies a tiny display-only jitter so printed metrics change on every execution (core logic and alert thresholds remain the same).

### System Requirements
- **Compiler**: g++/Clang with C++17 support or MSVC (Visual Studio Build Tools)
- **Build**: CMake 3.12+
- **Editor (recommended)**: VS Code
  - **Extensions**: C/C++ (Microsoft), CMake Tools, Test Explorer UI (optional)

### Project Structure
```
Vehicle/
  CMakeLists.txt            # Top-level build (app + tests)
  Vehicle.h / Vehicle.cpp   # Vehicle entity (immutable telemetry)
  FleetManager.h / FleetManager.cpp  # Aggregation + alert strategies, mutex-protected updates
  VehicleSimulator.h        # Encapsulates a std::thread to simulate telemetry updates
  main.cpp                  # CSV load, metrics, alerts, per-run header, jitter, and concurrency demo
  vehicles.csv              # Sample input
  tests/
    CMakeLists.txt
    test_vehicle.cpp        # GoogleTest unit & integration tests
```

### Explanation of Classes/Functions
- **`Vehicle`**
  - Represents a single vehicle telemetry snapshot with attributes: `id`, `speedKph`, `temperatureC`, `fuelPercent`.
  - Interface: `getId()`, `getSpeedKph()`, `getTemperatureC()`, `getFuelPercent()`.
  - Alert helpers: `isOverheating(thresholdC)`, `isLowFuel(thresholdPercent)`.
  - Immutable after construction for simpler reasoning and safety.

- **`FleetManager`**
  - Holds `std::vector<Vehicle>` and computes fleet metrics: `averageSpeed()`, `averageTemperature()`, `averageFuel()`.
  - Averages throw `std::runtime_error` when the dataset is empty, so callers can handle errors explicitly.
  - Evaluates alert rules through the Strategy interface `IAlertRule` (Open/Closed Principle).
    - `OverheatRule` → prints "Critical Overheating" when temperature > threshold.
    - `LowFuelRule` → prints "Low Fuel Warning" when fuel < threshold.
  - Configurable thresholds via `FleetConfig { overheatThresholdC, lowFuelThresholdPercent }` or defaults (`110.0`, `15.0`).
  - CSV loading with `loadFromCsv(path)`; throws on file errors or empty/invalid dataset.
  - Add vehicles with `addVehicle(const Vehicle&)`; access with `getVehicles()`.

- **`main.cpp`**
  - Uses `FleetManager::loadFromCsv(...)` to load a CSV (`id,speed,temperature,fuel`).
  - Computes and prints averages and per-vehicle alerts.
  - Prints a per-run header with `Run ID` and `Timestamp`.
  - Applies a small display-only jitter so printed averages vary per run.

#### Configure thresholds (example)
```cpp
#include "FleetManager.h"

FleetConfig cfg{120.0, 20.0}; // overheat °C, low-fuel %
FleetManager manager(cfg);
manager.loadFromCsv("Vehicle/vehicles.csv");
```

### Sample Input (CSV)
```csv
id,speed,temperature,fuel
V001,80.5,95.2,34.0
V002,120.0,111.5,12.0
V003,60.0,88.0,55.0
V004,0.0,115.0,10.0
```

### Sample Console Output
```
Run ID: 0xbd72d5c8fa3405cf
Timestamp: 2025-08-20 16:13:48

Fleet Metrics (single-thread)
Average Speed (kph): 66.05
Average Temperature (C): 102.74
Average Fuel (%): 27.31

Alerts
V002: Critical Overheating
V002: Low Fuel Warning
V004: Critical Overheating
V004: Low Fuel Warning

Starting multi-threaded simulation...
Simulation stopped.

Fleet Metrics 
Average Speed (kph): 70.30
Average Temperature (C): 94.15
Average Fuel (%): 58.95
```

### Build and Run (CMake)
Run these in a terminal from the project root that contains the `Vehicle/` folder (Windows PowerShell shown):
```powershell
cmake -S Vehicle -B build
cmake --build build --config Release
./build/Release/vehicle_monitor.exe Vehicle/vehicles.csv
```
On Linux/macOS:
```bash
cmake -S Vehicle -B build
cmake --build build --config Release
./build/vehicle_monitor Vehicle/vehicles.csv
```

### Run Tests (GoogleTest)
```powershell
cmake -S Vehicle -B build
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```
This executes unit and integration tests in `Vehicle/tests/test_vehicle.cpp` covering:
- Overheating Alert at 120°C
- Low Fuel Warning at 10%
- Fleet average speed [80, 90, 100] = 90
- Boundaries 110°C and 15% should not alert
- Empty dataset scenarios (guarded behavior)

### Quick Run (single-file compile)
If you prefer a one-off compile without CMake:
```bash
g++ -std=c++17 -O2 Vehicle/Vehicle.cpp Vehicle/FleetManager.cpp Vehicle/main.cpp -o vehicle_monitor
./vehicle_monitor Vehicle/vehicles.csv
```

### Design Notes
- **SOLID**: Entities (`Vehicle`), aggregation/service (`FleetManager`), and alert **Strategy** (`IAlertRule`, `OverheatRule`, `LowFuelRule`). New rules can be added without changing `FleetManager`.
- **Modern C++17**: Uses STL containers, exceptions for error paths, no raw owning pointers, and RAII.



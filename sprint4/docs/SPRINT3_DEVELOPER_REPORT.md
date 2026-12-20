# Sprint 3 Developer Report (Eman) — Advanced Traffic Simulation Capabilities

## Sprint objective

Extend the Traffic Flow Optimization System with changing traffic demand and temporary road incidents so that the simulation can represent more challenging traffic conditions.

## Implemented work

### 1. Variable traffic demand

`TrafficDemand.h/.cpp` provides `generateVariableDemand(...)`.

- Generates vehicle spawn events for a requested simulation interval.
- Uses a normal per-step rate outside the peak window.
- Uses a higher per-step rate during the peak window.
- Selects source/destination pairs from reachable routes.
- Accepts a seed so the generated schedule can be reproduced during testing.

The application asks whether variable demand should be enabled, then asks for normal rate, peak rate, and peak-window bounds.

### 2. Random road incidents

`TrafficDemand.h/.cpp` provides `generateRandomIncidents(...)`.

- Selects roads from the loaded graph.
- Generates incident start steps and durations.
- Uses a fixed seed in the application so a run can be repeated.
- Schedules each event through `Simulation::scheduleIncident(...)`.

### 3. Temporary incident effects

`Edge.h/.cpp` now tracks incident duration and speed/capacity factors.

- During an incident, effective road speed is reduced.
- Effective road capacity is reduced.
- Congestion and travel-time calculations use effective capacity.
- When the incident duration expires, the normal speed and capacity are restored.

`Simulation.h/.cpp` processes incident events each simulation step and uses effective capacity when deciding whether a vehicle can enter a road.

### 4. Emergency vehicle type with priority

- `Vehicle` has a `Type` (`NORMAL` / `EMERGENCY`) and `isEmergency()`.
- `Simulation::spawnVehicle(src, dst, emergency)` and `scheduleEmergencyVehicle(...)` create emergency vehicles; `generateEmergencyVehicles(...)` produces reproducible emergency spawn events.
- Priority rules in `Simulation::dischargeQueues()`:
  - Emergency vehicles move to the front of an edge's waiting queue (normal vehicles keep their order).
  - Emergency vehicles may pass a red signal; normal vehicles still wait for green.
  - Emergency vehicles may enter a road that is at effective capacity.
  - Emergency vehicles travel at half the normal travel time (rounded up, minimum 1 step).
- `Metrics` reports emergency spawned/arrived counts and average emergency travel time.
- The application asks whether to enable emergency vehicles and how many.

### 5. Automated test

`tests/test_sprint3.cpp` checks:
- Peak demand creates more events than normal demand.
- A fixed random seed produces a repeatable demand schedule.
- An incident reduces effective capacity and increases travel time.
- Road capacity is restored after the incident duration.
- A scheduled incident is activated by the simulation.
- An emergency vehicle jumps the queue ahead of a normal vehicle.
- An emergency vehicle passes a red signal while a normal vehicle waits.
- Emergency spawn events are flagged and reproducible with a fixed seed.

## Files changed or added

- Modified: `Edge.h`, `Edge.cpp`
- Modified: `Simulation.h`, `Simulation.cpp`
- Modified: `Vehicle.h`, `Vehicle.cpp`, `Metrics.h`, `Metrics.cpp`
- Modified: `main.cpp`
- Modified: `CMakeLists.txt`
- Added: `TrafficDemand.h`, `TrafficDemand.cpp`
- Added: `tests/test_sprint3.cpp`

## Verification

The core C++ source files compiled with `g++ -std=c++17`. The focused Sprint 3 test executable ran successfully and printed `Sprint 3 tests passed.`

The graphical source (`main.cpp`, `GUI.h`) was syntax-checked against SFML 3.0.1 and ImGui headers with no errors, and `GUI.h` was made portable (added `<algorithm>`, removed redundant `GUI::` qualifiers). The test also compiled and passed with MSVC 19.43 on the developer's machine. The full graphical application was not linked or run in the authoring environment because its SFML/ImGui dependencies and the original Windows vcpkg configuration are environment-specific. Build the GUI target in the project's configured Visual Studio/CMake environment before claiming a complete application build.

## Scope notes

- The Sprint 3 plan assigns the following to this developer: random road incidents, variable demand, emergency vehicle type with priority, and a PR. All three features are implemented.
- Incidents implement *reduced capacity and speed* for a limited time. A full road closure (capacity 0) is not implemented.
- Fixed-time signal mode and CSV logging are assigned to the other developer and are not part of this work.
- Connecting incidents, emergency vehicles and signal mode to the GUI display (for example, drawing emergency vehicles in a different colour) is Sprint 4 work. Emergency vehicles are created and affect the simulation, but the GUI draws them like other vehicles.

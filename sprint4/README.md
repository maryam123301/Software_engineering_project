# Traffic Flow Optimization System — Sprint 3 Developer Work

This branch-ready package contains the existing C++ traffic simulator plus Sprint 3 additions:
- Variable traffic demand generation (normal and peak periods).
- Reproducible random road-incident scheduling.
- Temporary incident effects on road travel time and effective capacity.
- Emergency vehicle type with queue, red-signal and capacity priority.
- Sprint 4: incidents, emergency vehicles and signal mode (adaptive / fixed-time) connected to the GUI; GUI bug fixes (textures, reset, green-duration slider, smooth cars).
- A small C++ regression test for the new behaviour (demand, incidents and emergency priority).

## Repository layout

- `DS_Project_TrafficSystem/` — application source and assets.
- `DS_Project_TrafficSystem/TrafficDemand.h/.cpp` — Sprint 3 demand and incident generators.
- `tests/test_sprint3.cpp` — focused regression test.
- `docs/SPRINT3_DEVELOPER_REPORT.md` — implementation summary and limitations.
- `docs/TESTING.md` — test and manual verification steps.

## Build the application

Use the project's existing CMake setup and installed dependencies (C++17, CMake, SFML, ImGui, ImGui-SFML, and the configured package manager). Open `DS_Project_TrafficSystem/CMakeLists.txt` in the existing Visual Studio/CMake environment and build the `TrafficSystem` target.

The build configuration in the original project references a Windows vcpkg path (`C:/vcpkg/...`); adjust that path for your own machine if needed.

## Run the regression test

From the repository root on a machine with `g++`:

```bash
g++ -std=c++17 -I DS_Project_TrafficSystem tests/test_sprint3.cpp \
  DS_Project_TrafficSystem/Edge.cpp DS_Project_TrafficSystem/Graph.cpp \
  DS_Project_TrafficSystem/Node.cpp DS_Project_TrafficSystem/Simulation.cpp \
  DS_Project_TrafficSystem/Metrics.cpp DS_Project_TrafficSystem/TrafficSignal.cpp \
  DS_Project_TrafficSystem/Vehicle.cpp DS_Project_TrafficSystem/TrafficDemand.cpp \
  -o test_sprint3
./test_sprint3
```

Expected output: `Sprint 3 tests passed.`

## Suggested Git branch and commit

```bash
git checkout -b sprint-3-advanced-capabilities
git add README.md .gitignore docs tests DS_Project_TrafficSystem
git commit -m "QM-<ClickUp-task-ID> add variable demand and road incidents"
git push -u origin sprint-3-advanced-capabilities
```

Replace `QM-<ClickUp-task-ID>` with the actual ClickUp/Jira task identifier. Do not invent a task ID.

## Assigned SAD/UML diagram deliverables

The package also includes the assigned diagrams:
- `docs/diagrams/class_diagram.png` and its editable Graphviz source.
- `docs/diagrams/vehicle_state_diagram.png` and its editable Graphviz source.
- `docs/diagrams/SAD_diagram_descriptions.md` with the required 3–5 line descriptions.

The class diagram summarizes the classes present in the supplied C++ source. The state diagram models the vehicle lifecycle.

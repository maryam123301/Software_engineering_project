# Sprint 4 Developer Report (Eman): GUI Integration and Bug Fixes

Sprint 4 task: connect incidents, signal mode and emergency vehicles to the existing GUI; fix GUI bugs.

## 1. Features connected to the GUI

| Feature | Where in the GUI |
|---|---|
| Road incidents | A road with an active incident turns red and shows a red dot in the middle. The control panel has a **ROAD INCIDENT** section (choose road, duration, **Trigger Incident**). The panel, top bar and edge list show the number of active incidents and an `[INCIDENT]` tag per road. |
| Emergency vehicles | Drawn larger, tinted red, with a blue beacon. **Spawn Emergency** button next to **Spawn Now**. The panel shows emergency spawned/arrived/active counts. Emergency vehicles scheduled at start (Sprint 3 prompt) are drawn the same way. |
| Signal mode | **SIGNAL MODE** selector: *Adaptive (longest queue)* or *Fixed-time (round robin)*. A start-up prompt also lets the user begin in fixed-time mode. The **Green duration** slider applies to both modes. |

Signal modes are implemented in `TrafficSignal` (`Mode::ADAPTIVE`, `Mode::FIXED_TIME`) and selected through `Simulation::setSignalMode()`. Fixed-time mode rotates green between incoming roads every `greenDuration` steps regardless of queue length, so it serves as the baseline for comparison with adaptive control.

## 2. GUI bugs fixed

1. **Textures never loaded:** `road.png` and `car1_spr.png` live in `assets/`, but the GUI searched only the working directory. `GUI::loadTex()` now searches `assets/`, the working directory and parent folders.
2. **Green duration slider did nothing:** the slider value was never applied to the signals. It now updates every signal each frame (`Simulation::setGreenDuration`).
3. **Reset Simulation did nothing:** it only printed "close the window and rerun". `Simulation::reset()` now restores step 0, clears vehicles, queues, flows, incidents and metrics, and keeps the scheduled vehicles and incidents so the same scenario replays.
4. **Cars jumped along the road:** the progress was recomputed from the live travel time, which changes with flow. Each vehicle now stores `edgeTravelTime` when it enters a road.
5. **Silent spawn failures:** spawning with the same From and To node, or with no route, now shows a message in the panel.
6. **Literal `\n` printed in two console messages** (Sprint 3 code) fixed.

## 3. Files

- Modified: `GUI.h`, `main.cpp`, `Simulation.h/.cpp`, `TrafficSignal.h/.cpp`, `Edge.h/.cpp`, `Vehicle.h/.cpp`
- New: `tests/test_sprint4.cpp`, `docs/SPRINT4_DEVELOPER_REPORT.md`

## 4. Verification

- `tests/test_sprint4.cpp` passes: fixed-time rotation, adaptive behaviour unchanged, green-duration update, per-road travel time, and reset with scenario replay. `tests/test_sprint3.cpp` still passes.
- `main.cpp` and `GUI.h` were syntax-checked against SFML 3.0.1 and ImGui headers with no errors.
- **The graphical window was not run in the authoring environment.** Build and run it locally (see `docs/TESTING.md`) and take screenshots before claiming the GUI works.

## 5. Notes for the team

- Fixed-time signal mode and CSV logging were assigned to the other developer in Sprint 3. The signal mode here is a small self-contained implementation so the GUI selector works. If the other developer's version is merged, keep one implementation (the GUI only needs `Simulation::setSignalMode`).
- Incidents provide reduced speed and capacity for a limited time. A full road closure is not implemented.

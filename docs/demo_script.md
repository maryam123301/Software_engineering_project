# Demo Script: Traffic Flow Optimization System

**Total time:** 7 minutes | **Presenters:** Maryam, Fatima, Eman, Anousha
**Before starting:** build the project, open the GUI, and keep ClickUp and GitHub open in two tabs.

## Timeline

| Time | Presenter | Section |
|---|---|---|
| 0:00 - 1:00 | Maryam | Project and Scrum process |
| 1:00 - 2:15 | Fatima | Dynamic network and file loading |
| 2:15 - 3:45 | Maryam | Validation, signals and CSV logging |
| 3:45 - 5:30 | Eman | GUI features |
| 5:30 - 6:30 | Anousha | Experiments, charts and testing |
| 6:30 - 7:00 | Maryam | Conclusion |

## 1. Project and Scrum Process (Maryam)
**Show:** ClickUp board, burndown charts, role rotation table, GitHub pull requests.
**Say:**
- This is a C++ traffic simulator, built as a Data Structures project and improved over 4 Scrum sprints.
- We worked in 1-week sprints with ClickUp and GitHub, and every member rotated through Scrum Master, Product Owner and Developer.
- Here are the burndown charts, and here are the pull requests from all four members.

## 2. Dynamic Network and File Loading (Fatima)
**Show:** a larger network file, then the program loading it.
**Say:**
- The original code had fixed limits on nodes and roads. We replaced them with dynamic data structures.
- The network now loads from a text file, so we can run any size without recompiling.
- Here is the larger network running.

## 3. Validation, Signals and CSV Logging (Maryam)
**Show:** a wrong file, a fixed-time vs adaptive run, and the CSV output.
**Say:**
- If a file is missing or wrong, the program reports the exact line and does not crash. Here a self-loop and a negative length are rejected.
- We added a fixed-time signal mode so we can compare it with the adaptive max-queue signals.
- Each run saves its metrics to a CSV file for analysis.

## 4. GUI Features (Eman)
**Show:** the GUI with each feature.
**Say:**
- In the GUI we can switch between fixed and adaptive signals.
- Here a road is closed by an incident, and vehicles re-route.
- Variable demand changes how many vehicles spawn.
- The routing switch compares static routing with congestion-aware routing.

## 5. Experiments, Charts and Testing (Anousha)
**Show:** the charts, summary table and test table.
**Say:**
- We ran experiments E1 to E4 (runs R1 to R6) and saved the CSVs.
- Adaptive signals compared with fixed: [insert result, e.g. "average travel time dropped by X"].
- Congestion-aware routing compared with static: [insert result].
- Our test table covers normal and edge cases such as bad node IDs and empty files. [X of Y] passed.

## 6. Conclusion (Maryam)
**Say:**
- We kept the original simulator and added file loading, validation, incidents, variable demand, signal comparison, CSV logging and GUI integration.
- Lesson learned: small sprints and task IDs in commits kept our work traceable.
- Future work: real-time sensor data and machine-learning prediction.

## Checklist Before the Demo
- [ ] Project builds and runs on the demo laptop
- [ ] Demo network and vehicle files are in the right folder
- [ ] Charts and test table are open and ready
- [ ] Each member has practised their part once

# Project Report Outline: Traffic Flow Optimization System

**Course:** EC-360 Software Engineering | **Team:** Maryam, Eman, Anousha, Fatima
**Base:** the original DS report, updated with the Scrum process and the new work.

## Sections and Owners

| # | Section | Owner | Source |
|---|---|---|---|
| 1 | Introduction | Maryam | DS report, plus the project goal |
| 2 | Agile Scrum Process | Maryam | Sprint reviews, role table, ClickUp and GitHub screenshots |
| 3 | Existing System | Maryam | DS report (graph, Dijkstra, BPR, signals, metrics) |
| 4 | New Features | Eman | Backlog, Sprint 2 to 4 tasks |
| 5 | Results | Eman | Charts, summary table, CSV results |
| 6 | Testing | Eman | Test case table |
| 7 | Lessons Learned | Maryam | 4 retrospectives |
| 8 | Future Work | Maryam | Backlog "Future Work" list |
| 9 | Appendix | Maryam | Burndown charts, diagrams, screenshots |

## Section Details

### 1. Introduction
- Problem: static traffic control cannot adapt to congestion
- Goal: improve and extend a traffic simulator using Agile Scrum
- Tools: C++, SFML and ImGui GUI, ClickUp, GitHub

### 2. Agile Scrum Process
- 4 sprints of 1 week (26 Nov to 23 Dec) and a buffer to 26 Dec
- Role rotation table (Scrum Master, Product Owner, Developers per sprint)
- Ceremonies: planning, daily standup, review and retrospective
- Git workflow: `main`, `develop` and feature branches with ClickUp task IDs
- Sprint summary table: planned vs completed points

### 3. Existing System
- Directed graph, Dijkstra routing with BPR travel time
- Adaptive max-queue signals and performance metrics
- UML class diagram (from the DS report)

### 4. New Features
- Sprint 1: setup, build system, baseline results
- Sprint 2: dynamic data structures, config file loading, input validation, unit tests
- Sprint 3: fixed-time signal mode, CSV metrics logging, random incidents, variable demand, emergency vehicles
- Sprint 4: GUI integration, routing switch, experiments, charts and testing

### 5. Results
- Baseline vs final results
- Fixed vs adaptive signals (chart)
- Static vs congestion-aware routing (chart)
- Incident recovery (chart)
- One summary table: average travel time, delay, throughput, congestion

### 6. Testing
- Test table: ID, description, input, expected result, actual result, pass or fail
- Normal cases and edge cases (bad IDs, negative values, missing file, empty input)

### 7. Lessons Learned
- What went well and what did not, taken from the 4 retrospectives
- Examples: late tasks, missing task IDs in commits, and the fixes we applied

### 8. Future Work
- Real-time sensor data
- Machine-learning traffic prediction
- Multi-objective routing (time, fuel, distance)
- Any backlog stories not completed

### 9. Appendix
- 4 burndown charts
- Product backlog and Sprint 4 backlog
- SAD diagrams (Use Case, Package, Class, Deployment, Sequence, Activity, State)
- Screenshots: ClickUp board, GitHub commits and pull requests, GUI

## Deadlines
- Sections 1, 2, 3, 7, 9 drafted by **22 Dec**
- Sections 4, 5, 6 drafted by **23 Dec**
- Final review and submission by **25 Dec**

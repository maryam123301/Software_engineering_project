# Sprint 1 Complete Review Report – Traffic Flow Optimization System

**Review date:** 2 December 2026  
**Sprint:** 26 November – 2 December 2026  
**Prepared by:** Eman Rashid – Product Owner

## 1. Evidence reviewed
Reviewed two supplied archives: `DS_Project_TrafficSystem FINAL FINAL.zip` and `sprint1_filesFR.zip`. These ZIPs do not contain reliable author/commit metadata identifying which files were completed by Fatima versus Anousha. Findings are therefore attributed to the submitted team artifacts, not individually to either teammate. Fatima's earlier baseline-testing assignment is known, but completion by her cannot be confirmed from these archives alone.

## 2. Implementation found in the main project archive
- **Graph/network:** `Graph.h/.cpp` define nodes, a flat edge vector and adjacency lists. `addEdge` checks node IDs and a pre-reserved edge-pool capacity.
- **Routing:** `Graph::dijkstra` uses a priority queue and current congestion-aware edge travel times.
- **Vehicles/simulation:** `Simulation.cpp` schedules vehicle events, calculates paths, manages waiting queues, moves vehicles, and records arrivals.
- **Signals:** `TrafficSignal.cpp` chooses the incoming edge with the longest queue and switches based on green duration or queue threshold.
- **Metrics:** `Metrics.h/.cpp` record average travel time, total delay, throughput, average congestion, and objective-function history.
- **GUI:** `GUI.h` uses SFML and ImGui-SFML for play/pause, step, speed, green-duration, vehicle spawning, and visual road/node/signal/vehicle display.
- **Input:** `main.cpp` loads a demo network from `Custom Network Input.txt` and also provides a manual network builder.

## 3. Baseline results found
The second archive includes a baseline runner, 60-step scenario logs, scenario definitions, and `results.csv`.

| Scenario | Vehicle pairs | Avg travel time | Total delay | Throughput | Avg congestion |
|---|---:|---:|---:|---:|---:|
| Light | 1 | 7.340 | 389 | 53 | 1.304% |
| Normal | 9 | 6.582 | 362 | 55 | 1.594% |
| Heavy | 13 | 7.018 | 386 | 55 | 5.797% |

Heavy demand has the highest recorded average congestion and system pressure (0.058). Normal demand has the lowest recorded average travel time and total delay among these three runs. These are baseline observations, not evidence of improvement.

## 4. Test artifact review
`sprint1/tests.cpp` contains six assertion-based tests:
1. Congestion with zero capacity.
2. Travel time with zero flow.
3. Normal congestion.
4. Directed-edge data storage.
5. Valid Dijkstra path.
6. No-path Dijkstra case.

However, the archive does not contain a captured successful test execution output. Also, `tests.cpp` and `baseline_runner.cpp` include `TrafficSystem.h`, which is absent from both supplied archives. The main source archive instead uses `Graph.h`, `Simulation.h`, `Edge.h`, `Vehicle.h`, `TrafficSignal.h`, and `Metrics.h`. The test/baseline harness is therefore not demonstrably compatible with the submitted main project version.

## 5. Build/run verification
A prebuilt `TrafficSystem.exe` and CMake/Ninja build artifacts are present. The included CTest `LastTest.log` contains only start/end timestamps and no test cases or pass summary. A clean rebuild and successful automated test run are not proven by the supplied evidence.

## 6. Sprint 1 acceptance review

| Item | Evidence | Decision | Follow-up |
|---|---|---|---|
| Core simulation | Graph, routing, vehicle, signal, metrics and GUI source files | Partially verified | Live build/run demonstration |
| Three baseline scenarios | Light/normal/heavy logs and results.csv | Artifacts present; execution provenance unverified | Re-run on current branch |
| Unit tests | Six test functions in tests.cpp | Not yet accepted | Resolve header mismatch and capture test output |
| GitHub code | Source ZIP only; no Git history or URL | Not verifiable from ZIPs | Check repository, commits and PRs |
| Build/run | Prebuilt executable and build artifacts | Partially verified | Clean build and GUI demonstration |
| Eman's PO documents | Prepared separately | Review separately | Check ClickUp attachments and approval |

## 7. Contribution attribution
The artifacts show baseline scenario files/results and a test source file were prepared. Earlier planning assigned baseline testing to Fatima. The ZIP files do not identify the author of these files or establish Anousha's individual contribution. Confirm individual ownership through GitHub commits, ClickUp activity, or teammate confirmation before recording names as completed owners.

## 8. Actions before full Sprint 1 closure
1. Confirm that test/baseline files belong to the same current branch/version as the main project and resolve the `TrafficSystem.h` mismatch.
2. Perform a clean build and save the output.
3. Compile and run the unit tests; save actual pass/fail output.
4. Re-run light, normal and heavy baseline scenarios on the same current version.
5. Confirm individual contributions using GitHub/ClickUp history.
6. Agree the official baseline values with the team.
7. Record retrospective feedback and move unfinished work to the next sprint.

## 9. Product Owner conclusion
The submitted material shows substantial implementation and supporting artifacts: a graph-based simulator, congestion-aware Dijkstra routing, vehicle movement, queue-based traffic signals, performance metrics, an SFML/ImGui GUI, configuration input, three baseline scenario logs, and starter unit tests. The CSV provides reference values for light, normal and heavy demand.

**Sprint 1 should be marked Partially Verified, not fully accepted yet**, until the compatibility issue is resolved, clean build and test execution are demonstrated, GitHub state is checked, and individual contributions are confirmed.

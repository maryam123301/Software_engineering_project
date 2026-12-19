# Sprint 3 - Feature acceptance (Product Owner)

Decisions are recorded at the Sprint 3 review (17 Dec). A feature is **Accepted** only if every criterion below is met,
its PR is reviewed and merged into `develop`, and the Definition of Done (`docs/DEFINITION_OF_DONE.md`) is satisfied.

| ID | Feature						  | Developer | Acceptance criteria																																																																															  | Decision| Date | Comment |
|----|--------------------------------|-----------|-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------|---------|------|---------|
| F1 | Fixed-time signal mode		  | Maryam    | 1. Signal mode can be chosen (fixed / adaptive) without recompiling or via the GUI. 2. In fixed mode each incoming road gets green in turn for a fixed duration, regardless of queue length. 3. Adaptive stays the default and the Sprint 1 baseline `RESULT` lines are unchanged. 4. Same input gives the same output on every run.		  | Pending |      |         |
| F2 | CSV logging per time step	  | Maryam    | 1. One CSV file is written per run. 2. It has a header row and exactly one row per time step (100 steps = 100 rows). 3. Columns include time step, vehicles arrived, average congestion, objective value. 4. Fixed-time and adaptive runs write separate files with clear names.															  | Pending |      |         |
| F3 | Random road incidents		  | Eman	  | 1. An incident closes a road or reduces its capacity at a set step for a set duration. 2. No vehicle enters a closed road. 3. Vehicles spawned after the closure route around it. 4. Capacity is restored when the incident ends. 5. If the destination becomes unreachable the vehicle is rejected or waits, and the program does not crash. | Pending |      |         |
| F4 | Variable demand				  | Eman	  | 1. Demand level can change during a run (for example a rush-hour period). 2. Higher demand spawns more vehicles than lower demand for the same steps. 3. Results are repeatable (fixed seed or fixed schedule).																																  | Pending |      |         |
| F5 | Emergency vehicle (Could have) | Eman	  | 1. An emergency vehicle gets priority at signals. 2. On the same route it arrives no later than a normal vehicle. 3. Normal traffic still flows. Drop this feature first if Sprint 3 slips.																																					  | Pending |      |         |

## Open decisions to settle with the developers before the review
- Routing today is computed once when a vehicle spawns. Agree for F3: do vehicles already queued for a road that closes
  get re-routed, or do they wait? Whichever is chosen, F3 criteria 2 and 3 must still hold.
- The experiment "static vs congestion-aware routing" needs a routing switch that does not exist yet (Dijkstra always uses
  the congestion-aware travel time). It is added to the Sprint 4 backlog.

## Review checklist (run for every feature)
- [ ] PR reviewed by one other member and merged into `develop`
- [ ] Project builds; the unit tests in `sprint1/tests.cpp` pass
- [ ] Baseline `RESULT` lines still match `sprint1/baseline/results.csv` (adaptive mode, no incidents)
- [ ] ClickUp task set to Done and a comment added: "Accepted" or "Rejected: reason"

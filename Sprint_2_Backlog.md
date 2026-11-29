# Sprint 2 Backlog – Traffic Flow Optimization System

**Course:** EC-360 Software Engineering  
**Sprint:** Sprint 2 (3 December – 9 December 2026)  
**Prepared by:** Eman Rashid (Product Owner during Sprint 1)  
**Sprint Goal:** Remove hard-coded limits and make the network configurable.

> These stories are prepared for Sprint 2 planning. The team should confirm scope, estimates, and ownership during Sprint 2 planning. They describe planned work, not features already completed.

---

## US-21: Replace Fixed-Size Network Arrays with Dynamic Structures

**User Story**

As a system developer, I want the traffic network to use dynamic data structures instead of fixed-size arrays so that the simulator can support networks of different sizes.

**Acceptance Criteria**
- The network must not be restricted to the current fixed limits of 20 intersections, 100 roads, and 20 signals.
- Suitable dynamic structures must be used for intersections, roads, and signals.
- Adding network elements must not cause out-of-bounds access.
- Memory must be managed safely, without memory leaks.
- Existing graph, routing, signal, and simulation functionality must continue to work.

**Suggested priority:** High

---

## US-22: Load Road Network from a Configuration File

**User Story**

As a system operator, I want to load road and intersection information from a configuration file so that I can run different network layouts without changing and recompiling the source code.

**Acceptance Criteria**
- The system must read road-network information from a configuration file.
- The file must provide the required intersection and road details, including valid endpoints and road properties.
- The system must construct the network from the file contents.
- A missing or unreadable file must produce a clear error.
- Malformed or incomplete records must be detected and handled safely.
- A valid alternative network must be loadable without modifying the source code.

**Suggested priority:** High

---

## US-23: Load Vehicle Source-Destination Pairs from a File

**User Story**

As a system operator, I want to load vehicle source-destination pairs from a configuration file so that I can test different traffic-demand patterns without editing the source code.

**Acceptance Criteria**
- The system must read vehicle source-destination pairs from a file.
- Each source and destination must refer to an intersection that exists in the loaded network.
- Invalid intersection IDs must be rejected or reported clearly.
- Missing or malformed input files must be handled safely.
- Valid pairs must be passed to the vehicle-generation process.
- The simulator must be able to run with a different valid set of pairs without recompilation.

**Suggested priority:** High

---

## US-24: Validate Configuration Inputs

**User Story**

As a system operator, I want the simulator to validate configuration data so that invalid network or vehicle information does not cause crashes or incorrect simulation results.

**Acceptance Criteria**
- Invalid intersection and road endpoint IDs must be detected.
- Negative road lengths, invalid speed limits, and invalid capacities must be rejected.
- Missing files and malformed records must produce understandable error messages.
- Invalid vehicle source-destination pairs must not be used in the simulation.
- Validation failures must not leave the simulator in a partially corrupted state.

**Suggested priority:** High

---

## US-25: Add Unit Tests for Core Algorithms

**User Story**

As a developer, I want unit tests for BPR travel-time calculation, Dijkstra routing, and traffic-signal logic so that core behaviour can be checked after network changes.

**Acceptance Criteria**
- Tests must cover normal inputs for BPR travel-time calculation.
- Tests must cover representative Dijkstra cases, including a route and no available route.
- Tests must cover the traffic-signal selection logic.
- Tests must include relevant boundary or edge cases.
- Test results must be repeatable and failures must be identifiable.
- Existing behaviour must be checked again after dynamic structures and file loading are introduced.

**Suggested priority:** High

---

## Planning Notes

- These stories are proposed for Sprint 2 and must be reviewed by the team during sprint planning.
- Story points and individual assignees should be agreed by the team; they are intentionally left unestimated here.
- US-21 focuses on dynamic structures.
- US-22 and US-23 focus on configurable network and vehicle inputs.
- US-24 focuses on input validation.
- US-25 covers the planned unit tests for BPR, Dijkstra, and signal logic.
- During Sprint 2, Eman is Scrum Master and also has a separate assigned developer task: prepare 15 normal and edge test cases in a table. That test-case deliverable is separate from these Sprint 2 user stories.

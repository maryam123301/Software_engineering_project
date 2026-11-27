# Traffic Flow Optimization System
## Product Backlog – User Stories and Acceptance Criteria

**Project:** Traffic Flow Optimization System  
**Course:** EC-360 Software Engineering  
**Sprint:** Sprint 1 (26 November – 2 December 2026)  
**Product Owner:** Eman  
**Technology:** C++, Windows Forms, DSA

---

### US-01: Traffic Network Representation
**Priority:** High

**User Story:**

As a system user, I want roads and intersections to be represented as a directed graph so that the traffic network can be modelled efficiently.

**Acceptance Criteria:**
- The system must represent intersections as graph vertices.
- Roads must be represented as directed edges.
- Each road must store its length, speed limit and capacity.
- The system must support multiple connected intersections.

### US-02: Shortest Path Calculation
**Priority:** High

**User Story:**

As a driver, I want the system to calculate the shortest route between two intersections so that I can reach my destination efficiently.

**Acceptance Criteria:**
- The system must accept source and destination nodes.
- Dijkstra's algorithm must calculate the shortest path.
- The calculated path must contain valid connected roads.
- The system must handle cases where no path exists.

### US-03: Congestion Calculation
**Priority:** High

**User Story:**

As a traffic operator, I want the system to calculate road congestion so that I can identify busy roads.

**Acceptance Criteria:**
- The system must consider road capacity and traffic flow.
- Congestion must be calculated using the existing congestion formula.
- The system must handle roads with zero capacity safely.
- Congestion values must be available for performance evaluation.

### US-04: Congestion-Aware Travel Time
**Priority:** High

**User Story:**

As a driver, I want road travel time to change according to congestion so that route calculations reflect traffic conditions.

**Acceptance Criteria:**
- The system must calculate free-flow travel time.
- The BPR-based formula must account for congestion.
- Travel time must increase when congestion increases.
- Calculated travel times must be used by route planning.

### US-05: Vehicle Generation
**Priority:** High

**User Story:**

As a traffic operator, I want vehicles to be generated with source and destination intersections so that traffic movement can be simulated.

**Acceptance Criteria:**
- Each generated vehicle must have a unique ID.
- Each vehicle must have a source and destination.
- The system must calculate a route for each vehicle.
- Vehicles without a valid route must not enter the simulation.

### US-06: Vehicle Movement
**Priority:** High

**User Story:**

As a traffic operator, I want vehicles to move along calculated routes so that the system can simulate traffic flow.

**Acceptance Criteria:**
- Vehicles must follow their calculated paths.
- Vehicle movement must be updated during simulation steps.
- Vehicles must track their travel time.
- Vehicles must be marked as arrived when they reach their destination.

### US-07: Adaptive Traffic Signals
**Priority:** High

**User Story:**

As a traffic operator, I want traffic signals to adjust according to road queues so that traffic flow can be improved.

**Acceptance Criteria:**
- Signals must maintain red, yellow and green states.
- The system must consider road queue information.
- The signal must select a road according to the existing adaptive logic.
- Signal states must update during simulation.

### US-08: Vehicle Queue Management
**Priority:** High

**User Story:**

As a traffic operator, I want the system to monitor vehicle queues so that waiting traffic can be considered by signal control.

**Acceptance Criteria:**
- The system must track vehicles waiting on roads.
- Queue counts must update during simulation.
- Queue information must be available to traffic signals.
- Queue values must be displayed or accessible for evaluation.

### US-09: Throughput Measurement
**Priority:** High

**User Story:**

As a traffic operator, I want to measure the number of vehicles reaching their destinations so that I can evaluate network performance.

**Acceptance Criteria:**
- The system must count vehicles that reach their destinations.
- Arrived vehicles must not be counted more than once.
- Total throughput must be updated during simulation.
- Throughput must be available on the dashboard.

### US-10: Travel Time Measurement
**Priority:** High

**User Story:**

As a traffic operator, I want to calculate average vehicle travel time so that I can evaluate traffic efficiency.

**Acceptance Criteria:**
- The system must record the travel time of each vehicle.
- Only completed journeys should be included in average completed travel time.
- Average travel time must be calculated correctly.
- The result must be available for performance reporting.

### US-11: Traffic Delay Measurement
**Priority:** High

**User Story:**

As a traffic operator, I want to measure total traffic delay so that I can understand the extra time experienced by vehicles.

**Acceptance Criteria:**
- The system must track vehicle travel time.
- The system must calculate delay using a clearly defined free-flow baseline.
- Total delay must update as vehicles arrive.
- Delay must be available in performance metrics.

### US-12: Average Congestion Measurement
**Priority:** Medium

**User Story:**

As a traffic operator, I want to monitor average network congestion so that I can identify overall traffic conditions.

**Acceptance Criteria:**
- The system must calculate congestion for individual roads.
- The system must calculate an average for the network.
- The system must handle an empty network safely.
- Average congestion must be available on the dashboard.

### US-13: Configurable Traffic Network
**Priority:** High – Sprint 2

**User Story:**

As a system administrator, I want to load road network information from a configuration file so that I can change the network without modifying the source code.

**Acceptance Criteria:**
- The system must read road information from a file.
- Each road must contain valid network information.
- The system must support different network configurations.
- Invalid file data must produce an appropriate error.

### US-14: Dynamic Network Size
**Priority:** High – Sprint 2

**User Story:**

As a system administrator, I want the system to support dynamically sized traffic networks so that it is not restricted by fixed node and road limits.

**Acceptance Criteria:**
- The system must not depend on the existing fixed limits of 20 nodes and 100 roads.
- Dynamic data structures must be used where appropriate.
- Adding roads and intersections must not cause invalid memory access.
- Existing simulation functionality must continue working.

### US-15: Vehicle Source and Destination Configuration
**Priority:** Medium – Sprint 2

**User Story:**

As a system administrator, I want to load vehicle source and destination pairs from a configuration file so that different traffic demands can be tested.

**Acceptance Criteria:**
- The system must read source-destination pairs from a file.
- Source and destination IDs must be validated.
- Invalid intersection IDs must be rejected.
- Valid vehicle pairs must be used during simulation.

### US-16: Input Validation
**Priority:** High – Sprint 2

**User Story:**

As a system administrator, I want the system to validate network inputs so that invalid data does not cause simulation errors.

**Acceptance Criteria:**
- Negative road lengths and invalid capacities must be rejected.
- Invalid intersection IDs must be detected.
- Missing configuration files must be handled.
- The system must display understandable error messages.

### US-17: Road Incident Simulation
**Priority:** Medium – Sprint 3

**User Story:**

As a traffic operator, I want to simulate random road incidents so that the system can evaluate traffic under unexpected conditions.

**Acceptance Criteria:**
- The system must support road closure incidents.
- The system must support reduced road capacity.
- Affected roads must influence route calculation.
- The simulation must handle incidents safely.

### US-18: Variable Traffic Demand
**Priority:** Medium – Sprint 3

**User Story:**

As a traffic operator, I want to vary the number of generated vehicles so that I can simulate different traffic demand conditions.

**Acceptance Criteria:**
- The system must support different vehicle generation rates.
- Low, medium and high demand scenarios must be testable.
- Vehicle generation must follow the selected demand configuration.
- Simulation metrics must reflect the different scenarios.

### US-19: Fixed-Time Signal Comparison
**Priority:** Medium – Sprint 3

**User Story:**

As a traffic analyst, I want to compare fixed-time and adaptive traffic signals so that I can evaluate the effectiveness of adaptive signal control.

**Acceptance Criteria:**
- The system must support a fixed-time signal mode.
- The system must retain adaptive signal mode.
- Both modes must be tested under comparable traffic conditions.
- Performance metrics must be recorded for comparison.

### US-20: Traffic Dashboard and Performance Visualization
**Priority:** Medium

**User Story:**

As a traffic operator, I want to view simulation activity and performance metrics through a graphical dashboard so that I can understand traffic conditions easily.

**Acceptance Criteria:**
- The dashboard must display the traffic network.
- Vehicle activity must be represented visually.
- The dashboard must display throughput, average travel time, congestion and total delay.
- Dashboard information must update during simulation.

---

**End of Product Backlog – Sprint 1**
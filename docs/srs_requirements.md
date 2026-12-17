# Requirements for the SRS (Product Owner input)

Each requirement can be tested; the "Verified by" column names where.

## Functional requirements
| ID    | Requirement																																		    | Verified by							  |
|-------|-------------------------------------------------------------------------------------------------------------------------------------------------------|-----------------------------------------|
| FR-01 | The system loads a road network (intersections, directed roads with length, speed, capacity, discharge rate) and a vehicle schedule from a text file. | Baseline runner; loader tests			  |
| FR-02 | The system supports networks of any size; there is no fixed limit on intersections, roads or vehicles.												| Sprint 2 dynamic-structure tests		  |
| FR-03 | The system routes each vehicle with Dijkstra using congestion-aware travel time (BPR formula).													    | Unit tests for travel time and Dijkstra |
| FR-04 | In adaptive mode each intersection gives green to the incoming road with the longest queue, one road at a time.										| Signal unit tests						  |
| FR-05 | In fixed-time mode each incoming road gets green in turn for a fixed duration.																		| F1 acceptance					          |
| FR-06 | The system supports road incidents (closure or reduced capacity) that start and end at set steps.														| F3 acceptance							  |
| FR-07 | The system supports changing demand levels during a run.																								| F4 acceptance							  |
| FR-08 | The system supports emergency vehicles with priority (optional).																						| F5 acceptance							  |
| FR-09 | The system reports average travel time, total delay, throughput and average congestion.																| Baseline results						  |
| FR-10 | The system writes one CSV row per time step for each run.																								| F2 acceptance							  |
| FR-11 | The GUI shows the network, vehicles, queues and metrics, and lets the user control signal mode and incidents.											| S4-01, S4-02							  |

## Non-functional requirements
| ID	 | Requirement																								| Verified by								   |
|--------|----------------------------------------------------------------------------------------------------------|----------------------------------------------|
| NFR-01 | Repeatability: the same input always gives the same output.												| Baseline re-runs are identical			   |
| NFR-02 | Memory safety: no leaks or invalid pointers when networks grow or are destroyed.							| AddressSanitizer run on the tests            |
| NFR-03 | Testability: unit tests and a baseline regression run exist and pass before every merge.					| `sprint1/tests.cpp`, baseline `RESULT` lines |
| NFR-04 | Robustness: bad input (missing file, invalid IDs, unreachable destination) is reported without crashing. | Edge-case test table                         |
| NFR-05 | Portability: standard C++17, built with CMake or Visual Studio.											| Build steps in README                        |

# Experiment scenarios for Sprint 4

**Fixed for every run:** network `Custom Network Input.txt` (6 intersections, 15 roads), 100 steps, green phase 5,
no randomness (same input = same output). Demand levels are the Sprint 1 baseline ones:
- **normal** - the 14 vehicles in the file
- **heavy** - that schedule repeated 6 times, one repeat every 5 steps (84 vehicles), road capacity and discharge rate capped at 3

**Measured in every run (from the existing metrics):** average travel time, total delay, throughput (vehicles per step),
average congestion %, plus the per-step CSV.

| Exp | Question                                                                                                                     | Demand									 | Runs										            	| What changes         | Expected										  |
|-----|------------------------------------------------------------------------------------------------------------------------------|-------------------------------------------|----------------------------------------------------------|----------------------|--------------------------------------------------|
| E1  | Fixed-time vs adaptive signals                                                                                               | normal                                    | R1 fixed, R2 adaptive									| signal mode only     | adaptive is equal or better                      |
| E2  | Fixed-time vs adaptive signals under stres                                                                                   | heavy                                     | R3 fixed, R4 adaptive									| signal mode only     | adaptive clearly better on delay and travel time |
| E3  | Static vs congestion-aware routing                                                                                           | heavy, adaptive signals				     | R5 static routing, R4 congestion-aware					| routing weights only | congestion-aware has lower delay                 |
| E4  | Effect of an incident                                                                                                        | heavy, adaptive signals, congestion-aware | R6 road 1->4 closed from step 20 to 50, compared with R4 | incident only        | delay rises, the system recovers after step 50   |

## Run list
| Run| Signals  | Routing					 | Incident						 | Output file (suggested)    |
|----|----------|----------------------------|-------------------------------|----------------------------|
| R1 | fixed    | congestion-aware			 | none							 | results_normal_fixed.csv   |
| R2 | adaptive | congestion-aware			 | none						     | results_normal_adaptive.csv|
| R3 | fixed	| congestion-aware			 | none							 | results_heavy_fixed.csv    |
| R4 | adaptive | congestion-aware			 | none							 | results_heavy_adaptive.csv |
| R5 | adaptive | static (free-flow weights) | none							 | results_heavy_static.csv   |
| R6 | adaptive | congestion-aware			 | road 1->4 closed, steps 20-50 | results_heavy_incident.csv |

## Checks and prerequisites
- **Regression check:** R2 and R4 must reproduce the Sprint 1 baseline numbers in `sprint1/baseline/results.csv`
  (normal: 6.429 / 19.500 / 0.140 / 1.389; heavy: 15.583 / 882.250 / 0.840 / 10.556).
- **Needs a code switch for static routing** (backlog item B2). If it is not built in time, report E3 as not run.
- Incident road 1->4 is the middle link between North-Mid and South-Mid (capacity 3).
- Output: one summary table (6 rows) and charts for E1/E2 (fixed vs adaptive), E3 (static vs dynamic) and E4 (delay over time).

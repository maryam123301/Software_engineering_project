# Baseline scenarios (Sprint 1)
Fixed for every run: 60 simulation steps, green duration T_g = 5, same 6-node / 15-edge network
(taken from "Custom Network Input.txt"). Only the vehicle list differs. Inputs are in baseline/inputs/.

| Scenario | Input file | Vehicles (time src dst) |
|---|---|---|
| Light  | inputs/light.txt  | 1 vehicle: 0 -> 5 at t=0 |
| Normal | inputs/normal.txt | the existing 14 vehicles from the demo file |
| Heavy  | inputs/heavy.txt  | 40 vehicles, 4 per step for t=0..9, 8 source/destination pairs |

Build (from DS_Project_TrafficSystem/):
  g++ -std=c++17 -I. baseline/baseline_runner.cpp Graph.cpp Node.cpp Edge.cpp Simulation.cpp Metrics.cpp TrafficSignal.cpp Vehicle.cpp -o baseline_runner
Run:
  ./baseline_runner baseline/inputs/light.txt  > baseline/scenario1_light.txt
  ./baseline_runner baseline/inputs/normal.txt > baseline/scenario2_normal.txt
  ./baseline_runner baseline/inputs/heavy.txt  > baseline/scenario3_heavy.txt

Metrics (last RESULT line of each output):
- avg_travel_time, total_delay, throughput (vehicles/step), avg_congestion_pct: from Metrics::printSummary
- system_pressure: no such metric exists in the code; defined here as the average per-step objective
  function value (alpha*queue + beta*(flow/capacity)^2, section 4.9). Confirm this definition with the team.

# Sprint 3 Testing Guide

## Automated test

Run the compile command in the root `README.md`. The test covers variable demand generation, repeatability, incident impact, incident expiry, simulation incident activation, and emergency vehicle priority (queue jump, red-signal pass, reproducible spawn).

## Manual application checks

1. Run the application and load the demo network.
2. Enable variable traffic demand.
3. Enter a normal rate smaller than the peak rate and a valid peak interval.
4. Enable random road incidents and enter a positive incident count.
5. Run the simulation and inspect road travel-time/congestion values and vehicle progress.
6. Enable emergency vehicles and enter a count; emergency vehicles show `[EMERGENCY]` in the console state and their count/average time in the final metrics.
7. Repeat with the same settings. The event schedules are seeded and should be reproducible.

## Expected behaviour

- More vehicles are scheduled during the peak window than during normal steps.
- Incident-affected roads have lower effective capacity and higher travel time.
- Emergency vehicles leave a queue before normal vehicles, pass red signals, and have lower travel time.
- Once an incident expires, the road returns to its normal effective capacity and speed.
- The existing routing, signal, and metrics pipeline remains in use.

## Evidence to capture for Git/ClickUp

- Screenshot of the application prompt enabling variable demand.
- Screenshot of the application prompt enabling random incidents.
- Screenshot or console output showing `Sprint 3 tests passed.`
- Screenshot of a simulation run with incident-affected road metrics.
- GitHub branch and commit screenshot after pushing.

Do not mark the full GUI application as successfully tested until it has been built and run with the project's SFML/ImGui dependencies.


## Sprint 4 test and manual GUI checks

Compile and run the Sprint 4 test the same way as the Sprint 3 test:

```
cl /std:c++17 /EHsc /I DS_Project_TrafficSystem tests\test_sprint4.cpp DS_Project_TrafficSystem\Edge.cpp DS_Project_TrafficSystem\Graph.cpp DS_Project_TrafficSystem\Node.cpp DS_Project_TrafficSystem\Simulation.cpp DS_Project_TrafficSystem\Metrics.cpp DS_Project_TrafficSystem\TrafficSignal.cpp DS_Project_TrafficSystem\Vehicle.cpp DS_Project_TrafficSystem\TrafficDemand.cpp /Fe:test_sprint4.exe
test_sprint4.exe
```

Expected: `Sprint 4 tests passed.`

Manual GUI checklist (take a screenshot of each):

1. Cars and roads show their textures (not white boxes).
2. Choose a road in **ROAD INCIDENT**, press **Trigger Incident**: the road turns red with a dot, `Active incidents` increases, and it clears after the duration.
3. Press **Spawn Emergency**: a larger red car with a blue beacon appears and passes queues and red lights.
4. Switch **SIGNAL MODE** between Adaptive and Fixed-time and watch the lights change.
5. Move **Green duration**: the signal phases get shorter or longer.
6. Press **Reset Simulation**: time returns to 0 and the scenario replays.

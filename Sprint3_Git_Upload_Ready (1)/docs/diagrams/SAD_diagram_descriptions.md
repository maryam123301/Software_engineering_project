# Eman — Diagram Descriptions for the SAD

## Class Diagram
The class diagram shows the main structure of the Traffic Flow Optimization System. `Graph` contains the network's `Node` and `Edge` objects, while `Simulation` coordinates the graph, vehicles, traffic signals, and performance metrics. Vehicles traverse edges, and each traffic signal controls the incoming edges at an intersection. Sprint 3 also adds temporary incident state to each road edge and event scheduling to the simulation.

## State Diagram
The state diagram represents the lifecycle of a vehicle. A vehicle enters the `WAITING` state when it is spawned and queued for a road. It moves to `MOVING` when the signal is green and downstream road capacity is available; it can return to `WAITING` when it finishes an edge but still has more route edges. It reaches `ARRIVED` when it completes its destination route. Waiting and moving self-transitions represent continued waiting and remaining travel time.

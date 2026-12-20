#ifndef EDGE_H
#define EDGE_H

#include <queue>
#include <iostream>

// ============================================================
// Edge.h — Directed road segment between two intersections.
//
// KEY CHANGE from pointer-based version:
//   waitingQueue stores VEHICLE IDs (int), not Vehicle*.
//   This completely eliminates dangling-pointer / heap-
//   corruption bugs caused by std::vector<Vehicle> reallocating
//   when new vehicles are pushed in. IDs are stable forever.
//
// BPR Travel Time formula:
//   w_ij(t) = w_free * (1 + alpha * (f/c)^beta)
// ============================================================

class Edge {
public:

    // ── Identity ──────────────────────────────────────────────
    int from;
    int to;

    // ── Physical Properties ───────────────────────────────────
    double length;        // l_ij  : road length (km)
    double maxSpeed;      // v_max : speed limit
    int    capacity;      // c_ij  : max vehicles on road at once

    // ── BPR Parameters ────────────────────────────────────────
    double alpha;         // congestion sensitivity  (default 0.15)
    double beta;          // nonlinearity factor     (default 4.0)

    // ── Dynamic State (reset/updated every step) ──────────────
    int flow;             // f_ij(t) : vehicles currently ON this road
    int arrivals;         // a_ij(t) : entered this step
    int departures;       // x_ij(t) : left road → joined queue
    int discharged;       // d_ij(t) : released from queue this step
    int signalState;      // g_ij(t) : 1=green, 0=red
    int maxDischargeRate; // μ_ij   : max released per green step

    // Temporary road-incident state (Sprint 3)
    int incidentStepsRemaining;
    double incidentSpeedFactor;
    double incidentCapacityFactor;

    // ── Queue stores VEHICLE IDs, not pointers ────────────────
    // This is the critical fix: IDs never become invalid even
    // when the vehicles vector reallocates.
    std::queue<int> waitingQueue;  // Q_ij(t)

    // ── Constructor ───────────────────────────────────────────
    Edge(int from, int to, double length, double maxSpeed,
        int capacity, int maxDischargeRate,
        double alpha = 0.15, double beta = 4.0);

    // ── Computed Properties ────────────────────────────────────
    double getFreeFlowTime() const;   // l / v_max
    double getTravelTime()   const;   // BPR formula
    double getCongestion()   const;   // f / c
    int    getQueueLength()  const;   // waitingQueue.size()
    int    getEffectiveCapacity() const;
    bool   isIncidentActive() const;
    void   startIncident(int duration, double speedFactor, double capacityFactor);
    void   updateIncident();
    void   resetDynamicState();   // Sprint 4: used by Simulation::reset()

    // ── State Update ──────────────────────────────────────────
    void updateFlow();          // f(t+1) = f(t) + arr - dep
    void resetStepCounters();   // zero arrivals/departures/discharged

    void printState() const;
};

#endif

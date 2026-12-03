#ifndef NODE_H
#define NODE_H

#include <vector>
#include <string>
#include <iostream>

// Forward declaration
class Edge;

// ============================================================
// Node.h — Represents an intersection in the road network.
//
// Each node knows its incoming and outgoing edges.
// The Node itself does NOT control signals — that is the
// job of TrafficSignal. However, the Node stores pointers
// to all edges so the signal controller can query queues.
// ============================================================

class Node {
public:

    // ── Identity ──────────────────────────────────────────────
    int    id;
    std::string name;  // Human-readable label e.g. "Central Square"

    // ── Connected Edges ───────────────────────────────────────
    // Pointers to edges coming INTO this intersection (for signals)
    std::vector<Edge*> incomingEdges;

    // Pointers to edges going OUT of this intersection (for routing)
    std::vector<Edge*> outgoingEdges;

    // ── Constructor ───────────────────────────────────────────
    Node(int id, const std::string& name = "");

    // ── Edge Registration ─────────────────────────────────────
    // Called by Graph when building the network
    void addIncomingEdge(Edge* edge);
    void addOutgoingEdge(Edge* edge);

    // ── Queries ───────────────────────────────────────────────

    // Returns the incoming edge with the longest waiting queue.
    // Used by TrafficSignal to decide which road gets green.
    // Returns nullptr if no incoming edges exist.
    Edge* getMaxQueueIncomingEdge() const;

    // Total vehicles waiting across all incoming queues at this node
    int getTotalWaitingVehicles() const;

    // ── Debug ──────────────────────────────────────────────────
    void printState() const;
};

#endif // NODE_H
#pragma once

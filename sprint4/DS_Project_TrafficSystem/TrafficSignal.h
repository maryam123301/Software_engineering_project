#ifndef TRAFFICSIGNAL_H
#define TRAFFICSIGNAL_H

#include <vector>
#include <iostream>

class Edge;
class Node;

// ============================================================
// TrafficSignal.h — Controls which incoming road at an
// intersection is allowed to release vehicles each step.
//
// Signal rules (from project spec):
//   • Only ONE incoming edge can be green at a time
//   • Green is given to the edge with the longest queue
//   • Green stays on for greenDuration steps (T_g)
//     OR until the queue drops below a threshold
//   • After that, re-evaluate and pick the new max-queue edge
//
// Signal constraint: Σ g_ij(t) = 1  for all incoming edges
// ============================================================

class TrafficSignal {
public:

    // Sprint 4: signal control mode selectable from the GUI.
    //   ADAPTIVE   : green goes to the longest queue (original behaviour)
    //   FIXED_TIME : green rotates round-robin every greenDuration steps
    enum class Mode { ADAPTIVE, FIXED_TIME };

    // ── Identity ──────────────────────────────────────────────
    int intersectionId;     // Node ID this signal belongs to

    // ── Timing Parameters ─────────────────────────────────────
    int greenDuration;      // T_g : how many steps one green phase lasts
    int queueThreshold;     // if active queue drops below this → switch early

    // ── State ─────────────────────────────────────────────────
    Edge* activeEdge;       // Currently green edge (nullptr if none)
    int   timerCount;       // Steps elapsed in current green phase
    Mode  mode;             // Sprint 4
    int   fixedIndex;       // Sprint 4: round-robin position for FIXED_TIME

    // ── Constructor ───────────────────────────────────────────
    TrafficSignal(int intersectionId, int greenDuration = 5,
        int queueThreshold = 0);

    // ── Per-Step Update ───────────────────────────────────────
    // Main method called each simulation step.
    // 1. If no active edge → find max-queue edge and set it green
    // 2. If active edge is green:
    //      a. Increment timer
    //      b. If timer >= greenDuration OR queue <= threshold → switch
    // 3. Enforces constraint: only one edge is green at a time
    //
    // incomingEdges : all edges pointing INTO this intersection
    void update(std::vector<Edge*>& incomingEdges);

    // ── Queries ───────────────────────────────────────────────

    // Is a specific edge currently green at this intersection?
    bool isGreen(Edge* edge) const;

    // Which edge currently has the green light?
    Edge* getActiveEdge() const;

    // ── Debug ──────────────────────────────────────────────────
    void printState() const;

private:
    // Sets all edges red, then sets the chosen edge green.
    // Enforces the single-green constraint.
    void setGreen(Edge* chosenEdge, std::vector<Edge*>& incomingEdges);

    // Finds the incoming edge with the longest queue.
    Edge* findMaxQueueEdge(std::vector<Edge*>& incomingEdges) const;
};

#endif // TRAFFICSIGNAL_H
#pragma once

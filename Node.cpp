#include "Node.h"
#include "Edge.h"

// ============================================================
// Node.cpp — Intersection implementation.
// ============================================================

Node::Node(int id, const std::string& name)
    : id(id), name(name)
{
}

void Node::addIncomingEdge(Edge* edge) {
    incomingEdges.push_back(edge);
}

void Node::addOutgoingEdge(Edge* edge) {
    outgoingEdges.push_back(edge);
}

// ── Max Queue Incoming Edge ───────────────────────────────────
// Scans all incoming edges and returns the one with the longest
// waiting queue. This is what the TrafficSignal uses to decide
// which road gets the green light:
//   g_ij(t) = 1  for edge with maximum Q_ij(t)
Edge* Node::getMaxQueueIncomingEdge() const {
    if (incomingEdges.empty()) return nullptr;

    Edge* bestEdge = nullptr;
    int   maxQueue = -1;

    for (Edge* e : incomingEdges) {
        int qLen = e->getQueueLength();
        if (qLen > maxQueue) {
            maxQueue = qLen;
            bestEdge = e;
        }
    }
    return bestEdge;
}

// ── Total Waiting Vehicles ────────────────────────────────────
int Node::getTotalWaitingVehicles() const {
    int total = 0;
    for (Edge* e : incomingEdges) {
        total += e->getQueueLength();
    }
    return total;
}

// ── Debug ─────────────────────────────────────────────────────
void Node::printState() const {
    std::cout << "  Node [" << id << "] " << name
        << "  Incoming edges: " << incomingEdges.size()
        << "  Outgoing edges: " << outgoingEdges.size()
        << "  Total waiting: " << getTotalWaitingVehicles()
        << "\n";
}

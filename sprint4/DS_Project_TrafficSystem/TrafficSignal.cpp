#include "TrafficSignal.h"
#include "Edge.h"

TrafficSignal::TrafficSignal(int intersectionId, int greenDuration, int queueThreshold)
    : intersectionId(intersectionId),
    greenDuration(greenDuration),
    queueThreshold(queueThreshold),
    activeEdge(nullptr),
    timerCount(0),
    mode(Mode::ADAPTIVE),
    fixedIndex(0) {
}

void TrafficSignal::update(std::vector<Edge*>& incomingEdges) {
    if (incomingEdges.empty()) return;

    if (mode == Mode::FIXED_TIME) {
        bool advance = (activeEdge == nullptr);
        if (!advance) {
            timerCount++;
            if (timerCount >= greenDuration) advance = true;
        }
        if (advance) {
            if (activeEdge != nullptr) fixedIndex++;
            fixedIndex %= static_cast<int>(incomingEdges.size());
            setGreen(incomingEdges[static_cast<size_t>(fixedIndex)], incomingEdges);
            timerCount = 0;
        }
        return;
    }

    bool shouldSwitch = false;
    if (activeEdge == nullptr) {
        shouldSwitch = true;
    }
    else {
        timerCount++;
        if (timerCount >= greenDuration) shouldSwitch = true;
        if (activeEdge->getQueueLength() <= queueThreshold) shouldSwitch = true;
    }

    if (shouldSwitch) {
        Edge* best = findMaxQueueEdge(incomingEdges);
        if (best) {
            setGreen(best, incomingEdges);
            timerCount = 0;
        }
        else {
            // No edge with positive queue – turn all red
            for (Edge* e : incomingEdges) e->signalState = 0;
            activeEdge = nullptr;
        }
    }
}

void TrafficSignal::setGreen(Edge* chosen, std::vector<Edge*>& incomingEdges) {
    for (Edge* e : incomingEdges) e->signalState = 0;
    chosen->signalState = 1;
    activeEdge = chosen;
}

Edge* TrafficSignal::findMaxQueueEdge(std::vector<Edge*>& incomingEdges) const {
    Edge* best = nullptr;
    int maxQ = -1;
    for (Edge* e : incomingEdges) {
        int q = e->getQueueLength();
        if (q > maxQ) {
            maxQ = q;
            best = e;
        }
    }
    // Only return if there is at least one vehicle waiting
    return (maxQ > 0) ? best : nullptr;
}

bool TrafficSignal::isGreen(Edge* e) const { return activeEdge == e && e; }
Edge* TrafficSignal::getActiveEdge() const { return activeEdge; }

void TrafficSignal::printState() const {
    std::cout << "  Signal @ Node " << intersectionId;
    if (activeEdge)
        std::cout << "  GREEN: [" << activeEdge->from << "->" << activeEdge->to << "]"
        << "  Timer: " << timerCount << "/" << greenDuration
        << "  Queue: " << activeEdge->getQueueLength();
    else
        std::cout << "  All RED (no queues)";
    std::cout << "\n";
}
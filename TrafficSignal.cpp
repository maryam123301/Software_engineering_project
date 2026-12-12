
#include "TrafficSignal.h"
#include "Edge.h"

TrafficSignal::TrafficSignal(int intersectionId,
                             int greenDuration,
                             int queueThreshold)
    : intersectionId(intersectionId),
      greenDuration(greenDuration),
      queueThreshold(queueThreshold),
      activeEdge(nullptr),
      timerCount(0),
      fixedIndex(0) {
}

void TrafficSignal::update(
    std::vector<Edge*>& incomingEdges,
    SignalMode mode) {

    if (incomingEdges.empty()) return;

    // FIXED-TIME CONTROL
    if (mode == SignalMode::FIXED_TIME) {

        if (activeEdge == nullptr) {
            fixedIndex = 0;
            setGreen(incomingEdges[fixedIndex], incomingEdges);
            timerCount = 0;
            return;
        }

        timerCount++;

        if (timerCount >= greenDuration) {
            fixedIndex = (fixedIndex + 1) %
                         static_cast<int>(incomingEdges.size());

            setGreen(incomingEdges[fixedIndex], incomingEdges);
            timerCount = 0;
        }

        return;
    }

    // EXISTING ADAPTIVE CONTROL
    bool shouldSwitch = false;

    if (activeEdge == nullptr) {
        shouldSwitch = true;
    }
    else {
        timerCount++;

        if (timerCount >= greenDuration)
            shouldSwitch = true;

        if (activeEdge->getQueueLength() <= queueThreshold)
            shouldSwitch = true;
    }

    if (shouldSwitch) {
        Edge* best = findMaxQueueEdge(incomingEdges);

        if (best) {
            setGreen(best, incomingEdges);
            timerCount = 0;
        }
        else {
            for (Edge* e : incomingEdges)
                e->signalState = 0;

            activeEdge = nullptr;
        }
    }
}

void TrafficSignal::setGreen(
    Edge* chosen,
    std::vector<Edge*>& incomingEdges) {

    for (Edge* e : incomingEdges)
        e->signalState = 0;

    chosen->signalState = 1;
    activeEdge = chosen;
}

Edge* TrafficSignal::findMaxQueueEdge(
    std::vector<Edge*>& incomingEdges) const {

    Edge* best = nullptr;
    int maxQ = -1;

    for (Edge* e : incomingEdges) {
        int q = e->getQueueLength();

        if (q > maxQ) {
            maxQ = q;
            best = e;
        }
    }

    return (maxQ > 0) ? best : nullptr;
}

bool TrafficSignal::isGreen(Edge* e) const {
    return activeEdge == e && e;
}

Edge* TrafficSignal::getActiveEdge() const {
    return activeEdge;
}

void TrafficSignal::printState() const {
    std::cout << "  Signal @ Node " << intersectionId;

    if (activeEdge) {
        std::cout << "  GREEN: ["
                  << activeEdge->from << "->"
                  << activeEdge->to << "]"
                  << "  Timer: " << timerCount
                  << "/" << greenDuration
                  << "  Queue: "
                  << activeEdge->getQueueLength();
    }
    else {
        std::cout << "  All RED (no queues)";
    }

    std::cout << "\n";
}

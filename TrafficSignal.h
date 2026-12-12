#ifndef TRAFFICSIGNAL_H
#define TRAFFICSIGNAL_H
#include <vector>
#include <iostream>

class Edge;
class Node;

enum class SignalMode {
    ADAPTIVE,
    FIXED_TIME
};

class TrafficSignal {
public:
    int intersectionId;
    int greenDuration;
    int queueThreshold;

    Edge* activeEdge;
    int timerCount;

    TrafficSignal(int intersectionId, int greenDuration = 5,
                  int queueThreshold = 0);

    void update(std::vector<Edge*>& incomingEdges,
                SignalMode mode = SignalMode::ADAPTIVE);

    bool isGreen(Edge* edge) const;
    Edge* getActiveEdge() const;
    void printState() const;

private:
    int fixedIndex;

    void setGreen(Edge* chosenEdge,
                  std::vector<Edge*>& incomingEdges);

    Edge* findMaxQueueEdge(
        std::vector<Edge*>& incomingEdges) const;
};

#endif

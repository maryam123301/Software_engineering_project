#ifndef VEHICLE_H
#define VEHICLE_H

#include <vector>
#include <string>
#include <iostream>

class Edge;  // forward declaration

class Vehicle {
public:
    enum class Status { MOVING, WAITING, ARRIVED };
    // Sprint 3: vehicle type. EMERGENCY vehicles get queue and signal priority.
    enum class Type { NORMAL, EMERGENCY };

    int id;
    int source;
    int destination;

    // Path stored as a sequence of EDGES (not nodes)
    std::vector<Edge*> pathEdges;
    int pathIndex;   // index of the next edge to take (0 = first edge)

    int remainingTime;
    int edgeTravelTime;   // Sprint 4: total steps for the current edge (GUI progress)
    int currentEdgeFrom;
    int currentEdgeTo;
    Status status;
    Type type;

    int spawnTime;
    int arrivalTime;
    double totalTravelTime;

    Vehicle(int id, int source, int destination, int spawnTime = 0,
            Type type = Type::NORMAL);

    void setPath(const std::vector<Edge*>& computedPath);
    bool hasNextEdge() const;
    Edge* getNextEdge() const;   // returns the next Edge to traverse

    bool tick();
    void enterEdge(Edge* e, int travelTime);
    void startWaiting();
    void stopWaiting();
    void arrive(int currentTime);

    bool isEmergency() const;
    bool hasArrived() const;
    bool isMoving() const;
    bool isWaiting() const;
    int getTotalTravelTime() const;
    std::string getStatusString() const;

    void printState() const;
};

#endif
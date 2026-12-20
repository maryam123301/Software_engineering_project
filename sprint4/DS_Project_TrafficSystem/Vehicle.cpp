#include "Vehicle.h"
#include "Edge.h"
#include <iomanip>

Vehicle::Vehicle(int id, int source, int destination, int spawnTime, Type type)
    : id(id), source(source), destination(destination),
    pathIndex(0), remainingTime(0), edgeTravelTime(1),
    currentEdgeFrom(-1), currentEdgeTo(-1),
    status(Status::WAITING), type(type),
    spawnTime(spawnTime), arrivalTime(-1),
    totalTravelTime(0.0) {
}

void Vehicle::setPath(const std::vector<Edge*>& computedPath) {
    pathEdges = computedPath;
    pathIndex = 0;
}

bool Vehicle::hasNextEdge() const {
    return pathIndex < static_cast<int>(pathEdges.size());
}

Edge* Vehicle::getNextEdge() const {
    if (!hasNextEdge()) return nullptr;
    return pathEdges[pathIndex];
}

bool Vehicle::tick() {
    if (status != Status::MOVING) return false;
    if (remainingTime > 0) remainingTime--;
    return (remainingTime == 0);
}

void Vehicle::enterEdge(Edge* e, int travelTime) {
    currentEdgeFrom = e->from;
    currentEdgeTo = e->to;
    remainingTime = (travelTime > 0) ? travelTime : 1;
    edgeTravelTime = remainingTime;
    status = Status::MOVING;
    // Do NOT increment pathIndex here – it will be incremented after finishing the edge
}

void Vehicle::startWaiting() {
    status = Status::WAITING;
    currentEdgeFrom = -1;
    currentEdgeTo = -1;
}

void Vehicle::stopWaiting() {
    // status will be set to MOVING by enterEdge
}

void Vehicle::arrive(int currentTime) {
    status = Status::ARRIVED;
    arrivalTime = currentTime;
    totalTravelTime = static_cast<double>(arrivalTime - spawnTime);
}

bool Vehicle::isEmergency() const { return type == Type::EMERGENCY; }
bool Vehicle::hasArrived() const { return status == Status::ARRIVED; }
bool Vehicle::isMoving()   const { return status == Status::MOVING; }
bool Vehicle::isWaiting()  const { return status == Status::WAITING; }

int Vehicle::getTotalTravelTime() const {
    if (arrivalTime < 0) return -1;
    return arrivalTime - spawnTime;
}

std::string Vehicle::getStatusString() const {
    switch (status) {
    case Status::MOVING:  return "MOVING";
    case Status::WAITING: return "WAITING";
    case Status::ARRIVED: return "ARRIVED";
    default:              return "UNKNOWN";
    }
}

void Vehicle::printState() const {
    std::cout << "  Vehicle #" << id << (isEmergency() ? " [EMERGENCY]" : "")
        << "  " << source << " -> " << destination
        << "  Status: " << getStatusString();
    if (status == Status::MOVING) {
        std::cout << "  Edge: [" << currentEdgeFrom << "->" << currentEdgeTo << "]"
            << "  TimeLeft: " << remainingTime;
    }
    if (status == Status::ARRIVED) {
        std::cout << "  TravelTime: " << getTotalTravelTime() << " steps";
    }
    std::cout << "  Path: [";
    for (size_t i = 0; i < pathEdges.size(); ++i) {
        std::cout << pathEdges[i]->from << "->" << pathEdges[i]->to;
        if (i + 1 < pathEdges.size()) std::cout << " , ";
    }
    std::cout << "]\n";
}
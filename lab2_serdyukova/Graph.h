#pragma once
#include "Pipe.h"
#include "CompressorStation.h"
#include <unordered_map>
#include <vector>
#include <set>

struct Connection {
    int sourceStationId;    
    int targetStationId;    
    int pipeId;             
    double diameter;        
};

class Graph {
private:
    std::unordered_map<int, std::vector<Connection>> adjacencyList;
    std::set<int> usedPipes; 

public:
    void addConnection(int sourceId, int targetId, int pipeId, double diameter);
    bool isPipeUsed(int pipeId) const;
    void markPipeAsUsed(int pipeId);
    const std::unordered_map<int, std::vector<Connection>>& getAdjacencyList() const;
    std::vector<int> topologicalSort(const std::unordered_map<int, CompressorStation>& stations) const;
    void displayConnections() const;
    void removeConnectionsWithPipe(int pipeId);
    void removeConnectionsWithStation(int stationId);

private:
    void topologicalSortUtil(int v, std::unordered_map<int, bool>& visited,
        std::vector<int>& stack,
        const std::unordered_map<int, CompressorStation>& stations) const;
};
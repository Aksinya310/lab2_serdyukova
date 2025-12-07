#pragma once
#include "Pipe.h"
#include "CompressorStation.h"
#include "Constants.h" 
#include <unordered_map>
#include <vector>
#include <set>
#include <unordered_set>  
#include <limits>

struct Connection {
    int sourceStationId;
    int targetStationId;
    int pipeId;
    double diameter;
    double capacity;        
    double weight;          
};

class Graph {
private:
    std::unordered_map<int, std::vector<Connection>> adjacencyList;
    std::set<int> usedPipes;

    void topologicalSortUtil(int v, std::unordered_map<int, bool>& visited,
        std::vector<int>& stack,
        const std::unordered_map<int, CompressorStation>& stations) const;

   
    bool bfsForMaxFlow(int source, int sink,
        std::unordered_map<int, int>& parent,
        const std::unordered_map<int, Pipe>& pipes,
        std::unordered_map<int, std::unordered_map<int, double>>& residualGraph) const;

    double findMinCapacityAlongPath(int source, int sink,
        const std::unordered_map<int, int>& parent,
        const std::unordered_map<int, std::unordered_map<int, double>>& residualGraph) const;

    void updateResidualGraph(int source, int sink,
        double flow,
        const std::unordered_map<int, int>& parent,
        std::unordered_map<int, std::unordered_map<int, double>>& residualGraph) const;

public:
    void addConnection(int sourceId, int targetId, int pipeId,
        double diameter, double capacity, double weight);
    bool isPipeUsed(int pipeId) const;
    void markPipeAsUsed(int pipeId);
    const std::unordered_map<int, std::vector<Connection>>& getAdjacencyList() const;
    std::vector<int> topologicalSort(const std::unordered_map<int, CompressorStation>& stations) const;
    void displayConnections() const;
    void removeConnectionsWithPipe(int pipeId);
    void removeConnectionsWithStation(int stationId);
    bool wouldCreateCycle(int sourceId, int targetId) const;
    bool hasPath(int from, int to, std::unordered_set<int>& visited) const;

    
    double calculateMaxFlow(int sourceId, int sinkId,
        const std::unordered_map<int, Pipe>& pipes) const;
    std::vector<int> findShortestPath(int startId, int endId,
        const std::unordered_map<int, Pipe>& pipes) const;
    double getPathLength(const std::vector<int>& path,
        const std::unordered_map<int, Pipe>& pipes) const;
};
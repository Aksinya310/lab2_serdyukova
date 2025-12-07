#include "Graph.h"
#include "Constants.h"
#include <iostream>
#include <stack>
#include <algorithm>
#include <unordered_set> 
#include <queue>
#include <limits>       
#include <set>  



void Graph::addConnection(int sourceId, int targetId, int pipeId,
    double diameter, double capacity, double weight) {
    Connection conn{ sourceId, targetId, pipeId, diameter, capacity, weight };
    adjacencyList[sourceId].push_back(conn);
    usedPipes.insert(pipeId);
}

bool Graph::isPipeUsed(int pipeId) const {
    return usedPipes.find(pipeId) != usedPipes.end();
}

void Graph::markPipeAsUsed(int pipeId) {
    usedPipes.insert(pipeId);
}

const std::unordered_map<int, std::vector<Connection>>& Graph::getAdjacencyList() const {
    return adjacencyList;
}

void Graph::displayConnections() const {
    std::cout << "=== —Œ≈ƒ»Õ≈Õ»ﬂ √¿«Œ“–¿Õ—œŒ–“ÕŒ… —≈“» ===" << std::endl;

    if (adjacencyList.empty()) {
        std::cout << "—ÓÂ‰ËÌÂÌËˇ ÓÚÒÛÚÒÚ‚Û˛Ú" << std::endl;
        return;
    }

    for (const auto& pair : adjacencyList) {
        int stationId = pair.first;
        std::cout << " — " << stationId << " ÒÓÂ‰ËÌÂÌ‡ Ò:" << std::endl;

        for (const auto& conn : pair.second) {
            std::cout << "  ->  — " << conn.targetStationId
                << " (ÚÛ·‡ ID: " << conn.pipeId
                << ", ‰Ë‡ÏÂÚ: " << conn.diameter << " ÏÏ)" << std::endl;
        }
    }
}

std::vector<int> Graph::topologicalSort(const std::unordered_map<int, CompressorStation>& stations) const {
    std::unordered_map<int, bool> visited;
    std::vector<int> stack;

    for (const auto& pair : stations) {
        visited[pair.first] = false;
    }

    for (const auto& pair : stations) {
        if (!visited[pair.first]) {
            topologicalSortUtil(pair.first, visited, stack, stations);
        }
    }

    std::reverse(stack.begin(), stack.end());
    return stack;
}

void Graph::topologicalSortUtil(int v, std::unordered_map<int, bool>& visited,
    std::vector<int>& stack,
    const std::unordered_map<int, CompressorStation>& stations) const {
    visited[v] = true;

    if (adjacencyList.find(v) != adjacencyList.end()) {
        for (const auto& conn : adjacencyList.at(v)) {
            if (!visited[conn.targetStationId]) {
                topologicalSortUtil(conn.targetStationId, visited, stack, stations);
            }
        }
    }

    stack.push_back(v);
}
void Graph::removeConnectionsWithPipe(int pipeId) {
    
    auto it = adjacencyList.begin();
    while (it != adjacencyList.end()) {
        auto& connections = it->second;

        
        connections.erase(
            std::remove_if(connections.begin(), connections.end(),
                [pipeId](const Connection& conn) {
                    return conn.pipeId == pipeId;
                }),
            connections.end()
        );

        
        if (connections.empty()) {
            it = adjacencyList.erase(it);
        }
        else {
            ++it;
        }
    }

    
    usedPipes.erase(pipeId);
}
void Graph::removeConnectionsWithStation(int stationId) {
    
    adjacencyList.erase(stationId);

    
    for (auto& pair : adjacencyList) {
        auto& connections = pair.second;
        connections.erase(
            std::remove_if(connections.begin(), connections.end(),
                [stationId](const Connection& conn) {
                    return conn.targetStationId == stationId;
                }),
            connections.end()
        );
    }
}

bool Graph::wouldCreateCycle(int sourceId, int targetId) const {
    if (sourceId == targetId) return true;

    std::unordered_set<int> visited;
    return hasPath(targetId, sourceId, visited);
}

bool Graph::hasPath(int from, int to, std::unordered_set<int>& visited) const {
    if (from == to) return true;
    if (visited.find(from) != visited.end()) return false;

    visited.insert(from);

    auto it = adjacencyList.find(from);
    if (it != adjacencyList.end()) {
        for (const auto& conn : it->second) {
            if (hasPath(conn.targetStationId, to, visited)) {
                return true;
            }
        }
    }
    return false;
}

// ===== ÕŒ¬€≈ Ã≈“Œƒ€ ƒÀﬂ 4-… À¿¡€ =====

double Graph::calculateMaxFlow(int sourceId, int sinkId,
    const std::unordered_map<int, Pipe>& pipes) const {

    
    std::unordered_map<int, std::unordered_map<int, double>> residualGraph;

    for (const auto& pair : adjacencyList) {
        int u = pair.first;
        for (const auto& conn : pair.second) {
            int v = conn.targetStationId;
            double capacity = conn.capacity;

            
            auto pipeIt = pipes.find(conn.pipeId);
            if (pipeIt != pipes.end() && pipeIt->second.isUnderRepair()) {
                capacity = 0.0;
            }

            residualGraph[u][v] = capacity;
            residualGraph[v][u] = 0.0; 
        }
    }

    double maxFlow = 0.0;
    std::unordered_map<int, int> parent;

    
    while (bfsForMaxFlow(sourceId, sinkId, parent, pipes, residualGraph)) {
        double pathFlow = findMinCapacityAlongPath(sourceId, sinkId, parent, residualGraph);
        updateResidualGraph(sourceId, sinkId, pathFlow, parent, residualGraph);
        maxFlow += pathFlow;
    }

    return maxFlow;
}

bool Graph::bfsForMaxFlow(int source, int sink,
    std::unordered_map<int, int>& parent,
    const std::unordered_map<int, Pipe>& pipes,
    std::unordered_map<int, std::unordered_map<int, double>>& residualGraph) const {

    std::unordered_set<int> visited;
    std::queue<int> q;

    q.push(source);
    visited.insert(source);
    parent[source] = -1;

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        if (residualGraph.find(u) != residualGraph.end()) {
            for (const auto& neighbor : residualGraph.at(u)) {
                int v = neighbor.first;
                double capacity = neighbor.second;

                if (visited.find(v) == visited.end() && capacity > 0) {
                    q.push(v);
                    parent[v] = u;
                    visited.insert(v);

                    if (v == sink) {
                        return true;
                    }
                }
            }
        }
    }

    return false;
}

double Graph::findMinCapacityAlongPath(int source, int sink,
    const std::unordered_map<int, int>& parent,
    const std::unordered_map<int, std::unordered_map<int, double>>& residualGraph) const {

    double minCapacity = std::numeric_limits<double>::max();

    for (int v = sink; v != source; v = parent.at(v)) {
        int u = parent.at(v);
        minCapacity = std::min(minCapacity, residualGraph.at(u).at(v));
    }

    return minCapacity;
}

void Graph::updateResidualGraph(int source, int sink,
    double flow,
    const std::unordered_map<int, int>& parent,
    std::unordered_map<int, std::unordered_map<int, double>>& residualGraph) const {

    for (int v = sink; v != source; v = parent.at(v)) {
        int u = parent.at(v);
        residualGraph[u][v] -= flow;
        residualGraph[v][u] += flow;
    }
}

std::vector<int> Graph::findShortestPath(int startId, int endId,
    const std::unordered_map<int, Pipe>& pipes) const {
    
    std::unordered_map<int, double> distances;
    std::unordered_map<int, int> previous;
    std::set<std::pair<double, int>> pq; 

    for (const auto& pair : adjacencyList) {
        distances[pair.first] = INFINITY;
        for (const auto& conn : pair.second) {
            distances[conn.targetStationId] = INFINITY;
        }
    }

    distances[startId] = 0;
    pq.insert({ 0, startId });

    while (!pq.empty()) {
        int u = pq.begin()->second;
        pq.erase(pq.begin());

        if (u == endId) {
            break;
        }

        if (adjacencyList.find(u) != adjacencyList.end()) {
            for (const auto& conn : adjacencyList.at(u)) {
                int v = conn.targetStationId;
                double weight = conn.weight;

                
                auto pipeIt = pipes.find(conn.pipeId);
                if (pipeIt != pipes.end() && pipeIt->second.isUnderRepair()) {
                    weight = Constants::INFINITY_WEIGHT;
                }

                double alt = distances[u] + weight;
                if (alt < distances[v]) {
                    pq.erase({ distances[v], v });
                    distances[v] = alt;
                    previous[v] = u;
                    pq.insert({ alt, v });
                }
            }
        }
    }

    
    std::vector<int> path;
    if (distances[endId] >= Constants::INFINITY_WEIGHT) {
        return path; 
    }

    for (int at = endId; at != startId; at = previous[at]) {
        path.push_back(at);
    }
    path.push_back(startId);
    std::reverse(path.begin(), path.end());

    return path;
}

double Graph::getPathLength(const std::vector<int>& path,
    const std::unordered_map<int, Pipe>& pipes) const {
    if (path.size() < 2) return 0.0;

    double totalLength = 0.0;

    for (size_t i = 0; i < path.size() - 1; ++i) {
        int u = path[i];
        int v = path[i + 1];

        if (adjacencyList.find(u) != adjacencyList.end()) {
            for (const auto& conn : adjacencyList.at(u)) {
                if (conn.targetStationId == v) {
                    auto pipeIt = pipes.find(conn.pipeId);
                    if (pipeIt != pipes.end() && pipeIt->second.isUnderRepair()) {
                        return Constants::INFINITY_WEIGHT;
                    }
                    totalLength += conn.weight;
                    break;
                }
            }
        }
    }

    return totalLength;
}
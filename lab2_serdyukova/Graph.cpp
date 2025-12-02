#include "Graph.h"
#include <iostream>
#include <stack>
#include <algorithm>

void Graph::addConnection(int sourceId, int targetId, int pipeId, double diameter) {
    Connection conn{ sourceId, targetId, pipeId, diameter };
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
    std::cout << "=== ÑÎÅÄÈÍÅÍÈß ÃÀÇÎÒÐÀÍÑÏÎÐÒÍÎÉ ÑÅÒÈ ===" << std::endl;

    if (adjacencyList.empty()) {
        std::cout << "Ñîåäèíåíèÿ îòñóòñòâóþò" << std::endl;
        return;
    }

    for (const auto& pair : adjacencyList) {
        int stationId = pair.first;
        std::cout << "ÊÑ " << stationId << " ñîåäèíåíà ñ:" << std::endl;

        for (const auto& conn : pair.second) {
            std::cout << "  -> ÊÑ " << conn.targetStationId
                << " (òðóáà ID: " << conn.pipeId
                << ", äèàìåòð: " << conn.diameter << " ìì)" << std::endl;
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

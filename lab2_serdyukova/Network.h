#pragma once
#include "Pipe.h"
#include "CompressorStation.h"
#include "Graph.h"
#include "Constants.h"
#include <vector>
#include <unordered_map>
#include <functional>

class Network {
private:
    std::unordered_map<int, Pipe> pipes;
    std::unordered_map<int, CompressorStation> stations;
    Graph graph; 

public:
    void addPipe();
    void addCompressorStation();
    void displayAll() const;
    void displayPipes() const;
    void displayStations() const;
    void editPipe();
    void editStation();
    void batchEditPipes();
    void searchPipes();
    void searchStations();
    void deletePipe();
    void deleteStation();
    void saveToFile();
    void loadFromFile();
    void connectStations();
    void displayConnections() const;
    void performTopologicalSort() const;

    // Новые
    void calculateMaxFlow();
    void findShortestPath();

    std::vector<int> findAvailablePipesByDiameter(double diameter) const;

private:
    template<typename T>
    T getCorrectNumber(T min, T max);
    void clearInput();
    std::vector<int> findPipesByName(const std::string& name);
    std::vector<int> findPipesByRepairStatus(bool underRepair);
    std::vector<int> findStationsByName(const std::string& name);
    std::vector<int> findStationsByUnusedPercentage(double minPercentage, double maxPercentage);

    //Новое 
    double getProductivityByDiameter(double diameter) const;
};
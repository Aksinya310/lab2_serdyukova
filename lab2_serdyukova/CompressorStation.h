#pragma once
#include <string>

class CompressorStation {
private:
    static int nextId;
    int id;
    std::string name;
    int workshopCount;
    int workingWorkshops;
    double efficiency;

public:
    CompressorStation();
    CompressorStation(const std::string& name, int workshopCount, int workingWorkshops, double efficiency);

    int getId() const;
    std::string getName() const;
    int getWorkshopCount() const;
    int getWorkingWorkshops() const;
    double getEfficiency() const;
    double getUnusedPercentage() const;

    void setName(const std::string& name);
    void setWorkshopCount(int count);
    void setWorkingWorkshops(int count);
    void setEfficiency(double efficiency);

    void display() const;
    void edit();
};
#include "CompressorStation.h"
#include <iostream>

int CompressorStation::nextId = 1;

CompressorStation::CompressorStation()
    : id(0), name(""), workshopCount(0), workingWorkshops(0), efficiency(0) {
}

CompressorStation::CompressorStation(const std::string& name, int workshopCount, int workingWorkshops, double efficiency)
    : id(nextId++), name(name), workshopCount(workshopCount), workingWorkshops(workingWorkshops), efficiency(efficiency) {
}

int CompressorStation::getId() const {
    return id;
}

std::string CompressorStation::getName() const {
    return name;
}

int CompressorStation::getWorkshopCount() const {
    return workshopCount;
}

int CompressorStation::getWorkingWorkshops() const {
    return workingWorkshops;
}

double CompressorStation::getEfficiency() const {
    return efficiency;
}

double CompressorStation::getUnusedPercentage() const {
    if (workshopCount == 0) return 0;
    return ((workshopCount - workingWorkshops) * 100.0) / workshopCount;
}

void CompressorStation::setName(const std::string& name) {
    this->name = name;
}

void CompressorStation::setWorkshopCount(int count) {
    this->workshopCount = count;
}

void CompressorStation::setWorkingWorkshops(int count) {
    this->workingWorkshops = count;
}

void CompressorStation::setEfficiency(double efficiency) {
    this->efficiency = efficiency;
}

void CompressorStation::display() const {
    std::cout << "КС ID: " << id << std::endl;
    std::cout << "Название: " << name << std::endl;
    std::cout << "Количество цехов: " << workshopCount << std::endl;
    std::cout << "Цехов в работе: " << workingWorkshops << std::endl;
    std::cout << "Эффективность: " << efficiency << std::endl;
    std::cout << "Процент незадействованных цехов: " << getUnusedPercentage() << "%" << std::endl;
}

void CompressorStation::edit() {
    std::cout << "Редактирование КС ID: " << id << std::endl;
    std::cout << "Введите количество цехов в работе: ";
    std::cin >> workingWorkshops;
    std::cout << "Введите эффективность (0-1): ";
    std::cin >> efficiency;
}
#include "Pipe.h"
#include <iostream>


int Pipe::nextId = 1;

Pipe::Pipe() : id(0), name(""), length(0), diameter(0), underRepair(false) {}

Pipe::Pipe(const std::string& name, double length, double diameter)
    : id(nextId++), name(name), length(length), diameter(diameter), underRepair(false) {
}

int Pipe::getId() const {
    return id;
}

std::string Pipe::getName() const {
    return name;
}

double Pipe::getLength() const {
    return length;
}

double Pipe::getDiameter() const {
    return diameter;
}

bool Pipe::isUnderRepair() const {
    return underRepair;
}

void Pipe::setName(const std::string& name) {
    this->name = name;
}

void Pipe::setLength(double length) {
    this->length = length;
}

void Pipe::setDiameter(double diameter) {
    this->diameter = diameter;
}

void Pipe::setUnderRepair(bool underRepair) {
    this->underRepair = underRepair;
}

void Pipe::display() const {
    std::cout << "Труба ID: " << id << std::endl;
    std::cout << "Название: " << name << std::endl;
    std::cout << "Длина: " << length << std::endl;
    std::cout << "Диаметр: " << diameter << std::endl;
    std::cout << "В ремонте: " << (underRepair ? "Да" : "Нет") << std::endl;
}

void Pipe::edit() {
    std::cout << "Редактирование трубы ID: " << id << std::endl;
    std::cout << "Введите признак 'в ремонте' (0 - нет, 1 - да): ";
    int repair;
    std::cin >> repair;
    underRepair = (repair == 1);
}

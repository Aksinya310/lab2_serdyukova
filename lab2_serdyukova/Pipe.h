#pragma once
#include <string>

class Pipe {
private:
    static int nextId;
    int id;
    std::string name;
    double length;
    double diameter;
    bool underRepair;

public:
    Pipe();
    Pipe(const std::string& name, double length, double diameter);

    int getId() const;
    std::string getName() const;
    double getLength() const;
    double getDiameter() const;
    bool isUnderRepair() const;

    void setName(const std::string& name);
    void setLength(double length);
    void setDiameter(double diameter);
    void setUnderRepair(bool underRepair);

    void display() const;
    void edit();

};
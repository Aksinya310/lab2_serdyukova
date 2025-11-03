#pragma once
#include <string>
#include <fstream>
#include <chrono>
#include <iomanip>

class Logger {
private:
    std::ofstream logFile;

public:
    Logger();
    ~Logger();
    void log(const std::string& action);
};
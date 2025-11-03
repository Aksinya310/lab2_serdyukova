#include "Logger.h"
#include <iostream>

Logger::Logger() {
    logFile.open("log.txt", std::ios::app);
    if (logFile.is_open()) {
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);

        char timeStr[26];
        ctime_s(timeStr, sizeof(timeStr), &time);
        logFile << "=== Сессия начата: " << timeStr;
    }
}

Logger::~Logger() {
    if (logFile.is_open()) {
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);

        char timeStr[26];
        ctime_s(timeStr, sizeof(timeStr), &time);
        logFile << "=== Сессия завершена: " << timeStr << std::endl;
        logFile.close();
    }
}

void Logger::log(const std::string& action) {
    if (logFile.is_open()) {
        auto now = std::chrono::system_clock::now();
        auto time = std::chrono::system_clock::to_time_t(now);

        struct tm timeinfo;
        localtime_s(&timeinfo, &time);

        logFile << std::put_time(&timeinfo, "%Y-%m-%d %H:%M:%S") << " - " << action << std::endl;
    }
}
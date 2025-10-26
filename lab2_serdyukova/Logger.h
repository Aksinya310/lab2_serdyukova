#pragma once
#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <iomanip>

using namespace std;

class Logger {
private:
    ofstream logfile;

public:
    Logger() {
        logfile.open("actions.log", ios::app);
    }

    ~Logger() {
        if (logfile.is_open()) {
            logfile.close();
        }
    }

    void log(const string& action) {
        if (logfile.is_open()) {
            // Получаем текущее время
            auto now = chrono::system_clock::now();
            auto time_t = chrono::system_clock::to_time_t(now);
            tm timeinfo;
            localtime_s(&timeinfo, &time_t);

            // Форматируем время: ДД.ММ.ГГГГ ЧЧ:ММ
            logfile << "[";
            logfile << setw(2) << setfill('0') << timeinfo.tm_mday << ".";  // День
            logfile << setw(2) << setfill('0') << (timeinfo.tm_mon + 1) << ".";  // Месяц
            logfile << (timeinfo.tm_year + 1900) << " ";  // Год
            logfile << setw(2) << setfill('0') << timeinfo.tm_hour << ":";  // Часы
            logfile << setw(2) << setfill('0') << timeinfo.tm_min;  // Минуты
            logfile << "] " << action << endl;
        }
    }
};

// Глобальный логгер
extern Logger logger;
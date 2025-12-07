#pragma once
#include <unordered_map>

namespace Constants {
    const std::unordered_map<double, double> PIPE_PRODUCTIVITY = {
        {530, 5.0},   // среднее 4-6
        {720, 12.0},  // среднее 11-13
        {1020, 30.0}, // среднее 25-35
        {1220, 55.0}, // среднее 50-60
        {1420, 95.0}  // среднее 90-100
    };

    constexpr double INFINITY_WEIGHT = 1e9;
}
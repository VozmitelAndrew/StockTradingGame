#pragma once

#include <chrono>
#include <string>
#include <unordered_map>
#include <map>
#include <nlohmann/json.hpp>
#include <iostream>
#include "shared/Candle.h"

class DataParser {
public:
    DataParser() = default;
    DataParser(const std::string& jsonString);
public:
    void ParseJSON(const std::string jsonString);


//    using TimePoint = std::chrono::system_clock::time_point;
//    struct Candle {
//        TimePoint timestamp;
//        double open;
//        double high;
//        double low;
//        double close;
//    };

    std::vector<Candle> candles;
};


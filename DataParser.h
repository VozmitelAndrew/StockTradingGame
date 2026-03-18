#pragma once

#include <chrono>
#include <string>
#include <unordered_map>
#include <map>
#include <nlohmann/json.hpp>
#include <iostream>

class DataParser {
public:
    DataParser() = default;
    DataParser(const std::string& jsonString);
private:
    void ParseJSON(const std::string jsonString);

    using TimePoint = std::chrono::system_clock::time_point;
//    struct TimePointHash {
//        std::size_t operator()(const TimePoint& tp) const noexcept {
//            return std::hash<long long>{}(
//                    tp.time_since_epoch().count()
//            );
//        }
//    };
public:
    struct TradingValues{
        double open;
        double close;
        double high;
        double low;
    };

    std::map<TimePoint, TradingValues> spots;
};


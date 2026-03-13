#pragma once

#include <chrono>
#include <string>
#include <unordered_map>

#include <nlohmann/json.hpp>


class DataParser {
public:
    DataParser() = default;
    DataParser(const std::string& csv);
private:
    void ParseCSV(const std::string csv);

    using TimePoint = std::chrono::system_clock::time_point;
    struct TimePointHash {
        std::size_t operator()(const TimePoint& tp) const noexcept {
            return std::hash<long long>{}(
                    tp.time_since_epoch().count()
            );
        }
    };
public:
    struct TradingValues{
        double open;
        double close;
        double high;
        double low;
    };

    std::unordered_map<TimePoint, TradingValues, TimePointHash> spots;
};


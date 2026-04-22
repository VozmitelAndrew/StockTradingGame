#pragma once

#include <chrono>
#include <string>
#include <vector>

struct Candle {
    std::chrono::system_clock::time_point timestamp;
    double open;
    double high;
    double low;
    double close;
};

struct CandlesResponse {
    std::string symbol;
    std::string startDate;
    std::string endDate;
    std::string source;
    std::vector<Candle> candles;
};

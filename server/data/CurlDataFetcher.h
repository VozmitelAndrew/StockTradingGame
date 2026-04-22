#pragma once

#include "shared/data/Candle.h"

#include <chrono>
#include <string>

class CurlDataFetcher {
public:
    std::vector<Candle> FetchCandles(const std::string& symbol,
                            const std::chrono::system_clock::time_point& startDate,
                            const std::chrono::system_clock::time_point& endDate) const;
};

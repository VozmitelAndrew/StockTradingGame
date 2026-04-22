#pragma once

#include "shared/data/Candle.h"

#include <string>

class ClientController {
public:
    explicit ClientController(std::string serverUrl = "http://127.0.0.1:8080");

    CandlesResponse GetCandles(const std::string& symbol, const std::string& startDate, const std::string& endDate);

private:
    std::string serverUrl;

    static std::string UrlEncode(const std::string& value);
};

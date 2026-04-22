#pragma once

#include <chrono>
#include <string>
#include <unordered_map>
#include <map>
#include "cmake-build-debug-mingw/_deps/json-src/include/nlohmann/json.hpp"
#include <iostream>
#include "../../shared/data/Candle.h"

class DataParser {
public:
    DataParser() = default;
    DataParser(const std::string& jsonString);
public:
    void ParseJSON(const std::string jsonString);

    std::vector<Candle> candles;
};


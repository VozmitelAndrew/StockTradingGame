#include <iostream>
#include "CandleJSONSerializer.h"

#include "cmake-build-debug-mingw/_deps/json-src/include/nlohmann/json.hpp"


namespace {
    long long ToUnixSeconds(const std::chrono::system_clock::time_point &tp) {
        return std::chrono::duration_cast<std::chrono::seconds>(tp.time_since_epoch()).count();
    }
}

std::string SerializeCandlesResponse(const CandlesResponse& response) {
    nlohmann::json payload = {
            {"symbol", response.symbol},
            {"startDate", response.startDate},
            {"endDate", response.endDate},
            {"source", response.source},
            {"candles", nlohmann::json::array()}
    };

    for (const Candle& candle : response.candles) {
        payload["candles"].push_back({
            {"timestamp", ToUnixSeconds(candle.timestamp)},
            {"open", candle.open},
            {"high", candle.high},
            {"low", candle.low},
            {"close", candle.close}
        });
    }

    return payload.dump();
}

CandlesResponse ParseCandlesResponse(const std::string& jsonString) {
    const nlohmann::json payload = nlohmann::json::parse(jsonString);

    CandlesResponse response;
    response.symbol = payload.at("symbol").get<std::string>();
    response.startDate = payload.at("startDate").get<std::string>();
    response.endDate = payload.at("endDate").get<std::string>();
    response.source = payload.at("source").get<std::string>();

    for (const auto& item : payload.at("candles")) {
        response.candles.push_back(Candle{
                .timestamp = std::chrono::system_clock::time_point(std::chrono::seconds(item.at("timestamp").get<long long>())),
                .open = item.at("open").get<double>(),
                .high = item.at("high").get<double>(),
                .low = item.at("low").get<double>(),
                .close = item.at("close").get<double>()
        });
    }
    std::cout<<"Correct Serialization"<<std::endl;

    return response;
}

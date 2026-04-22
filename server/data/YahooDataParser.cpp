#include "YahooDataParser.h"


DataParser::DataParser(const std::string& json){
    ParseJSON(json);
}

void DataParser::ParseJSON(const std::string jsonString) {
    auto jData = nlohmann::json::parse(jsonString);

    if (!jData.contains("chart") || !jData["chart"].contains("result") || jData["chart"]["result"].empty()) {
        std::cerr << "Нет данных в поле chart.result" << std::endl;
        return;
    }

    const auto &result = jData["chart"]["result"][0];

    const auto &timestamps = result["timestamp"];


    const auto &quote = result["indicators"]["quote"][0];
    const auto &opens = quote["open"];
    const auto &highs = quote["high"];
    const auto &lows = quote["low"];
    const auto &closes = quote["close"];

    candles.clear();

    for (size_t i = 0; i < timestamps.size(); ++i) {
        if (timestamps[i].is_null() || opens[i].is_null() || highs[i].is_null() ||
            lows[i].is_null() || closes[i].is_null()) {
            continue;
        }


        time_t ts = timestamps[i].get<time_t>();
        auto timepoint = std::chrono::system_clock::from_time_t(ts);


        Candle values;
        values.timestamp = timepoint;
        values.open = opens[i].get<double>();
        values.high = highs[i].get<double>();
        values.low = lows[i].get<double>();
        values.close = closes[i].get<double>();


        candles.emplace_back(values);
    }
}
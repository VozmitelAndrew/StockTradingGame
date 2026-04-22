#include "CandlesService.h"



CandlesService::CandlesService(PostgresCandlesRepository& repository, CurlDataFetcher& dataFetcher)
        : _repository(repository),
          _dataFetcher(dataFetcher) {}

CandlesResponse CandlesService::GetCandles(const std::string& symbol,
                                      const std::chrono::system_clock::time_point& startDate,
                                      const std::chrono::system_clock::time_point& endDate) const {
    std::vector<Candle> candles = _repository.FindCandles(symbol, startDate, endDate);
    std::string source = "database";

    if (candles.empty()) {
        candles = _dataFetcher.FetchCandles(symbol, startDate, endDate);
        _repository.SaveCandles(symbol, candles);
        source = "yahoo";
    }

    return CandlesResponse{
            .symbol = symbol,
            .startDate = std::format("{:%F}", startDate),
            .endDate = std::format("{:%F}", endDate),
            .source = source,
            .candles = std::move(candles)
    };
}
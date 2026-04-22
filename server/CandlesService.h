#pragma once
#include "data/CurlDataFetcher.h"
#include "PostgresCandlesRepository.h"
#include "shared/data/Candle.h"


class CandlesService {
public:
    CandlesService(PostgresCandlesRepository& repository, CurlDataFetcher& dataFetcher);

    CandlesResponse GetCandles(const std::string& symbol,
                            const std::chrono::system_clock::time_point& startDate,
                            const std::chrono::system_clock::time_point& endDate) const;

private:
    PostgresCandlesRepository& _repository;
    CurlDataFetcher& _dataFetcher;
};

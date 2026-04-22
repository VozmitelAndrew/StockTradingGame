#pragma once

#include "shared/Candle.h"

#include <chrono>
#include <string>

#include <libpq-fe.h>

class PostgresCandlesRepository {
public:
    explicit PostgresCandlesRepository(std::string connectionString);
    ~PostgresCandlesRepository();

    //типа синглтона
    PostgresCandlesRepository(const PostgresCandlesRepository&) = delete;
    PostgresCandlesRepository& operator=(const PostgresCandlesRepository&) = delete;

    void EnsureSchema() const;
    std::vector<Candle> FindCandles(const std::string& symbol,
                           const std::chrono::system_clock::time_point& startDate,
                           const std::chrono::system_clock::time_point& endDate) const;

    void SaveCandles(const std::string& symbol, const std::vector<Candle>& candles) const;

private:
    std::string connectionString_;
    PGconn* connection_;

    void AssertConnection() const;
};


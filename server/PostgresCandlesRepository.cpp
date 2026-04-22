#include "server/PostgresCandlesRepository.h"

#include <libpq-fe.h>

#include <array>
#include <stdexcept>

namespace {
    class PgResult {
    public:
        explicit PgResult(PGresult* result) : result_(result) {}
        ~PgResult() {
            if (result_ != nullptr) {
                PQclear(result_);
            }
        }

        PGresult* get() const {
            return result_;
        }

    private:
        PGresult* result_;
    };

    long long ToUnixSeconds(const std::chrono::system_clock::time_point& tp) {
        return std::chrono::duration_cast<std::chrono::seconds>(tp.time_since_epoch()).count();
    }

    std::chrono::system_clock::time_point FromUnixSeconds(long long seconds) {
        return std::chrono::system_clock::time_point(std::chrono::seconds(seconds));
    }


    void EnsureCommandSucceeded(PGconn* connection, const PgResult& result) {
        const ExecStatusType status = PQresultStatus(result.get());
        if (status != PGRES_COMMAND_OK && status != PGRES_TUPLES_OK) {
            throw std::runtime_error(PQerrorMessage(connection));
        }
    }
}


PostgresCandlesRepository::PostgresCandlesRepository(std::string connectionString, bool resetOnStart)
        : connectionString_(std::move(connectionString)),
          connection_(PQconnectdb(connectionString_.c_str())) {
    if (resetOnStart) {
        ResetTable();
    }
    AssertConnection();
    EnsureSchema();
}

PostgresCandlesRepository::~PostgresCandlesRepository() {
    if (connection_ != nullptr) {
        PQfinish(connection_);
    }
}

void PostgresCandlesRepository::AssertConnection() const {
    if (connection_ == nullptr || PQstatus(connection_) != CONNECTION_OK) {
        throw std::runtime_error(connection_ == nullptr ? "Failed to initialize PostgreSQL connection"
                                                        : PQerrorMessage(connection_));
    }
}

void PostgresCandlesRepository::EnsureSchema() const {
    const char* sql = R"(
        CREATE TABLE IF NOT EXISTS candles (
            symbol TEXT NOT NULL,
            ts TIMESTAMPTZ NOT NULL,
            open DOUBLE PRECISION NOT NULL,
            high DOUBLE PRECISION NOT NULL,
            low DOUBLE PRECISION NOT NULL,
            close DOUBLE PRECISION NOT NULL,
            PRIMARY KEY(symbol, ts)
        )
    )";

    PgResult result(PQexec(connection_, sql));
    EnsureCommandSucceeded(connection_, result);
}

std::vector<Candle> PostgresCandlesRepository::FindCandles(const std::string& symbol,
                                                const std::chrono::system_clock::time_point& startDate,
                                                const std::chrono::system_clock::time_point& endDate) const {
    const std::string start = std::to_string(ToUnixSeconds(startDate));
    const std::string end = std::to_string(ToUnixSeconds(endDate));
    const std::array<const char*, 3> params = {symbol.c_str(), start.c_str(), end.c_str()};

    const char* sql = R"(
        SELECT EXTRACT(EPOCH FROM ts)::bigint, open, high, low, close
        FROM candles
        WHERE symbol = $1
          AND ts BETWEEN TO_TIMESTAMP($2::bigint) AND TO_TIMESTAMP($3::bigint)
        ORDER BY ts ASC
    )";

    PgResult result(PQexecParams(connection_, sql, static_cast<int>(params.size()), nullptr, params.data(), nullptr, nullptr, 0));
    EnsureCommandSucceeded(connection_, result);

    std::vector<Candle> candles;
    const int rows = PQntuples(result.get());
    candles.reserve(rows);
    for (int row = 0; row < rows; ++row) {
        candles.push_back(Candle{
                .timestamp = FromUnixSeconds(std::stoll(PQgetvalue(result.get(), row, 0))),
                .open = std::stod(PQgetvalue(result.get(), row, 1)),
                .high = std::stod(PQgetvalue(result.get(), row, 2)),
                .low = std::stod(PQgetvalue(result.get(), row, 3)),
                .close = std::stod(PQgetvalue(result.get(), row, 4))
        });
    }

    return candles;
}

void PostgresCandlesRepository::SaveCandles(const std::string& symbol, const std::vector<Candle>& candles) const {
    const char* sql = R"(
        INSERT INTO candles(symbol, ts, open, high, low, close)
        VALUES ($1, TO_TIMESTAMP($2::bigint), $3::double precision, $4::double precision, $5::double precision, $6::double precision)
        ON CONFLICT(symbol, ts)
        DO UPDATE SET
            open = EXCLUDED.open,
            high = EXCLUDED.high,
            low = EXCLUDED.low,
            close = EXCLUDED.close
    )";

    for (const Candle& candle : candles) {
        const std::string timestamp = std::to_string(ToUnixSeconds(candle.timestamp));
        const std::string open = std::to_string(candle.open);
        const std::string high = std::to_string(candle.high);
        const std::string low = std::to_string(candle.low);
        const std::string close = std::to_string(candle.close);
        const std::array<const char*, 6> params = {
                symbol.c_str(),
                timestamp.c_str(),
                open.c_str(),
                high.c_str(),
                low.c_str(),
                close.c_str()
        };

        PgResult result(PQexecParams(connection_, sql, static_cast<int>(params.size()), nullptr, params.data(), nullptr, nullptr, 0));
        EnsureCommandSucceeded(connection_, result);
    }
}

void PostgresCandlesRepository::ResetTable() const {
    const char* sql = "TRUNCATE TABLE candles";
    PgResult result(PQexec(connection_, sql));
    EnsureCommandSucceeded(connection_, result);
}
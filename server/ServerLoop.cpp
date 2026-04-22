#include "ServerLoop.h"

#include "CandlesService.h"

#include "../shared/CandleSerializer.h"

#if defined(__MINGW32__) || defined(__MINGW64__)
#undef CPPHTTPLIB_USE_NON_BLOCKING_GETADDRINFO
#endif

#include <httplib.h>

#include <cstdlib>
#include <iostream>
#include <stdexcept>


namespace {
    std::optional<std::chrono::system_clock::time_point> ParseDate(const std::string &value) {
        std::chrono::system_clock::time_point result;
        std::istringstream stream(value);
        stream >> std::chrono::parse("%F", result);
        if (stream.fail()) {
            return std::nullopt;
        }
        return result;
    }
}

void ServerLoop::Run() {
    try {
        const std::string connectionString = "postgresql://postgres:1@localhost:5432/stock_trading_game";
        const int port = 8080;

        PostgresCandlesRepository repository(connectionString);
        repository.EnsureSchema();

        CurlDataFetcher curlDataFetcher;
        CandlesService candlesService(repository, curlDataFetcher);

        httplib::Server server;

        server.Get("/api/candles", [&candlesService](const httplib::Request& request, httplib::Response& response) {
            try {
                std::cout << "API CALL!"<< std::endl;

                if (!request.has_param("symbol") || !request.has_param("start") || !request.has_param("end")) {
                    response.status = 400;
                    response.set_content(R"({"error":"Missing required query parameters: symbol, start, end"})", "application/json");
                    return;
                }

                const std::string symbol = request.get_param_value("symbol");
                const auto startDate = ParseDate(request.get_param_value("start"));
                const auto endDate = ParseDate(request.get_param_value("end"));
                if (!startDate.has_value() || !endDate.has_value()) {
                    response.status = 400;
                    response.set_content(R"({"error":"Dates must use YYYY-MM-DD format"})", "application/json");
                    return;
                }

                std::cout << "RESPONSE"<< std::endl;
                const CandlesResponse payload = candlesService.GetCandles(symbol, *startDate, *endDate);
                std::cout << "RESPONSE"<< std::endl;
                response.set_content(SerializeCandlesResponse(payload), "application/json");
            } catch (const std::exception& exception) {
                std::cout << "ERROR"<< std::endl;
                response.status = 500;
                response.set_content(std::string("{\"error\":\"") + exception.what() + "\"}", "application/json");
            }
        });

        std::cout << "StockTrading server listening on http://localhost:" << port << std::endl;
        server.listen("0.0.0.0", port);
    } catch (const std::exception& exception) {
        throw exception;
    }
}
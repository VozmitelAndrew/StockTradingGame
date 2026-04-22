#include <catch2/catch_all.hpp>

#include <thread>
#include <chrono>

#include "server/ServerLoop.h"

TEST_CASE("Server check for GET /api/candles returning 400 on missing params", "[server]") {
    ServerLoop server;

    std::thread serverThread([&]() {
        server.Run();
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    httplib::Client client("http://localhost:8080");

    std::this_thread::sleep_for(std::chrono::milliseconds(300));

    auto res = client.Get("/api/candles");

    REQUIRE(res != nullptr);
    REQUIRE(res->status == 400);

    server.Stop();
    serverThread.join();
}

TEST_CASE("Server check for GET /api/candles invalid date format", "[server]") {
    ServerLoop server;

    std::thread serverThread([&]() {
        server.Run();
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    httplib::Client client("http://localhost:8080");

    std::this_thread::sleep_for(std::chrono::milliseconds(300));

    auto res = client.Get("/api/candles?symbol=AAPL&start=bad&end=bad");

    REQUIRE(res != nullptr);
    REQUIRE(res->status == 400);

    server.Stop();
    serverThread.join();
}

TEST_CASE("Server check for GET /api/candles success", "[server]") {
    ServerLoop server;

    std::thread serverThread([&]() {
        server.Run();
    });

    std::this_thread::sleep_for(std::chrono::milliseconds(500));

    httplib::Client client("http://localhost:8080");

    std::this_thread::sleep_for(std::chrono::milliseconds(300));

    auto res = client.Get("/api/candles?symbol=AAPL&start=2023-01-01&end=2023-01-10");

    REQUIRE(res != nullptr);
    REQUIRE(res->status == 200);

    REQUIRE(res->get_header_value("Content-Type") == "application/json");
    REQUIRE_FALSE(res->body.empty());

    server.Stop();
    serverThread.join();
}
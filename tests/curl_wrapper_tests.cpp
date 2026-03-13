#include <catch2/catch_all.hpp>
#include "CurlWrapper.h"
#include <chrono>
#include <iostream>
#include <thread>

TEST_CASE("CurlWrapper::GenerateURL generates correct URL", "[url]") {
    using namespace std::chrono;
    CurlWrapper wrapper;

    auto now = system_clock::now();
    auto later = now + hours(24);

    std::string url = wrapper.GenerateURL("AAPL", now, later, "1d");

    CHECK(url.find("https://query1.finance.yahoo.com/v8/finance/chart/AAPL?period1=") == 0);
    CHECK(url.find("&interval=1d&events=history") != std::string::npos);
    std::cout << url << std::endl;
}

TEST_CASE("CurlWrapper::MakeRequest performs HTTP request", "[network]") {
    CurlWrapper wrapper;

    std::string testUrl = "http://httpbin.org/get";
    CURLcode res = wrapper.MakeRequest(testUrl);

    REQUIRE(res == CURLE_OK);
    std::cout << wrapper.GetResponse() << std::endl;
}

TEST_CASE("Download CSV from Yahoo Finance", "[network][yahoo]") {
    std::this_thread::sleep_for(std::chrono::seconds(2));
    CurlWrapper wrapper;

    std::chrono::sys_days start = std::chrono::December / 30 / 2022;
    std::chrono::sys_days end   = std::chrono::December / 31 / 2022;

    std::string url = wrapper.GenerateURL("^GSPC", start, end, "1d");
    std::cout << "Request URL: " << url << std::endl;

    wrapper.MakeRequest(url);

    std::string response = wrapper.GetResponse();
    REQUIRE_FALSE(response.empty());

    if (response.find("Too Many Requests") != std::string::npos) {
        std::cout << "Rate limit hit – skipping further checks." << std::endl;
        SKIP("Yahoo Finance rate limit");
        return;
    }

    CHECK(response[0] == '{'); // starts with JSON object
    CHECK(response.find("\"chart\"") != std::string::npos);
    CHECK(response.find("\"timestamp\"") != std::string::npos);

    std::cout << "First lines of response:\n" << response.substr(0, 300) << std::endl;
}
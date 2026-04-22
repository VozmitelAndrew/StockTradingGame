#pragma once
#include <chrono>
#include <string>

#include "curl/curl.h"

class CurlWrapper {
public:
    CurlWrapper();
    ~CurlWrapper();
    CURLcode MakeRequest(const std::string &url);
    std::string GenerateURL(const std::string &symbols, const std::chrono::system_clock::time_point &date1,
                            const std::chrono::system_clock::time_point &date2, const std::string &interval);

    std::string GetResponse() const;
    long GetStatusCode() const;
private:
    CURL* curl;
    std::string response;
    long statusCode = 0;
};


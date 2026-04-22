#include "ClientController.h"

#include "shared/net/CurlWrapper.h"
#include "shared/data/CandleJSONSerializer.h"

#include <curl/curl.h>
#include <stdexcept>

ClientController::ClientController(std::string serverUrl)
        : serverUrl(std::move(serverUrl)) {}

CandlesResponse ClientController::GetCandles(const std::string& symbol, const std::string& startDate, const std::string& endDate) {
    CurlWrapper curlWrapper;
    const std::string url = serverUrl + "/api/candles?symbol=" + UrlEncode(symbol) +
                            "&start=" + UrlEncode(startDate) +
                            "&end=" + UrlEncode(endDate);
    curlWrapper.MakeRequest(url);
    if (curlWrapper.GetStatusCode() != 200) {
        throw std::runtime_error("Error in connecting to server with code: " + std::to_string(curlWrapper.GetStatusCode()));
    }

    return ParseCandlesResponse(curlWrapper.GetResponse());
}

std::string ClientController::UrlEncode(const std::string& value) {
    CURL* curl = curl_easy_init();
    if (curl == nullptr) {
        throw std::runtime_error("Error in CURL for URL encoding");
    }

    char* encoded = curl_easy_escape(curl, value.c_str(), static_cast<int>(value.size()));
    if (encoded == nullptr) {
        curl_easy_cleanup(curl);
        throw std::runtime_error("Failed to code URL");
    }

    std::string result(encoded);
    curl_free(encoded);
    curl_easy_cleanup(curl);
    return result;
}

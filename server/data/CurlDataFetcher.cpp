#include "CurlDataFetcher.h"

#include "shared/net/CurlWrapper.h"
#include "shared/data/Candle.h"
#include "shared/data/CandleJSONSerializer.h"
#include "YahooDataParser.h"
#include "iostream"


std::vector<Candle> CurlDataFetcher::FetchCandles(const std::string& symbol,
                                            const std::chrono::system_clock::time_point& startDate,
                                            const std::chrono::system_clock::time_point& endDate) const {
    CurlWrapper curlWrapper;
    const std::string url = curlWrapper.GenerateURL(symbol, startDate, endDate, "1d");
    curlWrapper.MakeRequest(url);
    if (curlWrapper.GetStatusCode() != 200) {
        throw std::runtime_error("Error in candles parsing with code" + std::to_string(curlWrapper.GetStatusCode()));
    }

    std::cout<<"Request from DATA fetcher correct"<<std::endl;

    DataParser parser;
    parser.ParseJSON(curlWrapper.GetResponse());

    return parser.candles;
}

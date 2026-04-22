#include "CurlDataFetcher.h"

#include "CurlWrapper.h"
#include "DataParser.h"
#include "shared/Candle.h"


std::vector<Candle> CurlDataFetcher::FetchCandles(const std::string& symbol,
                                            const std::chrono::system_clock::time_point& startDate,
                                            const std::chrono::system_clock::time_point& endDate) const {
    CurlWrapper curlWrapper;
    const std::string url = curlWrapper.GenerateURL(symbol, startDate, endDate, "1d");
    curlWrapper.MakeRequest(url);
    if (curlWrapper.GetStatusCode() != 200) {
        throw std::runtime_error("Error in candles parsing with code" + std::to_string(curlWrapper.GetStatusCode()));
    }

    DataParser parser(curlWrapper.GetResponse());
    return parser.candles;
}

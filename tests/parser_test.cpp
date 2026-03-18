#include <catch2/catch_all.hpp>
#include "DataParser.h"

TEST_CASE("Testing JSON Parsing on a known case", "[parser]") {
    std::string jsonData = R"({
        "chart": {
            "result": [{
                "timestamp": [1672410600],
                "indicators": {
                    "quote": [{
                        "open": [3829.06005859375],
                        "high": [3839.85009765625],
                        "low": [3800.340087890625],
                        "close": [3839.5]
                    }]
                }
            }]
        }
    })";


    auto result = DataParser(jsonData).spots;

    REQUIRE(result.size() == 1);

    auto it = result.begin();
    REQUIRE(it->second.open == 3829.06005859375);
    REQUIRE(it->second.high == 3839.85009765625);
    REQUIRE(it->second.low == 3800.340087890625);
    REQUIRE(it->second.close == 3839.5);
    std::cout << "all data parsed successful" << std::endl;
    std::cout << it->first.time_since_epoch().count() << std::endl;
}
#pragma once

#include "shared/Candle.h"
#include <string>

std::string SerializeCandlesResponse(const CandlesResponse& response);
CandlesResponse ParseCandlesResponse(const std::string& jsonString);

#pragma once

#include <string>
#include <chrono>
#include "LiquidityProvider.h"

namespace mocklpm
{
	struct MarketSnapshot
	{
		std::string symbol{};

		double bestBid{};
		double bestAsk{};

		double bestBidVolume{};
		double bestAskVolume{};

		LiquidityProvider bestBidProvider{};
		LiquidityProvider bestAskProvider{};

		std::chrono::utc_clock::time_point timestamp{};
	};
}
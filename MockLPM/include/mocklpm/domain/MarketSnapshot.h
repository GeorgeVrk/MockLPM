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

		LiquidityProvider bestBidProvider{};
		LiquidityProvider bestAskProvider{};

		std::chrono::utc_clock::time_point timestamp{};
	};
}
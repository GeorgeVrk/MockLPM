#pragma once

#include <string>
#include <chrono>

namespace mocklpm
{
	struct MarketSnapshot
	{
		std::string symbol{};

		double bestBid{};
		double bestAsk{};

		int bestBidProviderId{};
		int bestAskProviderId{};

		std::chrono::system_clock::time_point timestamp{};
	};
}
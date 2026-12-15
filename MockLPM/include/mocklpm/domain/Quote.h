#pragma once

#include <chrono>
#include "LiquidityProvider.h"

namespace mocklpm
{
	class Quote
	{
	public:
		LiquidityProvider provider;

		std::string symbol{};

        double bid{};
        double ask{};

        double bidVolume{};
        double askVolume{};

        std::chrono::system_clock::time_point timestamp{};

		bool operator < (const Quote& other) const
		{
			return ask < other.ask;
		}

		bool operator > (const Quote& other) const
		{
			return bid > other.bid;
		}
	};
}
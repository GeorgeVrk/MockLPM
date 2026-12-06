#pragma once

#include <chrono>
#include "LiquidityProvider.h"

namespace mocklpm
{
	struct Quote
	{
		LiquidityProvider provider;

		std::string symbol{};

        double bid{};
        double ask{};

        double bidVolume{};
        double askVolume{};

        std::chrono::system_clock::time_point timestamp{};
	};
}
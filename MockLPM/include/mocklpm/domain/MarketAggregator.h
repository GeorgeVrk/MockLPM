#pragma once

#include "Quote.h"
#include "MarketSnapshot.h"
#include <string>
#include <vector>

namespace mocklpm
{
	class MarketAggregator
	{
		public:
		std::optional<MarketSnapshot> GetMarketSnapshot(const std::vector<Quote>& quotes, const std::string& symbol);
	};
}
#pragma once

#include "../../include/mocklpm/domain/MarketAggregator.h"
#include <optional>

namespace mocklpm
{
	std::optional<MarketSnapshot> MarketAggregator::GetMarketSnapshot(const std::vector<Quote>& quotes, const std::string& symbol)
	{
		MarketSnapshot marketSnapshot;
		bool foundQuote = false;

		marketSnapshot.symbol = symbol;

		for (const auto& quote : quotes)
		{
			if (quote.symbol != symbol)
				continue;

			if (!foundQuote)
			{
				marketSnapshot.bestBid = quote.bid;
                marketSnapshot.bestAsk = quote.ask;

				marketSnapshot.bestBidVolume = quote.bidVolume;
				marketSnapshot.bestAskVolume = quote.askVolume;

                marketSnapshot.bestBidProvider = quote.provider;
                marketSnapshot.bestAskProvider = quote.provider;

                foundQuote = true;
                continue;
			}

			if (quote.bid > marketSnapshot.bestBid)
			{
				marketSnapshot.bestBid = quote.bid;
				marketSnapshot.bestBidVolume = quote.bidVolume;
				marketSnapshot.bestBidProvider = quote.provider;
			}

			if (quote.ask < marketSnapshot.bestAsk)
			{
				marketSnapshot.bestAsk = quote.ask;
				marketSnapshot.bestAskVolume = quote.askVolume;
				marketSnapshot.bestAskProvider = quote.provider;
			}
		}

		if (!foundQuote)
        {
			return std::nullopt;
        }

		marketSnapshot.timestamp = std::chrono::utc_clock::now();

		return marketSnapshot;
	}
}
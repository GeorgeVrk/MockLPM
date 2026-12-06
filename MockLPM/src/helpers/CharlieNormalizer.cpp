#include "../../include/mocklpm/helpers/CharlieNormalizer.h"
#include <random>
#include <utility>

namespace mocklpm
{
	std::vector<Quote> CharlieNormalizer::normalizeQuote(const std::vector<QuoteCharlie>& quotes)
	{
		mocklpm::LiquidityProvider charlieProviderInfo{ 3, "Charlie", true };
		std::vector<Quote> normalizedQuotes;

		normalizedQuotes.reserve(quotes.size());

		for (const auto& charlieQuote : quotes)
		{
			Quote quote;

            quote.symbol = charlieQuote.symbolCharlie;
            quote.bid = charlieQuote.bidCharlie;
            quote.ask = charlieQuote.askCharlie;
            quote.bidVolume = charlieQuote.bidVolumeCharlie;
            quote.askVolume = charlieQuote.askVolumeCharlie;
            quote.timestamp = charlieQuote.timestampCharlie;
			
			quote.provider = charlieProviderInfo;

            normalizedQuotes.push_back(std::move(quote));
		}

		return normalizedQuotes;
	}
}
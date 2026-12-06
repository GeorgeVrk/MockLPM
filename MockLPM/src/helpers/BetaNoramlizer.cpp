#include "../../include/mocklpm/helpers/BetaNormalizer.h"
#include <random>
#include <utility>

namespace mocklpm
{
	std::vector<Quote> BetaNormalizer::normalizeQuote(const std::vector<QuoteBeta>& quotes)
	{
		mocklpm::LiquidityProvider betaProviderInfo{ 2, "Beta", true };
		std::vector<Quote> normalizedQuotes;

		normalizedQuotes.reserve(quotes.size());

		for (const auto& betaQuote : quotes)
		{
			Quote quote;

            quote.symbol = betaQuote.symbolBeta;
            quote.bid = betaQuote.bidBeta;
            quote.ask = betaQuote.askBeta;
            quote.bidVolume = betaQuote.askVolumeBeta;
            quote.askVolume = betaQuote.askVolumeBeta;
            quote.timestamp = betaQuote.timestampBeta;

			quote.provider = betaProviderInfo;

            normalizedQuotes.push_back(std::move(quote));
		}

		return normalizedQuotes;
	}
}
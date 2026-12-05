#include "../../include/mocklpm/helpers/AlphaNormalizer.h"
#include <random>
#include <utility>

namespace mocklpm
{
	std::vector<Quote> AlphaNormalizer::normalizeQuote(const std::vector<QuoteAlpha>& quotes)
	{
		mocklpm::LiquidityProvider alphaProviderInfo{ 1, "Alpha", true };
		std::vector<Quote> normalizedQuotes;

		normalizedQuotes.reserve(quotes.size());

		for (const auto& alphaQuote : quotes)
		{
			Quote quote;

            quote.symbol = alphaQuote.symbolAlpha;
            quote.bid = alphaQuote.bidAlpha;
            quote.ask = alphaQuote.askAlpha;
            quote.bidVolume = alphaQuote.bidVolumeAlpha;
            quote.askVolume = alphaQuote.askVolumeAlpha;
            quote.timestamp = alphaQuote.timestampAlpha;

			quote.provider = alphaProviderInfo;

            normalizedQuotes.push_back(std::move(quote));
		}

		return normalizedQuotes;
	}
}
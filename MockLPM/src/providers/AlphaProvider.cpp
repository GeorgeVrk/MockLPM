#pragma once

#include "../../include/mocklpm/providers/AlphaProvider.h"
#include <random>
#include <utility>
#include "../../include/mocklpm/helpers/Symbols.h"

namespace mocklpm
{
	AlphaProvider::AlphaProvider(bool isConnected) : isConnected_(std::move(isConnected))
	{
	}

	std::vector<QuoteAlpha> AlphaProvider::generateQuotes()
	{
		std::vector<QuoteAlpha> quotes;

		if (isConnected_)
		{
			static std::random_device rd;
			static std::mt19937 gen(rd());

			std::uniform_int_distribution<> countDist(1, 100);
			std::uniform_real_distribution<> priceDist(1.0800, 1.1000);
			std::uniform_real_distribution<> volumeDist(1, 100);

			int quoteCount = countDist(gen);
			quotes.reserve(quoteCount);

			for (int i = 0; i < quoteCount; i++)
			{
				QuoteAlpha quote;
				quote.askAlpha = priceDist(gen);
				quote.bidAlpha = quote.askAlpha - 0.0002;
				quote.askVolumeAlpha = volumeDist(gen);
				quote.bidVolumeAlpha = volumeDist(gen);
				quote.symbolAlpha = mocklpm::Symbols::GetSymbol();

				quotes.push_back(quote);
			}
		}

		return quotes;
	}
}
#pragma once

#include "../../include/mocklpm/providers/CharlieProvider.h"
#include <random>
#include <utility>
#include "../../include/mocklpm/helpers/Symbols.h" 

namespace mocklpm
{
	CharlieProvider::CharlieProvider(bool isConnected) : isConnected_(std::move(isConnected))
	{
	}

	std::vector<QuoteCharlie> CharlieProvider::generateQuotes()
	{
		std::vector<QuoteCharlie> quotes;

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
				QuoteCharlie quote;
				quote.askCharlie = priceDist(gen);
				quote.bidCharlie = quote.askCharlie - 0.0002;
				quote.askVolumeCharlie = volumeDist(gen);
				quote.bidVolumeCharlie = volumeDist(gen);
				quote.symbolCharlie = mocklpm::Symbols::GetSymbol();

				quotes.push_back(quote);
			}
		}

		return quotes;
	}
}
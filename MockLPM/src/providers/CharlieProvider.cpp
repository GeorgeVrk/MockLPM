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
			std::uniform_real_distribution<> priceDist(1.0820, 1.0980);
			std::uniform_real_distribution<> volumeDist(10, 150);

			int quoteCount = countDist(gen);
			quotes.reserve(quoteCount);

			for (const auto& symbol : Symbols::GetSymbols()) 
			{
				QuoteCharlie quote;
				quote.askCharlie = priceDist(gen);
				quote.bidCharlie = quote.askCharlie - 0.0002;
				quote.askVolumeCharlie = volumeDist(gen);
				quote.bidVolumeCharlie = volumeDist(gen);
				quote.symbolCharlie = symbol;

				quotes.push_back(quote);
			}
		}

		return quotes;
	}
}
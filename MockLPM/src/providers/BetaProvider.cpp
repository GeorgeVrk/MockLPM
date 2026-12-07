#pragma once

#include "../../include/mocklpm/providers/BetaProvider.h"
#include <random>
#include <utility>
#include "../../include/mocklpm/helpers/Symbols.h"

namespace mocklpm
{
	BetaProvider::BetaProvider(bool isConnected) : isConnected_(std::move(isConnected))
	{
	}

	std::vector<QuoteBeta> BetaProvider::generateQuotes()
	{
		std::vector<QuoteBeta> quotes;

		if (isConnected_)
		{
			static std::random_device rd;
			static std::mt19937 gen(rd());

			std::uniform_int_distribution<> countDist(1, 100);
			std::uniform_real_distribution<> priceDist(1.0790, 1.1020);
			std::uniform_real_distribution<> volumeDist(5, 200);

			int quoteCount = countDist(gen);
			quotes.reserve(quoteCount);

			for (const auto& symbol : Symbols::GetSymbols()) 
			{
				QuoteBeta quote;
				quote.askBeta = priceDist(gen);
				quote.bidBeta = quote.askBeta - 0.0002;
				quote.askVolumeBeta = volumeDist(gen);
				quote.bidVolumeBeta = volumeDist(gen);
				quote.symbolBeta = symbol;

				quotes.push_back(quote);
			}
		}

		return quotes;
	}
}
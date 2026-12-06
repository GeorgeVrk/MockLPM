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
			std::uniform_real_distribution<> priceDist(1.0800, 1.1000);
			std::uniform_real_distribution<> volumeDist(1, 100);

			int quoteCount = countDist(gen);
			quotes.reserve(quoteCount);

			for (int i = 0; i < quoteCount; i++)
			{
				QuoteBeta quote;
				quote.askBeta = priceDist(gen);
				quote.bidBeta = quote.askBeta - 0.0002;
				quote.askVolumeBeta = volumeDist(gen);
				quote.bidVolumeBeta = volumeDist(gen);
				quote.symbolBeta = mocklpm::Symbols::GetSymbol();

				quotes.push_back(quote);
			}
		}

		return quotes;
	}
}
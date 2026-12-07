#pragma once

#include <vector>
#include <string>
#include "../../include/mocklpm/helpers/Symbols.h"
#include <random>

namespace mocklpm
{
	std::string Symbols::GetSymbol()
	{
		static const std::vector<std::string> listOfSymbols
		{
            "EUR/USD",
            "GBP/USD",
            "GBP/EUR",
            "JPY/USD",
            "JPY/EUR",
            "JPY/GBP",
            "USD/THB"
        };

        static std::random_device rd;
        static std::mt19937 gen(rd());

        std::uniform_int_distribution<std::size_t> dist(0, listOfSymbols.size() - 1);

        return listOfSymbols[dist(gen)];
	}

    std::vector<std::string> Symbols::GetSymbols() 
    {
        static const std::vector<std::string> listOfSymbols
        {
            "EUR/USD",
            "GBP/USD",
            "GBP/EUR",
            "JPY/USD",
            "JPY/EUR",
            "JPY/GBP",
            "USD/THB"
        };

        return listOfSymbols;
    }

    std::vector<std::string> Symbols::GetUniqueSymbols(const std::vector<Quote>& quotes)
    {
        std::vector<std::string> symbols;

        for (const auto& quote : quotes)
        {
            if (std::find(symbols.begin(), symbols.end(), quote.symbol) == symbols.end())
            {
                symbols.push_back(quote.symbol);
            }
        }

        return symbols;
    }
}
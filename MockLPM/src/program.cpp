#pragma once

#include <iostream>
#include "../include/mocklpm/providers/AlphaProvider.h"
#include "../include/mocklpm/providers/BetaProvider.h"
#include "../include/mocklpm/providers/CharlieProvider.h"
#include "../include/mocklpm/helpers/AlphaNormalizer.h"
#include "../include/mocklpm/helpers/BetaNormalizer.h"
#include "../include/mocklpm/helpers/CharlieNormalizer.h"
#include "../include/mocklpm/domain/MarketAggregator.h"
#include "../include/mocklpm/helpers/Symbols.h"
#include "../include/mocklpm/domain/Order.h"
#include "../include/mocklpm/domain/ExecutionEngine.h"
#include <thread>
#include "../include/mocklpm/helpers/Program.h"

namespace
{
	std::atomic<bool> running{ true };

	BOOL WINAPI ConsoleHandler(DWORD signal)
	{
		if (signal == CTRL_C_EVENT)
		{
			running = false;
			return TRUE;
		}

		return FALSE;
	}
}

namespace mocklpm
{
	int Program::InitializeApp()
	{
		running = true;

		if (!SetConsoleCtrlHandler(ConsoleHandler, TRUE))
		{
			std::cerr << "Failed to register console handler\n";
			return 1;
		}

		AlphaNormalizer aNormalizer;
		BetaNormalizer bNormalizer;
		CharlieNormalizer cNormalizer;
		MarketAggregator mAggregator;
		std::vector<mocklpm::MarketSnapshot> mHistoricalSnapshots;


		AlphaProvider alphaProvider(true);
		BetaProvider betaProvider(true);
		CharlieProvider charlieProvider(true);

		while (running)
		{

			auto alphaQuotes = alphaProvider.generateQuotes();
			auto betaQuotes = betaProvider.generateQuotes();
			auto charlieQuotes = charlieProvider.generateQuotes();

			auto alphaNormalized = aNormalizer.normalizeQuote(alphaQuotes);
			auto betaNormalized = bNormalizer.normalizeQuote(betaQuotes);
			auto charlieNormalized = cNormalizer.normalizeQuote(charlieQuotes);

			std::vector<mocklpm::Quote> quotes;

			const auto quoteSize = alphaNormalized.size() + betaNormalized.size() + charlieNormalized.size();
			quotes.reserve(quoteSize);

			quotes.insert(quotes.end(), std::make_move_iterator(alphaNormalized.begin()), std::make_move_iterator(alphaNormalized.end()));
			quotes.insert(quotes.end(), std::make_move_iterator(betaNormalized.begin()), std::make_move_iterator(betaNormalized.end()));
			quotes.insert(quotes.end(), std::make_move_iterator(charlieNormalized.begin()), std::make_move_iterator(charlieNormalized.end()));

			auto symbols = mocklpm::Symbols::GetUniqueSymbols(quotes);

			for (const auto& symbol : symbols)
			{
				auto mSnapshot = mAggregator.GetMarketSnapshot(quotes, symbol);

				if (mSnapshot.has_value())
				{
					mHistoricalSnapshots.push_back(*mSnapshot);
					std::cout << "Symbol: " << mSnapshot->symbol << std::endl;
					std::cout << "Best Bid: " << mSnapshot->bestBid << std::endl;
					std::cout << "Best Ask: " << mSnapshot->bestAsk << std::endl;
					std::cout << "Best Ask Provider Id: " << mSnapshot->bestAskProvider.id << "\t Ask Provider Name: " << mSnapshot->bestAskProvider.name << "\t Ask Provider State: " << mSnapshot->bestAskProvider.isConnected << std::endl;
					std::cout << "Best Bid Provider Id: " << mSnapshot->bestBidProvider.id << "\t Bid Provider Name: " << mSnapshot->bestBidProvider.name << "\t Bid Provider State: " << mSnapshot->bestBidProvider.isConnected << std::endl;
					std::cout << "Timestamp: " << mSnapshot->timestamp << std::endl;
					std::cout << "----------------------" << std::endl;
				} else
				{
					std::cout << "No market data available\n";
					continue;
				}
			}

			static std::mt19937 gen(std::random_device{}());
			std::uniform_int_distribution<int> delayDist(100, 500);

			ExecuteOrder(quotes);

			std::this_thread::sleep_for(std::chrono::milliseconds(delayDist(gen)));
		}

		std::cout << "\nShutting application down\n";

		return 0;
	}

	int Program::ExecuteOrder(std::vector<Quote>& quotes)
	{
		ExecutionEngine e;
		Order order;
		order.side = OrderSide::Buy;
		order.symbol = "EUR/USD";
		order.type = OrderType::Market;
		order.status = OrderStatus::Pending;
		order.volumeLots = 10;
		order.limitPrice = 0;

		auto res = e.ExecuteOrder(order, quotes);

		return 0;
	}
}
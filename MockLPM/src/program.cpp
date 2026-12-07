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
#include <thread>
#include "../include/mocklpm/helpers/IProgram.h"

using namespace std;

namespace mocklpm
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

	int IProgram::InitializeApp()
	{
		if (!SetConsoleCtrlHandler(ConsoleHandler, TRUE))
		{
			std::cerr << "Failed to register console handler\n";
			return 1;
		}

		mocklpm::AlphaNormalizer aNormalizer;
		mocklpm::BetaNormalizer bNormalizer;
		mocklpm::CharlieNormalizer cNormalizer;
		mocklpm::MarketAggregator mAggregator;
		std::vector<mocklpm::MarketSnapshot> mHistoricalSnapshots;


		mocklpm::AlphaProvider alphaProvider(true);
		mocklpm::BetaProvider betaProvider(true);
		mocklpm::CharlieProvider charlieProvider(true);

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
					mHistoricalSnapshots.push_back(mSnapshot.value());
					cout << "Symbol: " << mSnapshot->symbol << endl;
					cout << "Best Bid: " << mSnapshot->bestBid << endl;
					cout << "Best Ask: " << mSnapshot->bestAsk << endl;
					cout << "Best Ask Provider Id: " << mSnapshot->bestAskProvider.id << "\t Ask Provider Name: " << mSnapshot->bestAskProvider.name << "\t Ask Provider State: " << mSnapshot->bestAskProvider.isConnected << endl;
					cout << "Best Bid Provider Id: " << mSnapshot->bestBidProvider.id << "\t Bid Provider Name: " << mSnapshot->bestBidProvider.name << "\t Bid Provider State: " << mSnapshot->bestBidProvider.isConnected << endl;
					cout << "Timestamp: " << mSnapshot->timestamp << endl;
					cout << "----------------------" << endl;
				} else
				{
					cout << "No market data available\n";
					continue;
				}
			}

			std::this_thread::sleep_for(std::chrono::milliseconds(rand() % 500));
		}

		cout << "\nShutting application down\n";

		return 0;
	}
}
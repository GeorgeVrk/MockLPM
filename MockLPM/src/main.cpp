#include <iostream>
#include "../include/mocklpm/providers/AlphaProvider.h"
#include "../include/mocklpm/providers/BetaProvider.h"
#include "../include/mocklpm/providers/CharlieProvider.h"
#include "../include/mocklpm/helpers/AlphaNormalizer.h"
#include "../include/mocklpm/helpers/BetaNormalizer.h"
#include "../include/mocklpm/helpers/CharlieNormalizer.h"

using namespace std;

int main()
{
	std::vector<mocklpm::Quote> quotes;
	mocklpm::AlphaNormalizer aNormalizer;
	mocklpm::BetaNormalizer bNormalizer;
	mocklpm::CharlieNormalizer cNormalizer;


	mocklpm::AlphaProvider alphaProvider(true);
	mocklpm::BetaProvider betaProvider(true);
	mocklpm::CharlieProvider charlieProvider(true);

	auto alphaQuotes = alphaProvider.generateQuotes();
	auto betaQuotes = betaProvider.generateQuotes();
	auto charlieQuotes = charlieProvider.generateQuotes();

	auto quoteSize = alphaQuotes.size() + betaQuotes.size() + charlieQuotes.size();
	quotes.reserve(quoteSize);

	auto alphaNormalized = aNormalizer.normalizeQuote(alphaQuotes);
	auto betaNormalized = bNormalizer.normalizeQuote(betaQuotes);
	auto charlieNormalized = cNormalizer.normalizeQuote(charlieQuotes);

	quotes.insert(quotes.end(), std::make_move_iterator(alphaNormalized.begin()), std::make_move_iterator(alphaNormalized.end()));
	quotes.insert(quotes.end(), std::make_move_iterator(betaNormalized.begin()), std::make_move_iterator(betaNormalized.end()));
	quotes.insert(quotes.end(), std::make_move_iterator(charlieNormalized.begin()), std::make_move_iterator(charlieNormalized.end()));


	for (const mocklpm::Quote& quote : quotes)
	{
		cout << "Provider Id: " << quote.provider.id << endl;
		cout << "Provider Name: " << quote.provider.name << endl;
		cout << "Provider state: " << (quote.provider.isConnected ? "Connected" : "Disconnected") << endl;
		cout << "Symbol: " << quote.symbol << endl;
		cout << "Bid: " << quote.bid << endl;
		cout << "Ask: " << quote.ask << endl;
		cout << "Bid Volume: " << quote.bidVolume << endl;
		cout << "Ask Volume: " << quote.askVolume << endl;
		cout << "----------------------" << endl;
	}

	return 0;
}
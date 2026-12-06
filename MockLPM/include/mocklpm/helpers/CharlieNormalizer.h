#include "IQuoteNormalizer.h"
#include "../domain/QuoteCharlie.h"
#include <random>
#include <utility>

namespace mocklpm
{
	class CharlieNormalizer : public IQuoteNormalizer<QuoteCharlie>
	{
		public:
		std::vector<Quote> normalizeQuote(const std::vector<QuoteCharlie>& quotes) override;
	};
}
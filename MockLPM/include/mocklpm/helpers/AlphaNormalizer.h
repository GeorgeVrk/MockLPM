#include "IQuoteNormalizer.h"
#include "../domain/QuoteAlpha.h"
#include <random>
#include <utility>

namespace mocklpm
{
	class AlphaNormalizer : public IQuoteNormalizer<QuoteAlpha>
	{
		public:
		std::vector<Quote> normalizeQuote(const std::vector<QuoteAlpha>& quotes) override;
	};
}
#include "IQuoteNormalizer.h"
#include "../domain/QuoteBeta.h"
#include <random>
#include <utility>

namespace mocklpm
{
	class BetaNormalizer : public IQuoteNormalizer<QuoteBeta>
	{
		public:
		std::vector<Quote> normalizeQuote(const std::vector<QuoteBeta>& quotes) override;
	};
}
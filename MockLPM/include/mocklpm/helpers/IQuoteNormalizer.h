#pragma once

#include <vector>
#include "../domain/Quote.h"

namespace mocklpm
{
	template <typename TQuote>
	class IQuoteNormalizer
	{
		public:
		virtual ~IQuoteNormalizer() = default;
		virtual std::vector<Quote> normalizeQuote(const std::vector<TQuote>& quotes) = 0;
	};
}
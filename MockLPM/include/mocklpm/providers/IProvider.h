#pragma once

#include <vector>

namespace mocklpm
{
	template <typename TQuote>
	class IProvider
	{
		public:
		virtual ~IProvider() = default;
		virtual std::vector<TQuote> generateQuotes() = 0;
	};
}
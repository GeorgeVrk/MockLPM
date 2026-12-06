#pragma once

#include "IProvider.h"
#include "Windows.h"
#include "../domain/QuoteAlpha.h"

namespace mocklpm
{
	class AlphaProvider : public IProvider<QuoteAlpha>
	{
		public:
		explicit AlphaProvider(bool isConnected);
		virtual std::vector<QuoteAlpha> generateQuotes() override;

		private:
		bool isConnected_;
	};
}
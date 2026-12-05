#pragma once

#include "IProvider.h"
#include "../domain/QuoteCharlie.h"

namespace mocklpm
{
	class CharlieProvider : public IProvider<QuoteCharlie>
	{
		public:
		explicit CharlieProvider(bool isConnected);
		virtual std::vector<QuoteCharlie> generateQuotes() override;

		private:
		bool isConnected_;
	};
}
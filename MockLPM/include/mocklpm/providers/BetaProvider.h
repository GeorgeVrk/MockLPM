#pragma once

#include "IProvider.h"
#include "../domain/QuoteBeta.h"

namespace mocklpm
{
	class BetaProvider : public IProvider<QuoteBeta>
	{
		public:
		explicit BetaProvider(bool isConnected);
		virtual std::vector<QuoteBeta> generateQuotes() override;

		private:
		bool isConnected_;
	};
}
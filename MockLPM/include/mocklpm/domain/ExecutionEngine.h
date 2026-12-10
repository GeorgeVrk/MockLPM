#pragma once

#include "ExecutionReport.h"
#include "Order.h"
#include "Quote.h"

namespace mocklpm
{
	class ExecutionEngine
	{
		public:
		virtual ExecutionReport ExecuteOrder(Order& order, const std::vector<Quote>& quotes);

		private:
		ExecutionReport ExecuteMarketOrder(Order& order, const std::vector<Quote>& quotes);

		ExecutionReport ExecuteLimitOrder(Order& order, const std::vector<Quote>& quotes);
	};
}
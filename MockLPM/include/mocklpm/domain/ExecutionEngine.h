#pragma once

#include "ExecutionReport.h"
#include "Order.h"
#include "Quote.h"

namespace mocklpm
{
	class ExecutionEngine
	{
		public:
		ExecutionReport ExecuteOrder(Order& order, std::vector<Quote>& quotes);

		private:
		ExecutionReport ExecuteMarketOrder(Order& order, std::vector<Quote>& quotes);

		ExecutionReport ExecuteLimitOrder(Order& order, std::vector<Quote>& quotes);
	};
}
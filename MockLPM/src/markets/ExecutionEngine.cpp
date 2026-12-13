#pragma once

#include "../../include/mocklpm/domain/ExecutionEngine.h"
#include <algorithm>
#include <functional>

namespace mocklpm
{
	ExecutionReport ExecutionEngine::ExecuteOrder(Order& order, const std::vector<Quote>& quotes)
	{
		ExecutionReport report;
		bool flag = true;

		if (!order.isValid())
		{
			report.status = OrderStatus::Rejected;
		}

		std::vector<Quote> orderSymbolQuotes;

		for (const auto& quote : quotes)
		{
			if (quote.symbol != order.symbol)
				continue;

			orderSymbolQuotes.push_back(quote);
		}

		if (order.type == OrderType::Market)
		{
			auto marketReport = ExecuteMarketOrder(order, orderSymbolQuotes);
		}

		if (order.type == OrderType::Limit)
		{
			auto limitReport = ExecuteLimitOrder(order, orderSymbolQuotes);
		}

		return report;
	}

	ExecutionReport ExecutionEngine::ExecuteMarketOrder(Order& order, const std::vector<Quote>& orderSymbolQuotes)
	{
		if (order.side == OrderSide::Buy)
		{
			std::sort(orderSymbolQuotes.begin(), orderSymbolQuotes.end(), std::less<Quote>());
		}

		if (order.side == OrderSide::Sell)
		{
			std::sort(orderSymbolQuotes.begin(), orderSymbolQuotes.end(), std::greater<Quote>());
		}
	}

	ExecutionReport ExecutionEngine::ExecuteLimitOrder(Order& order, const std::vector<Quote>& orderSymbolQuotes)
	{
		if (order.side == OrderSide::Buy)
		{

		}

		if (order.side == OrderSide::Sell)
		{

		}
	}
}
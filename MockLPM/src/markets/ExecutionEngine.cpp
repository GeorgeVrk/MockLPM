#pragma once

#include "../../include/mocklpm/domain/ExecutionEngine.h"
#include <algorithm>
#include <functional>

namespace mocklpm
{
	ExecutionReport ExecutionEngine::ExecuteOrder(Order& order, std::vector<Quote>& quotes)
	{
		ExecutionReport report;
		bool flag = true;

		if (!order.isValid())
		{
			report.status = OrderStatus::Rejected;
			return report;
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

	ExecutionReport ExecutionEngine::ExecuteMarketOrder(Order& order, std::vector<Quote>& orderSymbolQuotes)
	{
		ExecutionReport report;
		if (order.side == OrderSide::Buy)
		{
			std::sort(orderSymbolQuotes.begin(), orderSymbolQuotes.end(), std::less<Quote>());
			while (order.volumeLots != 0) 
			{
				for (auto& orderSymbol : orderSymbolQuotes) 
				{
					if (orderSymbol.askVolume >= order.volumeLots) 
					{
						Order newOrder;
						newOrder.symbol = orderSymbol.symbol;
						newOrder.timestamp = std::chrono::system_clock::time_point();
						newOrder.side = OrderSide::Buy;
						newOrder.status = OrderStatus::Filled;
						newOrder.type = OrderType::Market;
						newOrder.volumeLots = order.volumeLots;
						order.volumeLots -= newOrder.volumeLots;
						newOrder.orderId = newOrder.getNextId();
						orderSymbol.askVolume -= order.volumeLots;

						Execution execution;
						execution.executionId = 0;
						execution.orderId = newOrder.orderId;
						execution.price = orderSymbol.ask;
						execution.providerId = orderSymbol.provider.id;
						execution.volumeLots = newOrder.volumeLots;
						execution.timestamp = std::chrono::system_clock::time_point();

						report.orderId = newOrder.orderId;
						report.requestedVolume = newOrder.volumeLots;
						report.remainingVolume = order.volumeLots;
						report.filledVolume = newOrder.volumeLots;
						report.status = OrderStatus::Filled;
						report.timestamp = std::chrono::system_clock::time_point();
						report.fills.push_back(execution);
					}
					else 
					{
						Order newOrder;
						newOrder.symbol = orderSymbol.symbol;
						newOrder.timestamp = std::chrono::system_clock::time_point();
						newOrder.side = OrderSide::Buy;
						newOrder.status = OrderStatus::PartiallyFilled;
						newOrder.type = OrderType::Market;
						newOrder.volumeLots = orderSymbol.askVolume;
						newOrder.orderId = newOrder.getNextId();
						order.volumeLots -= orderSymbol.askVolume;
					}
				}
			}
		}

		if (order.side == OrderSide::Sell)
		{
			std::sort(orderSymbolQuotes.begin(), orderSymbolQuotes.end(), std::greater<Quote>());
			while (order.volumeLots != 0)
			{
				for (auto& orderSymbol : orderSymbolQuotes)
				{
					if (orderSymbol.askVolume >= order.volumeLots)
					{
						Order newOrder;
						newOrder.symbol = orderSymbol.symbol;
						newOrder.timestamp = std::chrono::system_clock::time_point();
						newOrder.side = OrderSide::Sell;
						newOrder.status = OrderStatus::Filled;
						newOrder.type = OrderType::Market;
						newOrder.volumeLots = order.volumeLots;
						newOrder.orderId = newOrder.getNextId();
						orderSymbol.bidVolume -= order.volumeLots;
					}
					else
					{
						Order newOrder;
						newOrder.symbol = orderSymbol.symbol;
						newOrder.timestamp = std::chrono::system_clock::time_point();
						newOrder.side = OrderSide::Sell;
						newOrder.status = OrderStatus::PartiallyFilled;
						newOrder.type = OrderType::Market;
						newOrder.volumeLots = orderSymbol.bidVolume;
						newOrder.orderId = newOrder.getNextId();
						order.volumeLots -= orderSymbol.bidVolume;
					}
				}
			}
		}

		return report;
	}

	ExecutionReport ExecutionEngine::ExecuteLimitOrder(Order& order, std::vector<Quote>& orderSymbolQuotes)
	{
		ExecutionReport report;
		if (order.side == OrderSide::Buy)
		{

		}

		if (order.side == OrderSide::Sell)
		{

		}

		return report;
	}
}
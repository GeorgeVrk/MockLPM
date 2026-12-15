#pragma once
#include <cstdint>
#include <string>
#include <chrono>
#include "OrderMetaData.h"

namespace mocklpm
{
	class Order
	{
		public:

		static int orderId;
		static int getNextId() { return ++orderId; }

		std::string symbol{};
		OrderSide side{};
		OrderType type{};
		double volumeLots{};
		double priceLots{};
		std::optional<double> limitPrice{};
		OrderStatus status{};
		std::chrono::system_clock::time_point timestamp{};

		bool isValid() const;

	};
}
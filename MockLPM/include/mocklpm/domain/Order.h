#pragma once
#include <cstdint>
#include <string>
#include <chrono>
#include "OrderMetaData.h"

namespace mocklpm
{
	struct Order
	{
		explicit Order();
		uint64_t orderId{};

		std::string symbol{};
		OrderSide side{};
		OrderType type{};
		double volumeLots{};
		std::optional<double> limitPrice{};
		OrderStatus status{};
		std::chrono::system_clock::time_point timestamp{};

		bool isValid() const;

	};
}
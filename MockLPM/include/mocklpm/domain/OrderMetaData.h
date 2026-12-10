#pragma once

namespace mocklpm
{
	enum class OrderSide
	{
		Buy,
		Sell
	};

	enum class OrderType
	{
		Market,
		Limit
	};

	enum class OrderStatus
	{
		Pending,
		PartiallyFilled,
		Filled,
		Rejected,
		Cancelled
	};
}
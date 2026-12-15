#pragma once

#include "../../include/mocklpm/domain/Order.h"

namespace mocklpm
{
	int Order::orderId;
	bool mocklpm::Order::isValid() const
	{
		if (symbol.empty() || (side != OrderSide::Buy && side != OrderSide::Sell) || (type != OrderType::Market && type != OrderType::Limit) || volumeLots <= 0)
		{
			return false;
		}

		return true;
	}
}

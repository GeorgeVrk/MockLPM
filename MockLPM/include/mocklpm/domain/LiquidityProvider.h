#pragma once

#include <string>

namespace mocklpm
{
	struct LiquidityProvider
	{
		int id{};
		std::string name{};
		bool isConnected{};
	};
}
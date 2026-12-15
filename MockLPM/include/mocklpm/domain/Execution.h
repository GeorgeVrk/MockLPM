#pragma once
#include <cstdint>
#include <chrono>

namespace mocklpm
{
	class Execution
	{
	public:
		uint64_t executionId{};
		uint64_t orderId{};
		int providerId{};
		double volumeLots{};
		double price{};
		std::chrono::system_clock::time_point timestamp{};
	};
}
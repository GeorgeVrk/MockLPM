#pragma once
#include <cstdint>
#include <chrono>

namespace mocklpm
{
	struct Execution
	{
		explicit Execution();
		uint64_t executionId{};
		uint64_t orderId{};
		int providerId{};
		double volumeLots{};
		double price{};
		std::chrono::system_clock::time_point timestamp{};
	};
}
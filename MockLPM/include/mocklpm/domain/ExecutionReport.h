#pragma once
#include "Execution.h"
#include "OrderMetaData.h"

namespace mocklpm
{
	class ExecutionReport
	{
		public:
			uint64_t orderId;
			OrderStatus status{};
			double requestedVolume{};
			double filledVolume{};
			double remainingVolume{};
			std::vector<Execution> fills{};
			std::chrono::system_clock::time_point timestamp{};
	};
}
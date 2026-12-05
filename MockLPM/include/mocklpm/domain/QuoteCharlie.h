#pragma once

#include <chrono>

namespace mocklpm
{
	struct QuoteCharlie
	{
		std::string symbolCharlie{};

		double bidCharlie{};
		double askCharlie{};

		double bidVolumeCharlie{};
		double askVolumeCharlie{};

		std::chrono::system_clock::time_point timestampCharlie{};

	};
}
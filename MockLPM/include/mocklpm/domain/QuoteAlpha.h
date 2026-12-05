#pragma once

#include <chrono>

namespace mocklpm
{
	struct QuoteAlpha
	{
		std::string symbolAlpha{};

		double bidAlpha{};
		double askAlpha{};

		double bidVolumeAlpha{};
		double askVolumeAlpha{};

		std::chrono::system_clock::time_point timestampAlpha{};

	};
}
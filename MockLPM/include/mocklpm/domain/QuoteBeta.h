#pragma once

#include <chrono>

namespace mocklpm
{
	struct QuoteBeta
	{
		std::string symbolBeta{};

		double bidBeta{};
		double askBeta{};

		double bidVolumeBeta{};
		double askVolumeBeta{};

		std::chrono::system_clock::time_point timestampBeta{};

	};
}
#pragma once

#include "../domain/Quote.h"
#include <vector>

namespace mocklpm
{
	class IProgram
	{
		public:
		virtual int InitializeApp() = 0;
		virtual ~IProgram() = default;
		virtual int ExecuteOrder(std::vector<Quote>& quotes) = 0;
	};
}
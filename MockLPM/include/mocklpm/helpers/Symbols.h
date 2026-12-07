#pragma once

#include <vector>
#include <string>
#include "../domain/Quote.h"

namespace mocklpm
{
	class Symbols
	{
		public:
		static std::string GetSymbol();
		static std::vector<std::string> GetUniqueSymbols(const std::vector<mocklpm::Quote>& quotes);
		static std::vector<std::string> GetSymbols();
	};
}
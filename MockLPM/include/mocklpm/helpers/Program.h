#pragma once

#include "IProgram.h"

namespace mocklpm
{
	class Program : public IProgram
	{
		public:
		int InitializeApp() override;
	};
}
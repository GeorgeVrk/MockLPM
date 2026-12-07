#pragma once

namespace mocklpm
{
	class IProgram
	{
		public:
		virtual int InitializeApp() = 0;
		virtual ~IProgram() = default;
	};
}
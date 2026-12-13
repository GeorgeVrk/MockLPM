# CMakeList.txt : CMake project for MockLPM, include source and define
# project specific logic here.
#
cmake_minimum_required (VERSION 3.8)

# Enable Hot Reload for MSVC compilers if supported.
if (POLICY CMP0141)
  cmake_policy(SET CMP0141 NEW)
  set(CMAKE_MSVC_DEBUG_INFORMATION_FORMAT "$<IF:$<AND:$<C_COMPILER_ID:MSVC>,$<CXX_COMPILER_ID:MSVC>>,$<$<CONFIG:Debug,RelWithDebInfo>:EditAndContinue>,$<$<CONFIG:Debug,RelWithDebInfo>:ProgramDatabase>>")
endif()

project ("MockLPM")

# Add source to this project's executable.
add_executable (MockLPM   "src/main.cpp" "src/providers/AlphaProvider.cpp" "src/providers/BetaProvider.cpp" "src/providers/CharlieProvider.cpp" "include/mocklpm/domain/QuoteAlpha.h" "include/mocklpm/domain/LiquidityProvider.h" "include/mocklpm/domain/MarketSnapshot.h" "include/mocklpm/providers/AlphaProvider.h" "include/mocklpm/domain/QuoteCharlie.h" "include/mocklpm/domain/Quote.h" "include/mocklpm/domain/QuoteBeta.h" "include/mocklpm/providers/IProvider.h" "include/mocklpm/providers/BetaProvider.h" "include/mocklpm/providers/CharlieProvider.h" "include/mocklpm/helpers/IQuoteNormalizer.h" "src/helpers/AlphaNormalizer.cpp" "include/mocklpm/helpers/AlphaNormalizer.h" "include/mocklpm/helpers/BetaNormalizer.h" "include/mocklpm/helpers/CharlieNormalizer.h" "src/helpers/BetaNoramlizer.cpp" "src/helpers/CharlieNormalizer.cpp" "src/providers/Symbols.cpp" "include/mocklpm/helpers/Symbols.h" "include/mocklpm/domain/MarketAggregator.h" "src/markets/MarketAggregator.cpp" "src/program.cpp" "include/mocklpm/helpers/IProgram.h" "include/mocklpm/helpers/Program.h" "include/mocklpm/domain/Order.h" "include/mocklpm/domain/OrderMetaData.h" "include/mocklpm/domain/Execution.h" "include/mocklpm/domain/ExecutionReport.h" "include/mocklpm/domain/ExecutionEngine.h" "src/markets/ExecutionEngine.cpp" "src/markets/Order.cpp")

if (CMAKE_VERSION VERSION_GREATER 3.12)
  set_property(TARGET MockLPM PROPERTY CXX_STANDARD 20)
endif()

# TODO: Add tests and install targets if needed.

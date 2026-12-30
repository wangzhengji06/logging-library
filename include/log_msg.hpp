#pragma once

#include <chrono>
#include <source_location>
#include <string>
#include <string_view>

enum class Level { debug, info, warning, error };

[[nodiscard]] constexpr std::string_view to_string(Level level)
{
  switch (level) {
  case Level::debug:
    return "debug";
  case Level::info:
    return "info";
  case Level::warning:
    return "warning";
  case Level::error:
    return "error";
  }
  return "unknown";
}

// Everything we know about one log call. Filled in by the thread that logs.
struct LogMsg {
  Level                                 level{};
  std::chrono::system_clock::time_point time{};
  std::source_location                  where{};
  std::string                           text{};
};

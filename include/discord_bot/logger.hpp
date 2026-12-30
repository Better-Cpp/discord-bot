#pragma once

#include <string_view>

namespace discord_bot {

enum class LogLevel { debug, info, warning, error };

class Logger {
public:
  static void log(LogLevel level, std::string_view message);
};

} // namespace discord_bot

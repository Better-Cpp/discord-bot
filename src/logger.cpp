#include <cstdio>
#include <print>

#include <discord_bot/logger.hpp>

namespace discord_bot {

namespace {

constexpr std::string_view to_string(LogLevel level) {
  switch (level) {
  case LogLevel::debug:
    return "DEBUG";
  case LogLevel::info:
    return "INFO";
  case LogLevel::warning:
    return "WARN";
  case LogLevel::error:
    return "ERROR";
  }
  return "UNKNOWN";
}

} // namespace

void Logger::log(LogLevel level, std::string_view message) {
  std::FILE* const stream =
      (level == LogLevel::warning || level == LogLevel::error) ? stderr
                                                               : stdout;
  std::println(stream, "[{}] {}", to_string(level), message);
}

} // namespace discord_bot

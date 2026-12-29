#pragma once

#include <charconv>
#include <cstdint>
#include <expected>
#include <format>
#include <functional>
#include <ostream>
#include <string>
#include <string_view>

namespace discord_bot::domain {

struct Snowflake {
  enum class ParseError {
    empty,
    invalid,
  };

  static constexpr uint64_t DiscordEpoch = 1420070400000ULL;

  uint64_t value = 0;

  constexpr Snowflake() noexcept = default;
  constexpr explicit Snowflake(uint64_t val) noexcept : value(val) {}

  [[nodiscard]] static constexpr std::expected<Snowflake, ParseError>
  parse(std::string_view sv) noexcept {
    if (sv.empty()) {
      return std::unexpected(ParseError::empty);
    }
    uint64_t parsed = 0;
    auto const res = std::from_chars(sv.data(), sv.data() + sv.size(), parsed);
    // 0 is a sentinel value representing an invalid Snowflake.
    if (res.ec != std::errc{} || res.ptr != sv.data() + sv.size() ||
        parsed == 0) {
      return std::unexpected(ParseError::invalid);
    }
    return Snowflake{parsed};
  }

  [[nodiscard]] constexpr explicit operator uint64_t() const noexcept {
    return value;
  }

  [[nodiscard]] constexpr uint64_t timestamp_ms() const noexcept {
    return (value >> 22) + DiscordEpoch;
  }

  [[nodiscard]] std::string to_string() const { return std::to_string(value); }

  friend std::ostream& operator<<(std::ostream& os, Snowflake const& sf) {
    return os << sf.value;
  }

  constexpr auto operator<=>(Snowflake const&) const noexcept = default;
  constexpr bool operator==(Snowflake const&) const noexcept = default;
};

} // namespace discord_bot::domain

template <> struct std::hash<discord_bot::domain::Snowflake> {
  size_t operator()(discord_bot::domain::Snowflake const& sf) const noexcept {
    return std::hash<uint64_t>{}(sf.value);
  }
};

template <>
struct std::formatter<discord_bot::domain::Snowflake>
    : std::formatter<uint64_t> {
  auto format(discord_bot::domain::Snowflake const& sf,
              std::format_context& ctx) const {
    return std::formatter<uint64_t>::format(sf.value, ctx);
  }
};

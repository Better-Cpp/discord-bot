#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <string_view>

#include "snowflake.hpp"

namespace discord_bot::domain {

/// Source: https://docs.discord.com/developers/resources/user#user-object
struct User {
  Snowflake id;
  std::string username;
  uint16_t discriminator = 0;
  std::string global_name;
  std::string avatar;
  bool bot = false;
  bool system = false;
  bool mfa_enabled = false;
  std::string banner;
  std::optional<uint32_t> accent_color;
  std::string locale;
  bool verified = false;
  std::string email;
  std::optional<uint32_t> flags;
  std::optional<uint8_t> premium_type;
  std::optional<uint32_t> public_flags;
  // TODO: add other fields when needed

  [[nodiscard]] std::string_view display_name() const noexcept {
    if (!global_name.empty()) {
      return global_name;
    }
    return username;
  }

  [[nodiscard]] std::string mention() const {
    return "<@" + id.to_string() + ">";
  }
};

} // namespace discord_bot::domain

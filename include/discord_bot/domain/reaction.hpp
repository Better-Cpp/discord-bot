#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <vector>

#include "snowflake.hpp"
#include "user.hpp"

namespace discord_bot::domain {

/// https://docs.discord.com/developers/resources/emoji#emoji-object
struct Emoji {
  Snowflake id;
  std::string name;
  std::vector<Snowflake> roles;
  std::optional<User> user;
  bool require_colons = false;
  bool managed = false;
  bool animated = false;
  bool available = false;
};

/// https://docs.discord.com/developers/resources/message#reaction-count-details-object
struct ReactionCountDetails {
  uint32_t burst{0};
  uint32_t normal{0};
};

/// https://docs.discord.com/developers/resources/message#reaction-object
struct Reaction {
  uint32_t count{0};
  ReactionCountDetails count_details{};
  bool me{false};
  bool me_burst{false};
  Emoji emoji;
  std::vector<std::string> burst_colors;
};

} // namespace discord_bot::domain

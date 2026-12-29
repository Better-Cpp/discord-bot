#pragma once

#include <cstdint>
#include <optional>
#include <string>
#include <variant>
#include <vector>

#include "channel.hpp"
#include "message.hpp"
#include "snowflake.hpp"
#include "user.hpp"

namespace discord_bot::domain {

/// https://docs.discord.com/developers/events/gateway-events#message-create
struct MessageCreate {
  Message message;
  Snowflake guild_id;
  std::optional<ChannelType> channel_type;
};

/// https://docs.discord.com/developers/events/gateway-events#message-update
struct MessageUpdate {
  Message message;
  Snowflake guild_id;
  std::optional<ChannelType> channel_type;
};

/// https://docs.discord.com/developers/events/gateway-events#message-delete
struct MessageDelete {
  Snowflake id;
  Snowflake channel_id;
  Snowflake guild_id;
};

/// https://docs.discord.com/developers/events/gateway-events#message-delete-bulk
struct MessageDeleteBulk {
  std::vector<Snowflake> ids;
  Snowflake channel_id;
  Snowflake guild_id;
};

/// https://docs.discord.com/developers/events/gateway-events#ready
struct Ready {
  User user;
  std::vector<Snowflake> guild_ids;
  std::string session_id;
  std::optional<std::uint32_t> shard_id;
};

using EventTypes = std::variant<MessageCreate, MessageUpdate, MessageDelete,
                                MessageDeleteBulk, Ready>;

} // namespace discord_bot::domain

#include <optional>
#include <ranges>
#include <vector>

#include <dpp/snowflake.h>
#include <dpp/cluster.h>
#include <dpp/message.h>

#include "convert.hpp"
#include "discord_bot/domain/snowflake.hpp"

namespace discord_bot::convert {

LogLevel to_log_level(dpp::loglevel severity) {
  switch (severity) {
  case dpp::ll_trace:
  case dpp::ll_debug:
    return LogLevel::debug;
  case dpp::ll_info:
    return LogLevel::info;
  case dpp::ll_warning:
    return LogLevel::warning;
  case dpp::ll_error:
  case dpp::ll_critical:
    return LogLevel::error;
  }
  return LogLevel::info;
}

std::chrono::sys_time<std::chrono::milliseconds> to_time(std::time_t t) {
  return std::chrono::sys_time<std::chrono::milliseconds>{
      std::chrono::seconds{t}};
}

std::optional<std::chrono::sys_time<std::chrono::milliseconds>>
to_optional_time(std::time_t t) {
  if (t == 0)
    return std::nullopt;
  return to_time(t);
}

domain::Snowflake to_domain(dpp::snowflake id) {
  return domain::Snowflake{static_cast<std::uint64_t>(id)};
}

// D++ message events omit channel_type; look it up from the channel cache.
std::optional<domain::ChannelType> to_channel_type(dpp::snowflake const& id) {
  if (auto const* ch = dpp::find_channel(id)) {
    return static_cast<domain::ChannelType>(
        static_cast<std::uint8_t>(ch->get_type()));
  }
  return std::nullopt;
}

domain::User to_domain(dpp::user const& user) {
  return domain::User{.id = to_domain(user.id),
                      .username = user.username,
                      .discriminator = user.discriminator,
                      .global_name = user.global_name,
                      .avatar = user.avatar.to_string(),
                      .bot = user.is_bot(),
                      .system = user.is_system(),
                      .mfa_enabled = user.is_mfa_enabled(),
                      .verified = user.is_verified(),
                      .flags = user.flags};
}

domain::Attachment to_domain(dpp::attachment const& a) {
  return domain::Attachment{
      .id = to_domain(a.id),
      .filename = a.filename,
      .description = a.description,
      .content_type = a.content_type,
      .size = a.size,
      .url = a.url,
      .proxy_url = a.proxy_url,
      .height = a.height ? std::optional{a.height} : std::nullopt,
      .width = a.width ? std::optional{a.width} : std::nullopt,
      .ephemeral = a.ephemeral,
  };
}

domain::MessageReference to_domain(struct dpp::message::message_ref const& r) {
  return domain::MessageReference{
      .type = static_cast<domain::MessageRefType>(
          static_cast<std::uint8_t>(r.type)),
      .message_id = to_domain(r.message_id),
      .channel_id = to_domain(r.channel_id),
      .guild_id = to_domain(r.guild_id),
      .fail_if_not_exists = r.fail_if_not_exists,
  };
}

domain::Message to_domain(dpp::message const& m) {
  domain::Message out;
  out.id = to_domain(m.id);
  out.channel_id = to_domain(m.channel_id);
  out.guild_id = to_domain(m.guild_id);
  out.author = to_domain(m.author);
  out.content = m.content;
  out.timestamp = to_time(m.sent);
  out.edited_timestamp = to_optional_time(m.edited);
  out.tts = m.tts;
  out.mention_everyone = m.mention_everyone;
  out.mentions = m.mentions | std::views::transform([](auto const& mention) {
                   return to_domain(mention.first);
                 }) |
                 std::ranges::to<std::vector>();
  out.mention_roles = m.mention_roles |
                      std::views::transform([](dpp::snowflake const role) {
                        return to_domain(role);
                      }) |
                      std::ranges::to<std::vector>();
  out.attachments = m.attachments |
                    std::views::transform(
                        [](dpp::attachment const& a) { return to_domain(a); }) |
                    std::ranges::to<std::vector>();
  out.pinned = m.pinned;
  out.webhook_id = to_domain(m.webhook_id);
  out.type =
      static_cast<domain::MessageType>(static_cast<std::uint8_t>(m.type));
  out.flags = static_cast<domain::MessageFlags>(m.flags);
  if (m.message_reference.message_id != 0 ||
      m.message_reference.channel_id != 0) {
    out.message_reference = to_domain(m.message_reference);
  }
  // TODO: embeds, reactions, referenced_message
  return out;
}

domain::MessageCreate to_domain(dpp::message_create_t const& e) {
  return {.message = to_domain(e.msg),
          .guild_id = to_domain(e.msg.guild_id),
          .channel_type = to_channel_type(e.msg.channel_id)};
}

domain::MessageUpdate to_domain(dpp::message_update_t const& e) {
  return {.message = to_domain(e.msg),
          .guild_id = to_domain(e.msg.guild_id),
          .channel_type = to_channel_type(e.msg.channel_id)};
}

domain::MessageDelete to_domain(dpp::message_delete_t const& e) {
  return {.id = to_domain(e.id),
          .channel_id = to_domain(e.channel_id),
          .guild_id = to_domain(e.guild_id)};
}

domain::MessageDeleteBulk to_domain(dpp::message_delete_bulk_t const& e) {
  domain::MessageDeleteBulk out;
  out.ids = e.deleted | std::views::transform([](dpp::snowflake const id) {
              return to_domain(id);
            }) |
            std::ranges::to<std::vector>();
  out.channel_id =
      e.deleting_channel
          ? to_domain(e.deleting_channel->id)
          : domain::Snowflake(
                0); // For some reason, D++ stores them behind a pointer,
                    // even though the Discord API guarantees they exist.
  out.guild_id =
      e.deleting_guild ? to_domain(e.deleting_guild->id) : domain::Snowflake{0};
  return out;
}

domain::Ready to_domain(dpp::ready_t const& e, dpp::cluster const& cluster) {
  return {
      .user = convert::to_domain(cluster.me),
      .guild_ids = e.guilds |
                   std::views::transform(
                       [](dpp::snowflake const& id) { return to_domain(id); }) |
                   std::ranges::to<std::vector>(),
      .session_id = e.session_id,
      .shard_id = e.shard_id,
  };
}

} // namespace discord_bot::convert

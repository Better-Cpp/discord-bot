#pragma once

#include <cstdint>
#include <optional>
#include <string>

#include "snowflake.hpp"

namespace discord_bot::domain {

/// https://docs.discord.com/developers/resources/message#attachment-object-attachment-flags
enum AttachmentFlag {
  ATTACHMENT_IS_CLIP = 1 << 0,
  ATTACHMENT_IS_THUMBNAIL = 1 << 1,
  ATTACHMENT_IS_REMIX = 1 << 2,
  ATTACHMENT_IS_SPOILER = 1 << 3,
  ATTACHMENT_CONTAINS_EXPLICIT_CONTENT = 1 << 4,
  ATTACHMENT_IS_ANIMATED = 1 << 5,
  ATTACHMENT_CONTAINS_GORE_CONTENT = 1 << 6,
  ATTACHMENT_CONTAINS_SELF_HARM_CONTENT = 1 << 7,
};

/// https://docs.discord.com/developers/resources/message#attachment-object
struct Attachment {
  Snowflake id;
  std::string filename;
  std::string title;
  std::string description;
  std::string content_type;
  uint64_t size = 0;
  std::string url;
  std::string proxy_url;
  std::string placeholder;
  std::optional<uint8_t> placeholder_version;
  std::optional<uint32_t> height;
  std::optional<uint32_t> width;
  bool ephemeral = false;
  std::optional<double> duration_secs;
  std::string waveform;
  AttachmentFlag flags = {};
};

} // namespace discord_bot::domain

#pragma once

#include <optional>
#include <string>

#include <dpp/dpp.h>
#include <glaze/glaze.hpp>

struct Config {
  std::string token;
  dpp::snowflake log_channel_id = 0;
  dpp::snowflake guild_id = 0;
};

template <> struct glz::meta<dpp::snowflake> {
  using mimic = std::uint64_t;
  static constexpr auto read = [](dpp::snowflake& self, std::uint64_t v) {
    self = v;
  };
  static constexpr auto write =
      [](dpp::snowflake const& self) -> std::uint64_t {
    return static_cast<std::uint64_t>(self);
  };
  static constexpr auto value = glz::custom<read, write>;
};

std::optional<Config> load_config(std::string const& filename);

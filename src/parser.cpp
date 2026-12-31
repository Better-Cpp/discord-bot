#include "parser.hpp"

#include <print>
#include <string>

#include <glaze/toml.hpp>

#ifndef _WIN32
#include <sys/stat.h>
#endif

void check_config_permissions(std::string const& filename) {
#ifndef _WIN32
  struct stat st{};
  if (stat(filename.c_str(), &st) == 0) {
    auto const perms = st.st_mode & 0777;
    if (perms != 0600) {
      std::println(stderr, "Warning: '{}' has permissions {:o}; expected 0600.",
                   filename, perms);
    }
  }
#else
  (void)filename;
#endif
}

int load_config(std::string const& filename, Config& config) {
  check_config_permissions(filename);

  std::string buffer;
  auto const ec = glz::read_file_toml(config, filename, buffer);
  if (ec) {
    std::println(stderr, "Failed to read TOML config '{}': {}", filename,
                 glz::format_error(ec, buffer));
    return 1;
  }

  if (config.token.empty()) {
    std::println(stderr, "Missing required 'token' in '{}'.", filename);
    return 1;
  }

  return 0;
}

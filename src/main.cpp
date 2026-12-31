#include <cstdlib>
#include <print>
#include <string>
#include <string_view>

#include <discord_bot/bot.hpp>

#include "config.hpp"

void print_usage(std::string_view prog) {
  std::println(stderr, "Usage: {} [--config <filename>]", prog);
}

int main(int argc, char* argv[]) {
  std::string config_path = "config.toml";

  for (int i = 1; i < argc; ++i) {
    std::string_view const arg = argv[i];
    if (arg == "--config" || arg == "-c") {
      if (i + 1 >= argc) {
        std::println(stderr, "Option '{}' requires a filename.", arg);
        print_usage(argv[0]);
        return EXIT_FAILURE;
      }
      config_path = argv[++i];
    } else if (arg.starts_with("--config=")) {
      config_path = arg.substr(std::string_view("--config=").size());
    } else if (arg == "--help" || arg == "-h") {
      print_usage(argv[0]);
      return EXIT_SUCCESS;
    } else {
      std::println(stderr, "Unknown argument: {}", arg);
      print_usage(argv[0]);
      return EXIT_FAILURE;
    }
  }

  Config config;
  if (load_config(config_path, config) != 0) {
    return EXIT_FAILURE;
  }

  Bot bot{config.token};
  bot.run();
  return EXIT_SUCCESS;
}

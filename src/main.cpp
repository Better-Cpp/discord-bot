#include <cstdlib>

#include <discord_bot/bot.hpp>

#include "cli.hpp"
#include "config.hpp"

int main(int argc, char* argv[]) {
  CliArguments const arguments = parse_cli(argc, argv);
  if (arguments.status == CliParseStatus::help) {
    return EXIT_SUCCESS;
  }
  if (arguments.status == CliParseStatus::error) {
    return EXIT_FAILURE;
  }

  std::optional<Config> const config = load_config(arguments.config_path);
  if (!config) {
    return EXIT_FAILURE;
  }

  Bot bot{config->token};
  bot.run();
  return EXIT_SUCCESS;
}

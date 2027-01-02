#include "cli.hpp"

#include <print>
#include <string_view>

void print_usage(std::string_view program) {
  std::println(stderr, "Usage: {} [--config <filename>] [--help]", program);
}

CliArguments parse_cli(int argc, char* argv[]) {
  CliArguments arguments;

  for (int i = 1; i < argc; ++i) {
    std::string_view const arg = argv[i];
    if (arg == "--config" || arg == "-c") {
      if (i + 1 >= argc) {
        std::println(stderr, "Option '{}' requires a filename.", arg);
        print_usage(argv[0]);
        arguments.status = CliParseStatus::error;
        return arguments;
      }
      arguments.config_path = argv[++i];
    } else if (arg.starts_with("--config=")) {
      arguments.config_path =
          arg.substr(std::string_view("--config=").size());
    } else if (arg == "--help" || arg == "-h") {
      print_usage(argv[0]);
      arguments.status = CliParseStatus::help;
      return arguments;
    } else {
      std::println(stderr, "Unknown argument: {}", arg);
      print_usage(argv[0]);
      arguments.status = CliParseStatus::error;
      return arguments;
    }
  }

  return arguments;
}

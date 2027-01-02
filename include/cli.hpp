#pragma once

#include <string>
#include <string_view>

enum class CliParseStatus {
    ok,
    help,
    error
};

struct CliArguments {
    CliParseStatus status = CliParseStatus::ok;
    std::string config_path = "config.toml";
};

CliArguments parse_cli(int argc, char *argv[]);
void print_usage(std::string_view program);
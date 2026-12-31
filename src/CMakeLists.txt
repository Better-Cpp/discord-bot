add_library(bot_lib STATIC bot.cpp)
target_include_directories(bot_lib PUBLIC ${PROJECT_SOURCE_DIR}/include)
target_link_libraries(bot_lib PUBLIC dpp::dpp glaze::glaze stdc++exp)
target_compile_options(bot_lib PUBLIC -freflection)

add_executable(bot parser.cpp main.cpp)
target_link_libraries(bot PRIVATE bot_lib)

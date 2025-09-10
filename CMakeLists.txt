cmake_minimum_required(VERSION 4.0)

project(Blackjack)

add_executable(
    ${PROJECT_NAME}
    "src/main.c"
    "src/deck.c"
)

target_include_directories(
    ${PROJECT_NAME}
    PRIVATE
    ${PROJECT_SOURCE_DIR}/include
)

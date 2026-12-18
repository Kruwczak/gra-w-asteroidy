cmake_minimum_required(VERSION 3.28)
project(gra-w-asteroidy LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)


include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 3.1.0
    GIT_SHALLOW ON
    EXCLUDE_FROM_ALL
    SYSTEM)
FetchContent_MakeAvailable(SFML)

add_compile_options(-Wall -Wextra)
add_executable(asteroidy src/main.cpp)
target_link_libraries(asteroidy PRIVATE SFML::Graphics)
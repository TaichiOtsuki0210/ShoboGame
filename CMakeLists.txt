cmake_minimum_required(VERSION 3.16)
project(ShoboGame)

set(CMAKE_CXX_STANDARD 17)

find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

add_executable(ShoboGame main.cpp src/Player.cpp)
target_link_libraries(ShoboGame SFML::Graphics SFML::Window SFML::System)

target_include_directories(ShoboGame
PUBLIC
${CMAKE_CURRENT_SOURCE_DIR}/include)
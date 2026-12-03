cmake_minimum_required(VERSION 3.16)
project(audio_collection_lab2 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(ENABLE_COVERAGE "Instrument the code for gcov coverage" OFF)

file(GLOB DOMAIN_SOURCES CONFIGURE_DEPENDS src/domain/*.cpp)
file(GLOB CLI_SOURCES CONFIGURE_DEPENDS src/cli/*.cpp)

add_library(audio_core STATIC ${DOMAIN_SOURCES} ${CLI_SOURCES})
target_include_directories(audio_core PUBLIC include)
if(MSVC)
  target_compile_options(audio_core PUBLIC /W4 /permissive- /utf-8)
else()
  target_compile_options(audio_core PUBLIC -Wall -Wextra -Wpedantic -Werror)
endif()

if(ENABLE_COVERAGE AND NOT MSVC)
  target_compile_options(audio_core PUBLIC --coverage -O0 -g)
  target_link_options(audio_core PUBLIC --coverage)
endif()

add_executable(audio_app src/main.cpp)
target_link_libraries(audio_app PRIVATE audio_core)

enable_testing()
file(GLOB TEST_SOURCES CONFIGURE_DEPENDS tests/*.cpp)
add_executable(audio_tests ${TEST_SOURCES})
target_link_libraries(audio_tests PRIVATE audio_core)
add_test(NAME audio_tests COMMAND audio_tests)

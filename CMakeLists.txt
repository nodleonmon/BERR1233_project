cmake_minimum_required(VERSION 3.15)
project(MyCurlProject CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Automatically find installed libcurl and nlohmann_json on any OS
find_package(CURL REQUIRED)
find_package(nlohmann_json REQUIRED)

add_executable(app 
    weather_main.cpp
    src/request_and_parse.cpp
    src/weather_sort.cpp
    include/request_and_parse.hpp
    tests/tests_api.cpp
    include/weather_sort.hpp
    include/weather_structs.hpp)

# Link the libraries automatically (replaces -lcurl)
target_include_directories(app PRIVATE include)
# target_link_libraries(app PRIVATE Raven)
target_link_libraries(app PRIVATE CURL::libcurl nlohmann_json::nlohmann_json)


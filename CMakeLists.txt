cmake_minimum_required(VERSION 3.15)
project(MyCurlProject CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Automatically find installed libcurl and nlohmann_json on any OS
find_package(CURL REQUIRED)
find_package(nlohmann_json REQUIRED)
find_package(raven REQUIRED)
# add_subdirectory(Raven)

add_executable(app 
    weather_main.cpp
    src/request_and_parse.cpp
    include/request_and_parse.hpp
    tests/tests_api.cpp
    include/weather_structs.hpp
    src/raven_testing.cpp)

# Link the libraries automatically (replaces -lcurl)
target_include_directories(app PRIVATE include)
target_include_directories(app PRIVATE Raven_Gui)
target_include_directories(app PRIVATE Raven/bindings/cpp)
target_link_libraries(app PRIVATE raven::raven)
target_link_libraries(app PRIVATE CURL::libcurl nlohmann_json::nlohmann_json)

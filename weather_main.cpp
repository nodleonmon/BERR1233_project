#include <iostream>
#include <nlohmann/json.hpp>
#include "include/request_and_parse.hpp"
#include "include/weather_structs.hpp"
#include "include/weather_searching.hpp"

using namespace std;


int main() {
    runWeatherSearchMenu();
    return 0;
}
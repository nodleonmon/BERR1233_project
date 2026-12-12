#include <iostream>
#include <nlohmann/json.hpp>
#include "include/request_and_parse.hpp"
#include "include/weather_structs.hpp"

using namespace std;

int main(){
    Weather data = fetchSpecificCurrentWeather();
    data.print();
    return 0;
}
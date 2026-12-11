#include <iostream>
#include <nlohmann/json.hpp>
#include "include/request_and_parse.hpp"

using namespace std;

int main(){
    nlohmann::json data = fetchCurrentWeather();
    cout << data.dump(4);
    return 0;
}
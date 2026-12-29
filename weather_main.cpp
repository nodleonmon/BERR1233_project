#include <iostream>
#include <nlohmann/json.hpp>
#include "include/request_and_parse.hpp"
#include "include/weather_structs.hpp"
#include "include/raven_testing.hpp"


using namespace std;
using json = nlohmann::json;

void HowToUseWeather(); //tutorial on how to use the Weather Class




int main(){
    
    // HowToUseWeather();

    test_the_main();
    
    return 0;
}


void HowToUseWeather(){
        //1. create a single object and populate with the Weather structure returned by the function
        // fetchSpecificCurrentWeather()
        Weather data = fetchSpecificCurrentWeather();
        data.print(); //you can print the content of the object using the builtin Weather::print() function
        
        
        //below is an example of a json with no relating json keys.
        json ex1 = json::parse(R"(
          {
            "pi": 3.141,
            "happy": true
          }
        )");
    
        //2. you can build an array with the datatype weather of objects and populate like so.
        //you can see an error of the object for e,pty_data[0] since there is no key relations and
        //the empty_data[0] gives an empty object but doesnt crash the program
        Weather empty_data[3] = { ex1 , fetchSpecificCurrentWeather()};
        
        empty_data[0].print();// you can print them like so 
        empty_data[1].print();
    }

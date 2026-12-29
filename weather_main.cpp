#include <iostream>
#include <nlohmann/json.hpp>
#include "include/request_and_parse.hpp"
#include "include/weather_structs.hpp"
#include "include/raven_testing.hpp"
#include "include/weather_sort.hpp" 
#include "include/weather_searching.hpp"

using namespace std;
using json = nlohmann::json;

void HowToUseWeather(); //tutorial on how to use the Weather Class
void weathersort(); //tutorial on how to use the WeatherSort Class



int main(){
    
    // HowToUseWeather();

    test_the_main();
    //  weathersort();
    runWeatherSearchMenu();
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


void weathersort(){
    WeatherSort list;
    list.loadSample();
    int choice = -1;

  while (choice != 0)
  {
      cout << "\n===== WEATHER APP =====\n"
          << "1. Morning weather\n2. Afternoon weather\n3. Night weather\n"
          << "4. Places by state\n5. Temperature\n6. Run tests\n0. Exit\nChoice: ";
      if (!(cin >> choice)) break;    // stops if a letter is typed

      if (choice == 1)      { list.sortMorning();     list.displayPeriod(0, "Morning weather"); }
      else if (choice == 2) { list.sortAfternoon();   list.displayPeriod(1, "Afternoon weather"); }
      else if (choice == 3) { list.sortNight();       list.displayPeriod(2, "Night weather"); }
      else if (choice == 4) { list.sortPBS();         list.displayByState(); }
      else if (choice == 5) { list.sortTemperature(); list.displayTemperature(); }
      else if (choice == 6) { test_the_main(); }
  }
}

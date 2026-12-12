#pragma once 
#include <string>
#include <nlohmann/json.hpp>
#include "weather_structs.hpp"

Weather fetchSpecificCurrentWeather();
nlohmann::json fetchAllCurrentWeather();
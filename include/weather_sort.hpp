
#pragma once
#include <string>
#include "weather_structs.hpp"
 
using namespace std;
 
class WeatherSort
{
    private:
        Weather data[100];  // Array to hold Weather records
        Weather temp[100];  // Temporary array for merge sort
        int count;
 
        int compareWeather(Weather a, Weather b, int mode);
        void merge(int left, int mid, int right, int mode); // Combine sort
        void mergeSort(int left, int right, int mode);      // Divide sort rec
 
    public:
        WeatherSort();
        void addWeather(Weather item);
        void loadSample();          // made-up records for test running
 
        void sortMorning();
        void sortAfternoon();
        void sortNight();
        void sortTemperature();     // hottest first
        void sortPBS();             // Sort place by state
 
        void displayPeriod(int period, string title);  // 0 morning, 1 afternoon, 2 night
        void displayByState();
        void displayTemperature();
        void showAllSorts();
};
 
#include <iostream>
#include <iomanip>
#include <string>
#include "../include/weather_sort.hpp"

using namespace std;

WeatherSort::WeatherSort()
{
    count = 0;
}

// Add record
void WeatherSort::addWeather(Weather item)
{
    if (count < 100)
    {
        data[count] = item;
        count++;
    }
}

void WeatherSort::loadSample()
{
    string rows[4][5] = {
        // place, state, morning, afternoon, night
        {"Kuantan",       "PAHANG",   "Tiada hujan", "Ribut petir", "Tiada hujan"},
        {"Sungai Petani", "KEDAH",    "Berjerebu",   "Hujan",       "Hujan"},
        {"Shah Alam",     "SELANGOR", "Hujan",       "Ribut petir", "Hujan"},
        {"Alor Setar",    "KEDAH",    "Tiada hujan", "Hujan",       "Ribut petir"}
    };
    float temperatures[4] = {30, 33, 32, 34};

    for (int i = 0; i < 4; i++)
    {
        Weather w;
        w.locationname = rows[i][0];
        w.locationrootname = rows[i][1];
        for (int p = 0; p < 3; p++)
        {
            w.weather.weather_forecasts[p] = rows[i][p + 2];
        }
        w.weather.max_temperature = temperatures[i];
        addWeather(w);
    }
}

// Returns 1 if a should come before (or stay with) b, otherwise 0
int WeatherSort::compareWeather(Weather a, Weather b, int mode)
{
    // 0 morning, 1 afternoon, 2 night
    if (mode <= 2 && a.weather.weather_forecasts[mode] != b.weather.weather_forecasts[mode])
    {
        return a.weather.weather_forecasts[mode] < b.weather.weather_forecasts[mode];
    }
    // state
    if (mode == 3 && a.locationrootname != b.locationrootname)
    {
        return a.locationrootname < b.locationrootname;
    }
    // temperature, hottest first
    if (mode == 4 && a.weather.max_temperature != b.weather.max_temperature)
    {
        return a.weather.max_temperature > b.weather.max_temperature;
    }
    // same value: order by place name
    return a.locationname <= b.locationname;
}

// Merge section
void WeatherSort::merge(int left, int mid, int right, int mode)
{
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right)
    {
        if (compareWeather(data[i], data[j], mode)) temp[k++] = data[i++];
        else temp[k++] = data[j++];
    }
    while (i <= mid) temp[k++] = data[i++];
    while (j <= right) temp[k++] = data[j++];

    for (int x = left; x <= right; x++) data[x] = temp[x];
}

// Merge sort algo
void WeatherSort::mergeSort(int left, int right, int mode)
{
    if (left < right)
    {
        int mid = left + (right - left) / 2;
        mergeSort(left, mid, mode);
        mergeSort(mid + 1, right, mode);
        merge(left, mid, right, mode);
    }
}

void WeatherSort::sortMorning()     { mergeSort(0, count - 1, 0); }
void WeatherSort::sortAfternoon()   { mergeSort(0, count - 1, 1); }
void WeatherSort::sortNight()       { mergeSort(0, count - 1, 2); }
void WeatherSort::sortPBS()         { mergeSort(0, count - 1, 3); }
void WeatherSort::sortTemperature() { mergeSort(0, count - 1, 4); }

void WeatherSort::displayPeriod(int period, string title)
{
    cout << "\n=== " << title << " ===\n";
    for (int i = 0; i < count; i++)
    {
        cout << left << setw(30) << data[i].weather.weather_forecasts[period]  //make the next item's column 30 characters wide
             << setw(22) << data[i].locationname << data[i].locationrootname << "\n"; //make the next item's column 22 characters wide
    }
}

// Call after sortPBS()
void WeatherSort::displayByState()
{
    cout << "\n=== Places sorted by state ===\n";
    for (int i = 0; i < count; i++)
    {
        if (i == 0 || data[i].locationrootname != data[i - 1].locationrootname)
        {
            cout << "\n" << data[i].locationrootname << "\n";
        }
        cout << "    " << data[i].locationname << "\n";
    }
}

void WeatherSort::displayTemperature()
{
    cout << "\n=== By temperature (hottest first) ===\n";
    for (int i = 0; i < count; i++)
    {
        cout << left << setw(22) << data[i].locationname << setw(18) << data[i].locationrootname
             << data[i].weather.max_temperature << "C\n";
    }
}

void WeatherSort::showAllSorts()
{
    sortMorning();     displayPeriod(0, "Sorted by morning weather");
    sortAfternoon();   displayPeriod(1, "Sorted by afternoon weather");
    sortNight();       displayPeriod(2, "Sorted by night weather");
    sortPBS();         displayByState();
    sortTemperature(); displayTemperature();
}
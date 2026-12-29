#include <cctype>
#include <iostream>
#include <string>
#include "../include/weather_searching.hpp"

using namespace std;

string toLowerSimple(string text) 
{
    string out = text;
    for (int i = 0; i < (int)out.size(); i++) 
    {
        out[i] = (char)tolower((unsigned char)out[i]);
    }
    return out;
}

SearchMatch linearSearchByLocationId(Weather items[], int count, string targetId) 
{
    SearchMatch result;
    result.matchCount = 0;
    result.comparisons = 0;
    result.foundIndex = -1;
    result.sortedGuardOk = 1;

    string needle = toLowerSimple(targetId);
    for (int i = 0; i < count; i++) 
    {
        result.comparisons++;
        if (toLowerSimple(items[i].locationid) == needle) 
        {
            result.foundIndex = i;
            result.indices[0] = i;
            result.matchCount = 1;
            return result;
        }
    }
    return result;
}

SearchMatch linearSearchByForecast(Weather items[], int count, int periodIndex, string keyword) 
{
    SearchMatch result;
    result.matchCount = 0;
    result.comparisons = 0;
    result.foundIndex = -1;
    result.sortedGuardOk = 1;

    if (periodIndex < 0 || periodIndex > 2) 
    {
        return result;
    }

    string needle = toLowerSimple(keyword);
    for (int i = 0; i < count; i++) 
    {
        result.comparisons++;
        string forecast = toLowerSimple(items[i].weather.weather_forecasts[periodIndex]);
        if (forecast.find(needle) != string::npos) 
        {
            if (result.matchCount < SEARCH_MAX_RESULTS) 
            {
                result.indices[result.matchCount] = i;
                result.matchCount++;
                if (result.foundIndex == -1) 
                {
                    result.foundIndex = i;
                }
            }
        }
    }
    return result;
}

void searchByLocationNameLinear(Weather items[], int count, string targetName) 
{
    string needle = toLowerSimple(targetName);
    int comparisons = 0;
    int found = 0;

    for (int i = 0; i < count; i++) 
    {
        comparisons++;
        if (toLowerSimple(items[i].locationname).find(needle) != string::npos) 
        {
            cout << "[" << i << "] " << items[i].locationid << " - "
                 << items[i].locationname << " (" << items[i].locationrootname << ")"
                 << " | Morning: " << items[i].weather.weather_forecasts[0]
                 << " | Max: " << items[i].weather.max_temperature << "C\n";
            found = 1;
        }
    }

    cout << "Comparisons: " << comparisons << "\n";
    if (found == 0) 
    {
        cout << "No matching location found.\n";
    }
}

void searchByStateLinear(Weather items[], int count, string targetState) 
{
    string needle = toLowerSimple(targetState);
    int comparisons = 0;
    int found = 0;

    for (int i = 0; i < count; i++) 
    {
        comparisons++;
        if (toLowerSimple(items[i].locationrootname).find(needle) != string::npos) 
        {
            cout << "[" << i << "] " << items[i].locationid << " - "
                 << items[i].locationname << " (" << items[i].locationrootname << ")"
                 << " | Morning: " << items[i].weather.weather_forecasts[0] << "\n";
            found = 1;
        }
    }

    cout << "Comparisons: " << comparisons << "\n";
    if (found == 0) 
    {
        cout << "No matching state found.\n";
    }
}

void printSearchMatches(Weather items[], SearchMatch result) 
{
    cout << "Comparisons: " << result.comparisons << " | Matches: " << result.matchCount << "\n";
    for (int i = 0; i < result.matchCount; i++) 
    {
        int idx = result.indices[i];
        cout << "[" << idx << "] " << items[idx].locationid << " - "
             << items[idx].locationname << " (" << items[idx].locationrootname << ")\n";
    }
}

void runWeatherSearchMenu() 
{
    Weather dummyData[9];

    dummyData[0].locationid = "Tn001";
    dummyData[0].locationname = "Alor Gajah";
    dummyData[0].locationrootname = "Melaka";
    dummyData[0].weather.weather_forecasts[0] = "Partly Cloudy";
    dummyData[0].weather.weather_forecasts[1] = "Rain";
    dummyData[0].weather.weather_forecasts[2] = "Fair";
    dummyData[0].weather.max_temperature = 32.0f;

    dummyData[1].locationid = "Jh001";
    dummyData[1].locationname = "Johor Bahru";
    dummyData[1].locationrootname = "Johor";
    dummyData[1].weather.weather_forecasts[0] = "Thunderstorms";
    dummyData[1].weather.weather_forecasts[1] = "Rain";
    dummyData[1].weather.weather_forecasts[2] = "Partly Cloudy";
    dummyData[1].weather.max_temperature = 34.0f;

    dummyData[2].locationid = "Tn012";
    dummyData[2].locationname = "Melaka Tengah";
    dummyData[2].locationrootname = "Melaka";
    dummyData[2].weather.weather_forecasts[0] = "Rain";
    dummyData[2].weather.weather_forecasts[1] = "Thunderstorms";
    dummyData[2].weather.weather_forecasts[2] = "Fair";
    dummyData[2].weather.max_temperature = 33.0f;

    dummyData[3].locationid = "Pg002";
    dummyData[3].locationname = "George Town";
    dummyData[3].locationrootname = "Pulau Pinang";
    dummyData[3].weather.weather_forecasts[0] = "Fair";
    dummyData[3].weather.weather_forecasts[1] = "Partly Cloudy";
    dummyData[3].weather.weather_forecasts[2] = "Rain";
    dummyData[3].weather.max_temperature = 35.0f;

    dummyData[4].locationid = "Sl004";
    dummyData[4].locationname = "Shah Alam";
    dummyData[4].locationrootname = "Selangor";
    dummyData[4].weather.weather_forecasts[0] = "Scattered Rain";
    dummyData[4].weather.weather_forecasts[1] = "Thunderstorms";
    dummyData[4].weather.weather_forecasts[2] = "Cloudy";
    dummyData[4].weather.max_temperature = 33.0f;

    dummyData[5].locationid = "Kd001";
    dummyData[5].locationname = "Alor Setar";
    dummyData[5].locationrootname = "Kedah";
    dummyData[5].weather.weather_forecasts[0] = "Fair";
    dummyData[5].weather.weather_forecasts[1] = "Scattered Rain";
    dummyData[5].weather.weather_forecasts[2] = "Partly Cloudy";
    dummyData[5].weather.max_temperature = 35.5f;

    dummyData[6].locationid = "Pk003";
    dummyData[6].locationname = "Ipoh";
    dummyData[6].locationrootname = "Perak";
    dummyData[6].weather.weather_forecasts[0] = "Partly Cloudy";
    dummyData[6].weather.weather_forecasts[1] = "Thunderstorms";
    dummyData[6].weather.weather_forecasts[2] = "Rain";
    dummyData[6].weather.max_temperature = 34.2f;

    dummyData[7].locationid = "Ph001";
    dummyData[7].locationname = "Kuantan";
    dummyData[7].locationrootname = "Pahang";
    dummyData[7].weather.weather_forecasts[0] = "Rain";
    dummyData[7].weather.weather_forecasts[1] = "Heavy Rain";
    dummyData[7].weather.weather_forecasts[2] = "Cloudy";
    dummyData[7].weather.max_temperature = 31.0f;

    dummyData[8].locationid = "Sw002";
    dummyData[8].locationname = "Kuching";
    dummyData[8].locationrootname = "Sarawak";
    dummyData[8].weather.weather_forecasts[0] = "Thunderstorms";
    dummyData[8].weather.weather_forecasts[1] = "Partly Cloudy";
    dummyData[8].weather.weather_forecasts[2] = "Fair";
    dummyData[8].weather.max_temperature = 32.8f;

    int total = 9;
    int choice = -1;

    while (choice != 0) 
    {
        cout << "\n=== Malaysia Weather Search (Linear Only) ===\n";
        cout << "1. Search by Location ID\n";
        cout << "2. Search by Location Name\n";
        cout << "3. Search by State\n";
        cout << "4. Search by Forecast Keyword\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) 
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input.\n";
            choice = -1;
            continue;
        }
        cin.ignore(10000, '\n');

        if (choice == 1) 
        {
            string targetId;
            cout << "Enter Location ID (e.g., Tn012): ";
            getline(cin, targetId);
            printSearchMatches(dummyData, linearSearchByLocationId(dummyData, total, targetId));
        } else if (choice == 2) 
        {
            string targetName;
            cout << "Enter Location Name (e.g., Melaka Tengah): ";
            getline(cin, targetName);
            searchByLocationNameLinear(dummyData, total, targetName);
        } else if (choice == 3) 
        {
            string targetState;
            cout << "Enter State (e.g., Melaka, Johor): ";
            getline(cin, targetState);
            searchByStateLinear(dummyData, total, targetState);
        } else if (choice == 4) 
        {
            int period = 0;
            string keyword;
            cout << "Period (0=Morning, 1=Afternoon, 2=Night): ";
            cin >> period;
            cin.ignore(10000, '\n');
            cout << "Enter forecast keyword (e.g., rain, thunder): ";
            getline(cin, keyword);
            printSearchMatches(dummyData, linearSearchByForecast(dummyData, total, period, keyword));
        } else if (choice == 0) 
        {
            cout << "Exiting search.\n";
        } else {
            cout << "Unknown option.\n";
        }
    }
}
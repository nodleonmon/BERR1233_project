#pragma once
#include <string>
#include "weather_structs.hpp"

using namespace std;

inline int SEARCH_MAX_RESULTS = 100;

struct SearchMatch {
    int indices[100];
    int matchCount;
    int comparisons;
    int foundIndex;
    int sortedGuardOk;
};

string toLowerSimple(string text);
int isSortedByLocationName(Weather items[], int count);

SearchMatch linearSearchByLocationId(Weather items[], int count, string targetId);
SearchMatch linearSearchByForecast(Weather items[], int count, int periodIndex, string keyword);
SearchMatch binarySearchByLocationName(Weather items[], int count, int isSortedFlag, string targetName);

void searchByLocationNameLinear(Weather items[], int count, string targetName);
void searchByStateLinear(Weather items[], int count, string targetState);
void printSearchMatches(Weather items[], SearchMatch result);

void runWeatherSearchMenu();
void runWeatherSearchMenu(Weather records[], int count);
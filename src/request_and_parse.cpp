#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <curl/curl.h>
#include <nlohmann/json.hpp>
#include "../include/weather_structs.hpp"
using namespace std;
using json = nlohmann::json;

//to do: 
//1. finish the new struct weather population at fetchCurrentWeather() 
//2. make the buildweather() to be dynamic with place and time.
//999. finish the tests.

//main functions are
//fetchCurrentWeather()

//how they work
// fetchcurrentweather -> buildurl -> fetchweather

//structs

struct URL{
    string URL_path;
    string filename;
};

//functions
json fetchAllCurrentWeather();
string testapi();
URL buildURL();
json fetchWeather(URL requestURL);
Weather fetchSpecificCurrentWeather();
bool downloadToFile(const string& url, const string& filename);

string testapi(string token){
    string url = "https://api.met.gov.my/v2.1/data?datasetid=FORECAST&datacategoryid=GENERAL&locationid=LOCATION:237&start_date=2026-12-12&end_date=2026-12-12";
    
    CURL* curl = curl_easy_init();

    if (!curl) return "false";
    struct curl_slist* headers = nullptr;
    string authHeader = "Authorization: METToken " + token;
    headers = curl_slist_append(headers, authHeader.c_str());
    headers = curl_slist_append(headers, "Accept: application/json");

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers); // 2. Attach headers to request
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);

    CURLcode res = curl_easy_perform(curl);

    // 3. Clean up headers, file, and curl handle
    curl_slist_free_all(headers);

    return "not_implemented yet";
}

URL buildURL(){
    
    string url = "https://api.met.gov.my/v2.1/data?datasetid=FORECAST&datacategoryid=GENERAL&locationid=LOCATION:237&start_date=2026-12-12&end_date=2026-12-12";
    

    string filename = "response.json";
    
    URL completeURL = {url, filename};
    
    // if (downloadToFile(url, filename, apiToken)) {
        
    // } else {
    //     cerr << "Failed to download JSON.\n";
    // }
    
    return completeURL;
}

json fetchWeather(URL requestURL){
    if(downloadToFile(requestURL.URL_path, requestURL.filename )){
        ifstream jsonFileStream(requestURL.filename);

        json data = json::parse(jsonFileStream);

        return data;

    }else{
        json j = R"({"status":"failed at downloadtofile"})";
        return j;
    }

}

Weather fetchSpecificCurrentWeather(){


    URL completeURL = buildURL();

    json j_result = fetchWeather(completeURL);

    Weather currentWeather(j_result);

    return currentWeather;
}

bool downloadToFile(const string& url, const string& filename) {
    string token;

    ifstream MyReadFile("APItoken.txt");

    getline(MyReadFile, token);


    CURL* curl = curl_easy_init();
    if (!curl) return false;

    FILE* fp = fopen(filename.c_str(), "wb");
    if (!fp) {
        curl_easy_cleanup(curl);
        return false;
    }

    // 1. Build the custom headers list
    struct curl_slist* headers = nullptr;
    string authHeader = "Authorization: METToken " + token;
    headers = curl_slist_append(headers, authHeader.c_str());
    headers = curl_slist_append(headers, "Accept: application/json");

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers); // 2. Attach headers to request
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

    CURLcode res = curl_easy_perform(curl);

    // 3. Clean up headers, file, and curl handle
    curl_slist_free_all(headers);
    fclose(fp);
    curl_easy_cleanup(curl);

    return (res == CURLE_OK);
}


// int main() {
//     // string tokenFile;

//     // ifstream MyReadFile("APItoken.txt");

//     // getline(MyReadFile, tokenFile);



//     // string url = "https://api.met.gov.my/v2.1/data?datasetid=FORECAST&datacategoryid=GENERAL&locationid=LOCATION:237&start_date=2026-12-12&end_date=2026-12-12";
//     // string apiToken = tokenFile;

//     // string filename = "response.json";
    
//     // if (downloadToFile(url, filename,)) {
//     //     ifstream fileStream(filename);
//     //     json data = json::parse(fileStream);
        
        
//     //     cout << data.dump(4) << "\n";
//     // } else {
//     //     cerr << "Failed to download JSON.\n";
//     // }
    
//     return 0;
// }

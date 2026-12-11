#include <iostream>
#include <fstream>
#include <cstdio>
#include <string>
#include <curl/curl.h>
#include <nlohmann/json.hpp>
using namespace std;
using json = nlohmann::json;

bool downloadToFile(const string& url, const string& filename, const string& token) {
    CURL* curl = curl_easy_init();
    if (!curl) return false;

    FILE* fp = fopen(filename.c_str(), "wb");
    if (!fp) {
        curl_easy_cleanup(curl);
        return false;
    }

    // 1. Build the custom headers list
    struct curl_slist* headers = nullptr;
    string authHeader = "Authorization: METToken " + token; // Remove "Bearer " if your API expects a raw key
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

int main() {
    string tokenFile;

    ifstream MyReadFile("APItoken.txt");

    getline(MyReadFile, tokenFile);



    string url = "https://api.met.gov.my/v2.1/data?datasetid=FORECAST&datacategoryid=GENERAL&locationid=LOCATION:237&start_date=2026-12-12&end_date=2026-12-12";
    string apiToken = tokenFile;

    string filename = "response.json";
    
    if (downloadToFile(url, filename, apiToken)) {
        ifstream fileStream(filename);
        json data = json::parse(fileStream);
        
        
        cout << data.dump(4) << "\n";
    } else {
        cerr << "Failed to download JSON.\n";
    }
    
    return 0;
}

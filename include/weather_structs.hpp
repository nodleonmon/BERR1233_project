#pragma once
#include <iostream>
#include <string>
#include <nlohmann/json.hpp>

using namespace std;
using json = nlohmann::json;

struct coordinates{
    double latitude = 0;
    double longitude = 0;
};

struct weather_struct{
    string date = "N/A";
    string weather_forecasts[3] = {"N/A", "N/A", "N/A"}/*FGM, FGA, FGN*/;
    float max_temperature = 0;
    float min_temperature = 0;
    struct significant_weather{
        string type = "N/A";
        string during[3] = {"N/A", "N/A", "N/A"}/*FGM, FGA, FGN*/;
    };
    significant_weather significant_weather;
};

class Weather{
    public:
        Weather() = default;
        Weather(json J);    
        int print();
        string locationid = "N/A";
        string locationname  = "N/A";
        string locationrootid  = "N/A";
        string locationrootname  = "N/A";
        coordinates coordinates;
        weather_struct weather;
};



inline Weather::Weather(json J){

    try{

        string weather_forecast[3];
        double max_temperature = 0;
        double min_temperature = 0;
        string sig_weather[3]; 
        string sig_weather_type = "";
    
        int i = 0;
        for( const auto& forecasts : J["results"]){
            if (forecasts["datatype"] == "FGM" || forecasts["datatype"] == "FGA" || forecasts["datatype"] == "FGN") {
                weather_forecast[i] = forecasts["value"];
            }
            else if (forecasts["datatype"] == "FMAXT"){
                max_temperature = forecasts["value"];            
            }
            else if (forecasts["datatype"] == "FMINT"){
                min_temperature = forecasts["value"];
            }
            else if (forecasts["datatype"] == "FSIGW"){
                sig_weather_type = forecasts["attributes"]["code"]; 
                sig_weather[0] = (forecasts["attributes"]["when"].contains("Morning")) ? "Morning" : "none";
                sig_weather[1] = (forecasts["attributes"]["when"].contains("Afternoon")) ? "Afternoon" : "none";
                sig_weather[2] = (forecasts["attributes"]["when"].contains("Night")) ? "Night" : "none";
            }
            i++;
        } 
    
        locationid = J["results"][0]["locationid"];
        locationname = J["results"][0]["locationname"];
        locationrootid = J["results"][0]["locationrootid"];
        locationrootname = J["results"][0]["locationrootname"];
        coordinates.latitude = J["results"][0]["latitude"];
        coordinates.longitude = J["results"][0]["longitude"];
        weather.date = J["results"][0]["date"];
    
        weather.weather_forecasts[0] = weather_forecast[0];
        weather.weather_forecasts[1] = weather_forecast[1];
        weather.weather_forecasts[2] = weather_forecast[2];
    
        weather.max_temperature = max_temperature;
        weather.min_temperature = min_temperature;
        weather.significant_weather.type = sig_weather_type;
        weather.significant_weather.during[0] = sig_weather[0];
        weather.significant_weather.during[1] = sig_weather[1]; 
        weather.significant_weather.during[2] = sig_weather[2];
    }
    catch(const nlohmann::json::exception& e){
        cerr<< "[JSON ERROR] maybe there is a key missing in the json? err = "<< e.what() << endl;
    }
    catch(const exception& e){
        cerr<< "[EXCEPTION] "<< e.what() << endl;
    }
};

inline int Weather::print(){
    try{

        cout<<"locationid : "<<locationid << "\n";
        cout<<"locationname : "<<locationname << "\n";
        cout<<"locationrootid : "<<locationrootid << "\n";
        cout<<"locationrootname : "<<locationrootname<<"\n";
        cout<<"coordinates : { \n\t" << coordinates.latitude << "\n\t " << coordinates.longitude << " }\n";
        cout<<"date : " << weather.date<<"\n";
        cout<<"weather : {\n";
        cout<<"\tweather_forecast : [\n\t";
        cout<<"\b\b";// for some reason it wont indent properly
        for(int x = 0; x < 3; x++){
            cout<<"\t\t\t "<<x<<" | "<<weather.weather_forecasts[x]<<"\n";
        }
        cout<<"\t]\n";
        cout<<"\tmax_temperature : "<< weather.max_temperature<<"\n";
        cout<<"\tmin_temperature : "<< weather.min_temperature<<"\n";
        cout<<"\tsignificant_weather : {\n";
        cout<<"\t\ttype : "<<weather.significant_weather.type<<"\n";
        cout<<"\t\tduring : [\n";
        cout<<"\b"; // again for some reason it wont indent properly
        for(int x = 0; x < 3; x++){
            cout<<"\t\t "<<x<<" | "<<weather.significant_weather.during[x]<<"\n";
        }
        cout<<"\t\t]\n";
        cout<<"\t}\n";
        cout<<"}\n";
    
        return 0;
    }
    catch(const exception& e){
        cerr<<"[EXCEPTION] cannot print because "<<e.what()<<endl; 
        return -1;
    }
    return -2;
};
#include <iostream>
#include <raven.hpp>
#include <string>

using namespace std;


void test_function(Rid status_label, string test_string){
    string msg = string("Fetching weather for: ") + (test_string);
    Rlabel_set_text(status_label, msg.c_str());
}

// void test_function(Rid status_label, Rid city_input){
//     const char* city = Rtext_input_get_text(city_input);
//     string msg = string("Fetching weather for: ") + (city && *city ? city : "unknown");
//     Rlabel_set_text(status_label, msg.c_str());
// }


int test_the_main(){
    if (!raven::init(R_BACKEND_DEFAULT))
    {
        return 1;
    }
    
    Rid window = Rwindow_create_from_xml_file("Raven_Gui/main.xml");

    Rid status_label = Rwidget_find(window, "label_name");
    Rid city_input = Rwidget_find(window, "test_button_name");

    raven::action_bind("test_function", [=](Rid sender, const char* action){
        test_function(status_label, "test a string");
    });
    // raven::action_bind("test_function", [=](Rid sender, const char* action){
    //     test_function(status_label, city_input);
    // });

    raven::action_bind("quit_app", [](Rid sender, const char* action){
        raven::quit(0);
    });

    while(raven::wait_frame(-1.0)){}

    raven::shutdown();

    return 0;
}
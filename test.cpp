#include <iostream>

class Item {
public:
    bool is_in_array;

    // Constructor defaults to false (single object)
    Item(bool in_array = false) : is_in_array(in_array) {
        if (is_in_array) {
            std::cout << "Created as part of an array\n";
        } else {
            std::cout << "Created as a single object\n";
        }
    }
};

int main() {
    Item single;                           // is_in_array = false
    Item arr[3] = { true, true, true };    // is_in_array = true for each
}
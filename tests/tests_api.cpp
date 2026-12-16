#include <iostream>
#include <cassert>
#include <fstream>
#include "../include/request_and_parse.hpp"

// void testReadApiToken() {
//     // Create a temporary dummy token file
//     std::ofstream out("dummy_token.txt");
//     out << "test_secret_123";
//     out.close();

//     std::string result = readApiToken("dummy_token.txt");
//     assert(result == "test_secret_123"); // Fails loudly if not equal

//     std::remove("dummy_token.txt");n
//     std::cout << "[PASS] testReadApiToken\n";
// }


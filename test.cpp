#include <iostream>
#include <fstream>
#include <string>

using namespace std;


int main(){

    string myText;

  // Read from the text file
  ifstream MyReadFile("APItoken.txt");

  // Use a while loop together with the getline() function to read the file line by line
  getline (MyReadFile, myText);
    // Output the text from the file
    cout << myText;
    cout << "test if this works";

  // Close the file
  MyReadFile.close();

    return 0;
}
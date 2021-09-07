// This is the CPP file you will edit and turn in.
// Also remove these comments here and add your own.
// TODO: remove this comment header

#include <iostream>
#include "grid.h"
#include "lifeutil.h"
#include <string>
#include <fstream>

using namespace std;
int main() {

    // TODO: Finish the program!
	cout << "enter a filename pliss" << endl;
    string fileName;
	cin >> fileName;

	cout << fileName << endl;

	
    ifstream inputFile;
	inputFile.open(fileName);
	string line;
	while (getline(inputFile, line)) {
		cout << line << endl;
	}
    inputFile.close();;
    
    cout << "Have a nice Life! "  << endl;
    return 0;
}

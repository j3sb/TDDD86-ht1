#include <map>
#include <string>
#include <iostream>
#include <cstring>

using namespace std;
map<string, string> dict;

void init()
{
	dict = map<string, string>();
	string english, key;
	string line;
	while (getline(cin, line) && line != "")
	{
		int index = line.find(" ");
		english = line.substr(0, index);
		key = line.substr(index + 1, line.size() - 1);
		dict[key] = english;
		//cout << "got " << key << english << endl;
	}
}

int main(void)
{

	init();
	//cout << "end of init" << endl;
	string word;
	while (cin >> word)
	{
		string output = dict[word];
		if(output == ""){
			output = "eh";
		}
		cout << output << endl;
	}
}
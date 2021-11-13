#include <unordered_map>
#include <string>
#include <iostream>

using namespace std;

int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	unordered_map<string, string> dict = unordered_map<string, string>();
	string line;
	while (getline(cin, line) && line != "")
	{
		int index = line.find(" ");
		dict[line.substr(index + 1, line.size() - 1)] = line.substr(0, index);
	}

	string word;
	string output;
	while (getline(cin, word))
	{
		output = dict[word];
		if (output == "")
		{
			cout << "eh\n";
			continue;
		}
		cout << output << '\n';
	}
	cout << endl;
}
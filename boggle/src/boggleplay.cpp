// handles one game of boggle

#include <cstdlib>
#include <iostream>
#include <iomanip>
#include <sstream>
#include "Boggle.h"
#include "bogglemain.h"
#include "strlib.h"
#include "lexicon.h"
#include <algorithm>

using namespace std;

vector<string> getHumanInput(const Boggle &boggle);

Lexicon dictionary = Lexicon("EnglishWords.dat");

// prints in a nice looking way a vector of strings
void print(vector<string> vector)
{
	cout << "{";
	for (string word : vector)
	{
		cout << word << ", ";
	}
	cout << "}" << endl;
}

// calculates the score of a player
int calcScore(vector<string> inputs)
{
	int sum = 0;
	for(string input: inputs)
	{
		sum += input.size() - 3;
	}
	return sum;
}

/*
 * Plays one game of Boggle using the given boggle game state object.
 */
void playOneGame(Boggle &boggle)
{
	boggle.setupBoard();
	boggle.show();

	// get human input (we shoudl add a captcha)
	vector<string> human_input = getHumanInput(boggle);

	for (string &input : human_input)
	{
		transform(input.begin(), input.end(), input.begin(), ::toupper);
	}

	cout << "You found: ";
	print(human_input);
	cout << human_input.size() << " words" << endl;

	int human_score = calcScore(human_input);
	cout << "your score: " << human_score;

	vector<string> cpu_input = boggle.getAllPossibleWords(human_input, dictionary);

	cout << endl
		 << "I found: ";
	print(cpu_input);
	cout << cpu_input.size() << " words!!!" << endl;
	int cpu_score = calcScore(cpu_input);
	cout << "my score: " << cpu_score << endl;;

	if(human_score < cpu_score){

	cout << "I win >:^)" << endl;
	}else{
		cout << "you cheater you won" << endl;
	}
}

// asks for input from the human and verify if it is possible
vector<string> getHumanInput(const Boggle &boggle)
{
	cout << "Enter a word with minimum length 4 or press ENTER to end your turn: " << endl;

	vector<string> answers;

	string line;
	getline(cin, line); // wtf is that but it works (-:
	while (getline(cin, line) && line != "")
	{
		// cout << "what dude " << line << endl;
		// is length okay?
		// is word already taken?
		// is word english
		if (line.size() >= boggle.MIN_WORD_LENGTH &&
			find(answers.begin(), answers.end(), line) == answers.end() &&
			dictionary.contains(line))
		{
			// cout << "word exists in lexicon " << endl;
			// is word possible? **
			if (boggle.isWordPossible(line))
			{
				// add to answers
				answers.push_back(line);
				// cout << "added " << line << endl;
			}
		}
		cout << "your words: ";
		print(answers);
		cout << "you're are score: " << calcScore(answers) << endl;
		boggle.show();
	}

	return answers;
}

/*
 * Erases all currently visible text from the output console.
 */
void clearConsole()
{
#if defined(_WIN32) || defined(_WIN64)
	std::system("CLS");
#else
	// assume POSIX
	std::system("clear");
#endif
}

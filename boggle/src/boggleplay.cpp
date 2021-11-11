// You will edit and turn in this CPP file.
// Also remove these comments here and add your own.
// TODO: remove this comment header and replace with your own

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

/*
 * Plays one game of Boggle using the given boggle game state object.
 */
void playOneGame(Boggle &boggle)
{
	boggle.setupBoard();
	boggle.show();

	// get human input (we shoudl add a captcha)
	vector<string> human_input = getHumanInput(boggle);
}

vector<string> getHumanInput(const Boggle &boggle)
{
	cout << "Enter a word with minimum length 4 or press ENTER to end your turn: " << endl;

	vector<string> answers;

	string line;
	getline(cin, line); // wtf is that but it works (-:
	while (getline(cin, line) && line != "")
	{
		cout << "what dude " << line << endl;
		// is length okay?
		// is word already taken?
		// is word english
		if (line.size() >= boggle.MIN_WORD_LENGTH &&
			find(answers.begin(), answers.end(), line) == answers.end() &&
			dictionary.contains(line))
		{
			
			// is word possible? **
			if (boggle.isWordPossible(line))
			{
				// add to answers
				answers.push_back(line);
				cout << "added " << line << endl;
			}
		}
	}

	cout << "ok dude" << endl;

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

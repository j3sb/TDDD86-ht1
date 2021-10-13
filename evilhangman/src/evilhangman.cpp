// alges694 och jonbo278
// Playes a game of hangman against the computer where the computer
// finds the word furthest from your guesses letter
#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <map>
using namespace std;

void gameTick(vector<string> &wordlist, vector<char> &guesses, unsigned int &maxGuesses, const bool &debug, bool &gameEnded);
unsigned int chooseWordSize(const vector<string> dictionary[]);
void printVector(const vector<string> &vect);
void printVector(const vector<char> &vect);
string guessToString(string &word, const vector<char> &guesses);
void partitioning(vector<string> &wordlist, char &guess, const vector<char> &guesses);
int partitioningGuesses(const vector<string> &wordlist, const vector<char> &guesses);
void playGame();
#define FILENAME "di.txt"
#define MAXWORDSIZE 29
const string ALPHABET = "abcdefghijklmnopqrstuvwxyz";

int main()
{
	char answer = 'y';
	while (answer == 'y')
	{
		playGame();
		cout << "do you want to play again? [y]es [n]o" << endl;
		cin >> answer;
	}

	cout << "adjö staben" << endl;
	return 0;
}

// Initiates a new game of hangman
void playGame()
{
	cout << "Welcome to Hangman." << endl;
	ifstream inputFile;
	inputFile.open(FILENAME);
	string line;
	// vector[0] -> l = 1, vector[1] -> l = 2...
	// max word size in dictionary.txt is 29
	vector<string> dictionary[MAXWORDSIZE];
	while (getline(inputFile, line))
	{
		dictionary[line.size() - 1].push_back(line);
	}

	inputFile.close();

	unsigned int wordLength = chooseWordSize(dictionary);

	unsigned int maxGuesses;
	cout << "choose the max amount of guesses" << endl;
	cin >> maxGuesses;

	bool debug;
	cout << "You wanna see the length of the stuff in the worldlist maybe? [1]yep, [0]nope: " << endl;
	cin >> debug;

	vector<char> guesses;
	bool gameEnded = false;
	while (!gameEnded)
	{
		gameTick(dictionary[wordLength - 1], guesses, maxGuesses, debug, gameEnded);
	}
}

// Shows the guesses and ask for the next one
void gameTick(vector<string> &wordlist, vector<char> &guesses, unsigned int &maxGuesses, const bool &debug, bool &gameEnded)
{
	cout << "Guesses left: " << maxGuesses << endl;
	cout << "Guesses: ";
	printVector(guesses);
	cout << "Game: ";
	string foundLetters = guessToString(wordlist[0], guesses);
	cout << foundLetters << endl;

	if (foundLetters.find("-") == std::string::npos)
	{
		cout << "You win >:(" << endl;
		gameEnded = true;
	}
	else
	{
		// make a guess
		string currentGuess;
		while (
			(currentGuess.size() != 1 || find(guesses.begin(), guesses.end(), currentGuess[0]) != guesses.end()) ||
			ALPHABET.find(currentGuess) == string::npos)
		{
			cout << "Enter ONE new guess: " << endl;
			cin >> currentGuess;
		}
		guesses.push_back(currentGuess[0]);

		partitioning(wordlist, currentGuess[0], guesses);
		// remove guess if wrong letter has been guessed
		if (find(wordlist[0].begin(), wordlist[0].end(), currentGuess[0]) == wordlist[0].end())
		{
			maxGuesses--;
		}
		if (maxGuesses == 0)
		{
			gameEnded = true;
			cout << "You lost >:) hehe" << endl;
		}
		else
		{
			if (debug)
			{
				cout << "size of wordlist: " << wordlist.size() << endl;
				printVector(wordlist);
			}
		}
	}
}

// searches for the biggest vector with the guesses char in the same position
// as the words in wordlist, sets wordlist to the new vector
void partitioning(vector<string> &wordlist, char &guess, const vector<char> &guesses)
{

	map<string, vector<string>> partitions;

	for (int i = 0; i < wordlist.size(); i++)
	{

		// create key
		string key = "";
		for (int j = 0; j < wordlist[i].size(); j++)
		{
			if (wordlist[i][j] == guess)
			{

				key += to_string(j);
			}
		}

		// if key already exists, push else create new
		auto partition = partitions.find(key);
		if (partition != partitions.end())
		{

			partition->second.push_back(wordlist[i]);
		}
		else
		{
			partitions[key] = {wordlist[i]};
		}
	}

	unsigned int partitionBest = 0;
	string partitionKey;
	// find worst partition
	for (auto it = partitions.begin(); it != partitions.end(); ++it)
	{
		int partitionsSmallest = partitioningGuesses(it->second, guesses);
		// keep biggest worstcase partition and if equal keep the biggest partition out of the 2
		if ((partitionsSmallest > partitionBest) ||
			(partitionsSmallest == partitionBest && partitions[it->first].size() > partitions[partitionKey].size()))
		{
			partitionBest = partitionsSmallest;
			partitionKey = it->first;
		}
	}
	// partition the partitions x times

	// int partitioningGuesses(partions[i]) -> size av den minsta partition

	// get best worst case scenario

	wordlist = partitions[partitionKey];

	// get biggest partition
	/*
	wordlist = {};
	for (auto it = partitions.begin(); it != partitions.end(); ++it)
	{
		if (it->second.size() > wordlist.size())
		{
			wordlist = it->second;
		}
	}
	*/
}


// returns the biggest partition that is the result of the guess that made the smallest partition
int partitioningGuesses(const vector<string> &wordlist, const vector<char> &guesses)
{
	map<string, vector<string>> partitions;
	int smallestBiggestParitition = -1;
	for (const char &letter : ALPHABET)
	{
		// only check letters that haven't been tryied yet
		if (find(guesses.begin(), guesses.end(), letter) == guesses.end())
		{
			partitions.clear();
			//cout << "partitioning ";
			//printVector(wordlist);
			//cout << " with letter " << letter << endl;
			for (int i = 0; i < wordlist.size(); i++)
			{

				// create key
				string key = string(1, letter);
				for (int j = 0; j < wordlist[i].size(); j++)
				{
					if (wordlist[i][j] == letter)
					{

						key += to_string(j);
					}
				}

				// if key already exists, push else create new
				auto subPartition = partitions.find(key);
				if (subPartition != partitions.end())
				{

					subPartition->second.push_back(wordlist[i]);
				}
				else
				{
					partitions[key] = {wordlist[i]};
				}
			}

			// find biggest and then save if smallest
			unsigned int partitionWorst = 0; // -1 to set to max value
											 // find smallest
			for (auto it = partitions.begin(); it != partitions.end(); ++it)
			{
				if (it->second.size() > partitionWorst)
				{
					partitionWorst = it->second.size();
				}
			}
			if (partitionWorst < smallestBiggestParitition)
			{
				//cout << letter << " has worst with " << partitionWorst << endl;
				smallestBiggestParitition = partitionWorst;
			}
		}
	}

	//cout << "worst: " << smallestBiggestParitition << endl;

	return smallestBiggestParitition;
}

// return the string to be printed in the terminal from the from a word and the already done guesses
string guessToString(string &word, const vector<char> &guesses)
{
	string temp = "";
	bool token = false;
	for (char &c : word)
	{
		for (vector<char>::const_iterator it = guesses.cbegin(); it != guesses.cend(); ++it)
		{
			if (c == *it)
			{
				temp += c;
				token = true;
			}
		}
		if (!token)
		{
			temp += "-";
		}
		token = false;
	}
	return temp;
}

// asks the user to choose the length of the word for the game
unsigned int chooseWordSize(const vector<string> dictionary[])
{
	unsigned int wordLength;
	cout << "choose a word length" << endl;
	cin >> wordLength;
	if (wordLength > MAXWORDSIZE)
	{
		cout << "word is too long" << endl;
		return chooseWordSize(dictionary);
	}
	else if (dictionary[wordLength - 1].size() > 0)
	{
		return wordLength;
	}
	else
	{
		cout << "there are no words of length " << wordLength << endl;
		return chooseWordSize(dictionary);
	}
	cout << "wtf men how" << endl;
	return chooseWordSize(dictionary);
}

// prints a vector with strings in it
void printVector(const vector<string> &vect)
{
	cout << "{";
	for (vector<string>::const_iterator it = vect.cbegin(); it != vect.cend(); ++it)
	{
		cout << *it << ",";
	}
	cout << "}" << endl;
}

// prints a vector with chars in it
void printVector(const vector<char> &vect)
{
	for (vector<char>::const_iterator it = vect.cbegin(); it != vect.cend(); ++it)
	{
		cout << *it << ",";
	}
	cout << endl;
}
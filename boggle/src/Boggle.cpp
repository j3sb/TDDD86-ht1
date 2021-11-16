// handles the boggle board and computations on it.

#include <sstream>
#include "Boggle.h"
#include "random.h"
#include "shuffle.h"
#include "strlib.h"

using namespace std;

static const int NUM_CUBES = 16;   // the number of cubes in the game
static const int CUBE_SIDES = 6;   // the number of sides on each cube
static string CUBES[NUM_CUBES] = { // the letters on all 6 sides of every cube
	"AAEEGN", "ABBJOO", "ACHOPS", "AFFKPS",
	"AOOTTW", "CIMOTU", "DEILRX", "DELRVY",
	"DISTTY", "EEGHNW", "EEINSU", "EHRTVW",
	"EIOSST", "ELRTTY", "HIMNQU", "HLNNRZ"};

static const string alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

// static const vector<pair<int, int>> defaultActive = {pair<int, int>}

//checks if input is of correct length and is in alphabet
bool isInputCorrect(const string &input)
{
	if (input.size() != 16)
	{
		return false;
	}

	for (char c : input)
	{
		if (find(alphabet.begin(), alphabet.end(), c) == alphabet.end())
		{
			return false;
		}
	}
	return true;
}

// Initializes a random board or a custom board
void Boggle::setupBoard()
{
	board.clear();
	// initialize with dummy data
	board = {
		{'1', '2', '3', '4'},
		{'5', '6', '7', '8'},
		{'9', '0', '-', '.'},
		{',', '*', '#', '&'}};

	// manual input
	cout << "do you want to manually enter a board? [y/n]" << endl;
	char input;
	cin >> input;
	if (input == 'y')
	{

		string board_input;
		while (!isInputCorrect(board_input))
		{
			cout << "enter board (16 char): " << endl;
			cin >> board_input;
			transform(board_input.begin(), board_input.end(), board_input.begin(), ::toupper);
		}

		for (int i = 0; i < board_input.size(); i++)
		{
			board[i / BOARD_SIZE][i % BOARD_SIZE] = board_input[i];
		}

		return;
	}

	// random input
	shuffle(CUBES, NUM_CUBES);
	for (int i = 0; i < NUM_CUBES; i++)
	{
		string &cube = CUBES[i];
		int index = randomInteger(0, CUBE_SIDES - 1);
		board[i / BOARD_SIZE][i % BOARD_SIZE] = cube[index];
	}
}

// displays the board in console
void Boggle::show() const
{
	for (vector<char> line : board)
	{
		for (char letter : line)
		{
			cout << letter;
		}
		cout << endl;
	}
}

// returns all neighbours to a cell
vector<pair<int, int>> Boggle::getNeighbours(const int &x, const int &y) const
{
	vector<pair<int, int>> neighbours;
	for (int i = -1; i <= 1; i++)
	{
		int indexi = y + i;
		if (indexi >= 0 && indexi < BOARD_SIZE)
		{
			for (int j = -1; j <= 1; j++)
			{
				int indexj = x + j;
				if (indexj >= 0 && indexj < BOARD_SIZE)
				{
					neighbours.push_back(pair<int, int>(indexj, indexi));
				}
			}
		}
	}
	return neighbours;
}

// returns the value of cell
char Boggle::getCell(const int &x, const int &y) const
{
	return board[y][x];
}

// initializes the recursive of words
bool Boggle::isWordPossible(const string &word) const
{
	string upper_word = word;
	transform(upper_word.begin(), upper_word.end(), upper_word.begin(), ::toupper);
	vector<pair<int, int>> activeCells;
	vector<pair<int, int>> markedCells;
	for (int y = 0; y < board.size(); y++)
	{
		for (int x = 0; x < board.size(); x++)
		{
			activeCells.push_back(pair<int, int>(x, y));
		}
	}
	return isWordPossible(upper_word, activeCells, markedCells);
}

// checks if a word is possible
bool Boggle::isWordPossible(const string &word, const vector<pair<int, int>> &activeCells, vector<pair<int, int>> &markedCells) const
{
	char c = word[0];

	// cout << "searching letter " << c << endl;
	// cout << "active cells: ";
	// print(activeCells);
	// cout << "marked cells: ";
	// print(markedCells);

	if (word.size() == 1)
	{
		for (pair<int, int> cell : activeCells)
		{
			// cout << c << "=?" << getCell(cell.first, cell.second) << endl;
			if (getCell(cell.first, cell.second) == c && find(markedCells.begin(), markedCells.end(), cell) == markedCells.end())
			{
				return true;
			}
		}
		// cout << "not found :(" << endl;
		return false;
	}
	else
	{
		for (pair<int, int> cell : activeCells)
		{
			// cout << c << "=?" << getCell(cell.first, cell.second) << endl;
			if (getCell(cell.first, cell.second) == c &&
				find(markedCells.begin(), markedCells.end(), cell) == markedCells.end())
			{
				// cout << "found letter " << c << " at " << cell.first << " - " << cell.second << endl;
				markedCells.push_back(cell);

				string newWord = word.substr(1, word.size() - 1);
				if (isWordPossible(newWord,
								   getNeighbours(cell.first, cell.second),
								   markedCells))
				{
					return true;
				}

				markedCells.pop_back();
			}
		}
		// cout << "not found :/" << endl;
		return false;
	}
}

// finds all possible words on the board
vector<string> Boggle::getAllPossibleWords(const vector<string> &exceptions, const Lexicon &dictionary) const
{

	vector<pair<int, int>> activeCells;
	vector<pair<int, int>> markedCells;
	vector<string> found_words;
	for (int y = 0; y < board.size(); y++)
	{
		for (int x = 0; x < board.size(); x++)
		{
			activeCells.push_back(pair<int, int>(x, y));
		}
	}
	string prefix = "";
	getAllPossibleWords(prefix, found_words, activeCells, markedCells, dictionary);

	for (string exception : exceptions)
	{
		auto word = find(found_words.begin(), found_words.end(), exception);;
		if (word != found_words.end())
		{
			found_words.erase(word);
		}
	}

	return found_words;
}

// finds all possible words on the board
void Boggle::getAllPossibleWords(const string &prefix, vector<string> &found_words, const vector<pair<int, int>> &activeCells, vector<pair<int, int>> &markedCells, const Lexicon &dictionary) const
{
	if (prefix.size() >= 4 && dictionary.contains(prefix) && find(found_words.begin(), found_words.end(), prefix) == found_words.end())
	{
		found_words.push_back(prefix);
	}

	for (pair<int, int> cell : activeCells)
	{
		if (find(markedCells.begin(), markedCells.end(), cell) == markedCells.end())
		{
			string new_prefix = prefix + getCell(cell.first, cell.second);

			if (dictionary.containsPrefix(new_prefix))
			{
				markedCells.push_back(cell);
				getAllPossibleWords(new_prefix, found_words, getNeighbours(cell.first, cell.second), markedCells, dictionary);
				markedCells.pop_back();
			}
		}
	}
}
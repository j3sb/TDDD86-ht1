// This is the .cpp file you will edit and turn in.
// We have provided a minimal skeleton for you,
// but you must finish it as described in the spec.
// Also remove these comments here and add your own.
// TODO: remove this comment header and replace it with your own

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

// static const vector<pair<int, int>> defaultActive = {pair<int, int>}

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
		while (board_input.size() != 16)
		{
			cout << "enter board (16 char): " << endl;
			cin >> board_input;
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

void Boggle::show()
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
					neighbours.push_back(pair<int, int>(indexi, indexj));
				}
			}
		}
	}
	return neighbours;
}

char Boggle::getCell(const int &x, const int &y) const
{
	return board[y][x];
}

bool Boggle::isWordPossible(const string &word) const
{
	vector<pair<int, int>> activeCells;
	vector<pair<int, int>> markedCells;
	for (int y = 0; y < board.size(); y++)
	{
		for (int x = 0; x < board.size(); x++)
		{
			activeCells.push_back(pair<int, int>(x, y));
		}
	}
	return isWordPossible(word, activeCells, markedCells);
}

bool Boggle::isWordPossible(const string &word, const vector<pair<int, int>> &activeCells, vector<pair<int, int>> &markedCells) const
{
	char c = word[0];
	for (pair<int, int> cell : activeCells)
	{
		if (getCell(cell.first, cell.second) == c && find(markedCells.begin(), markedCells.end(), cell) == markedCells.end())
		{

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
	return false;
}
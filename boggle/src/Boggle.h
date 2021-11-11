// This is the .h file you will edit and turn in.
// We have provided a minimal skeleton for you,
// but you must finish it as described in the spec.
// Also remove these comments here and add your own, as well as on the members.
// TODO: remove this comment header and replace it with your own

#ifndef _boggle_h
#define _boggle_h

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;

class Boggle
{
public:
	const string DICTIONARY_FILE = "EnglishWords.dat";
	const int MIN_WORD_LENGTH = 4;
	const int BOARD_SIZE = 4;

	void setupBoard(); // shuffles a new game of Boggle

	vector<pair<int, int>> getNeighbours(const int &x, const int &y) const; // returns the neighbours to the cell

	char getCell(const int &x, const int &y) const; // returns value of board on index [y][x]

	void show(); // prints the board to the console

	bool isWordPossible(const string &word) const;

private:
	vector<vector<char>> board;
	/*
	abcd
	efgh
	ijkl
	mnop
	*/

	bool isWordPossible(const string &word, const vector<pair<int, int>> &activeCells, vector<pair<int, int>> &markedCells) const;
};

#endif

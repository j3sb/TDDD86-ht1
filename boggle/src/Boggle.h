// alges694 och jonbo278
// handles the boggle board and computations on it.


#ifndef _boggle_h
#define _boggle_h

#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include "lexicon.h"

using namespace std;

class Boggle
{
public:
	const string DICTIONARY_FILE = "EnglishWords.dat";
	const int MIN_WORD_LENGTH = 4;
	const int BOARD_SIZE = 4;

	void setupBoardManual(const string &user_input); // shuffles a new game of Boggle
	void setupBoardRandom();						 // shuffles a new game of Boggle

	vector<pair<int, int>> getNeighbours(const int &x, const int &y) const; // returns the neighbours to the cell

	char getCell(const int &x, const int &y) const; // returns value of board on index [y][x]

	void show() const; // prints the board to the console

	bool isWordPossible(const string &word) const; // initializes the recursive of words

	vector<string> getAllPossibleWords(const vector<string> &exceptions, const Lexicon &dictionary) const; // finds all possible words on the board

private:
	vector<vector<char>> board;
	/*
	abcd
	efgh
	ijkl
	mnop
	*/

	bool isWordPossible(const string &word, const vector<pair<int, int>> &activeCells, vector<pair<int, int>> &markedCells) const; // checks if a word is possible

	void getAllPossibleWords(const string &prefix, vector<string> &found_words, const vector<pair<int, int>> &activeCells, vector<pair<int, int>> &markedCells, const Lexicon &dictionary) const; // finds all possible words on the board

	void initBoard();
};

#endif

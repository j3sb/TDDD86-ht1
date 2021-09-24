#include <fstream>
#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <map>
using namespace std;

void gameTick(vector<string>& wordlist, vector <char>& guesses, unsigned int& maxGuesses, const bool& debug, bool& gameEnded);
unsigned int chooseWordSize(const vector<string> dictionary[] );
void printVector(const vector<string>& vect);
void printVector(const vector<char>& vect);
string guessToString(string& word, const vector<char>& guesses);
void partitioning(vector<string>& wordlist, char& guess);
void playGame();
#define FILENAME 	"dictionary.txt"
#define MAXWORDSIZE	29
const string ALPHABET = "abcdefghijklmnopqrstuvwxyz";

int main() {
	char answer = 'y';
	while(answer == 'y'){

	playGame();
	cout << "do you want to play again? [y]es [n]o" << endl;
	cin >> answer;
	}
    
	cout << "adjö staben" << endl;
    return 0;
}

void playGame(){
	    cout << "Welcome to Hangman." << endl;
    ifstream inputFile;
	inputFile.open(FILENAME);
	string line;
	// vector[0] -> l = 1, vector[1] -> l = 2...
	// max word size in dictionary.txt is 29
	vector<string> dictionary[MAXWORDSIZE];
	int max = 0;
	while (getline(inputFile, line)) {
		dictionary[line.size() - 1].push_back(line);
	}
	
	// print dictionary
	/*
	for (int i = 0; i < (sizeof(dictionary)/sizeof(*dictionary)); i++)
	{
		printVector(dictionary[i]);
	}
	*/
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
	while(!gameEnded){
		gameTick(dictionary[wordLength - 1], guesses, maxGuesses, debug, gameEnded);
	}
}

void gameTick(vector<string>& wordlist, vector <char>& guesses, unsigned int& maxGuesses, const bool& debug, bool& gameEnded){
	cout << "Guesses left: " << maxGuesses << endl;
	cout << "Guesses: ";
	printVector(guesses);
	cout << "Game: ";
	string foundLetters = guessToString(wordlist[0], guesses);
	cout << foundLetters << endl;

	if(foundLetters.find("-") == std::string::npos){
		cout << "You win >:(" << endl;
		gameEnded = true;
	}
	else{
		// make a guess
		string currentGuess;
		while(
		(currentGuess.size() != 1 || find(guesses.begin(), guesses.end(), currentGuess[0]) != guesses.end()) ||
		ALPHABET.find(currentGuess) == string::npos){
			cout << "Enter ONE new guess: " << endl;
			cin >> currentGuess;
		}
		guesses.push_back(currentGuess[0]);
		
		partitioning(wordlist, currentGuess[0]);
		// remove guess if wrong letter has been guessed
		if(find(wordlist[0].begin(), wordlist[0].end(), currentGuess[0]) == wordlist[0].end()){
			maxGuesses--;
		}
		if(maxGuesses == 0){
			gameEnded = true;
			cout << "You lost >:) hehe" << endl;
		}
		else{
			if(debug){
				cout << "size of wordlist: " << wordlist.size() << endl;
			}
		}
	}
}

void partitioning(vector<string>& wordlist, char& guess){

	map<string, vector<string>> partitions;
	
	for (int i = 0; i < wordlist.size(); i++)
	{

		string key = "";
		for (int j = 0; j < wordlist[i].size(); j++)
		{
			//cout << wordlist[i][j] << " == " << guess << endl;
			if(wordlist[i][j] == guess){

				key += to_string(j);
			}
		}

		auto partition = partitions.find(key);
		if(partition != partitions.end()){

			partition->second.push_back(wordlist[i]);

			//printVector(partition->second);
		}
		else{
			//partitions.insert(pair<string, vector<string>>(key, {wordlist[i]}));
			partitions[key] = {wordlist[i]};
		}
	}
	
	// get biggest partition
	wordlist = {};
	for (auto it = partitions.begin(); it != partitions.end(); ++it) {
        if(it->second.size() > wordlist.size()){
			wordlist = it->second;
		}
    }
}

string guessToString(string& word, const vector<char>& guesses){
	string temp = "";
	bool token = false;
	for (char& c : word){
		for(vector<char>::const_iterator it = guesses.cbegin(); it != guesses.cend(); ++it){
			if(c == *it){
				temp += c;
				token = true;
			}
		}
		if(!token){
			temp += "-";
		}
		token = false;
	}
	return temp;
}

unsigned int chooseWordSize(const vector<string> dictionary[]){
	unsigned int wordLength;
	cout << "choose a word length" << endl;
	cin >> wordLength;
	if(wordLength > MAXWORDSIZE){
		cout << "word is too long" << endl;
		return chooseWordSize(dictionary);
	}else if(dictionary[wordLength - 1].size() > 0){
		return wordLength;
	}else{
		cout << "there are no words of length " << wordLength << endl;
		return chooseWordSize(dictionary);
	}
	cout << "wtf men how" << endl;
	return chooseWordSize(dictionary);
}

void printVector(const vector<string>& vect){
	cout << "{";
	for(vector<string>::const_iterator it = vect.cbegin(); it != vect.cend(); ++it){
		cout << *it << ",";
	}
    cout << "}" << endl;
}


void printVector(const vector<char>& vect){
	for(vector<char>::const_iterator it = vect.cbegin(); it != vect.cend(); ++it){
		cout << *it << ",";
	}
	cout << endl;
}
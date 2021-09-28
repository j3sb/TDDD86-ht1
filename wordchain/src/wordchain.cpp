// alges694 och jonbo278: Shortest path between 2 words by only changing 1 letter at a time and only using words from the dictionary

#include <fstream>
#include <iostream>
#include <string>
#include <queue>
#include <stack>
#include <unordered_set>
using namespace std;

stack<string> wordChain(const string& start, const string& end, unordered_set<string>& dictionary);
vector<string> getNeighbours(const string& currentWord, unordered_set<string>& dictionary);
string replaceLetter(const string& input, const char& letter, const int& index);
void printVector(const vector<string>& vector);


#define FILENAME "dictionary.txt"

const string ALPHABET = "abcdefghijklmnopqrstuvwxyz";

int main() {
    cout << "Welcome to TDDD86 Word Chain." << endl;
    cout << "If you give me two English words, I will transform the" << endl;
    cout << "first into the second by changing one letter at a time." << endl;
    cout << endl;

	// read text file into an array
    ifstream inputFile;
	inputFile.open(FILENAME);
	string line;
	unordered_set<string> dictionary;
	while (getline(inputFile, line)) {
		dictionary.insert(line);
	}

    inputFile.close();
    
    // Get words from user
    cout << "Please type two words: ";
    string start;
    string end;
    cin >> start;
    cin >> end;
	cout << "start word: " << start << "\nend word: " << end << endl;
	
	stack<string> answer = wordChain(start, end, dictionary);

	while(!answer.empty()){
		cout << answer.top() << " -> ";
		answer.pop();
	}
    

    return 0;
}


// Builds the smallest wordchain with one letter switched between words
stack<string> wordChain(const string& start, const string& end, unordered_set<string>& dictionary){
	// initialise queue
	queue<stack<string>> queue;
	stack<string> initialStack;
	initialStack.push(start);
	queue.push(initialStack);
	
    while(!queue.empty()){
		stack<string> activeStack = queue.front();
        queue.pop();
		if(activeStack.top() == end){
			return activeStack;
		}
		else{
            vector<string> neighbours = getNeighbours(activeStack.top(), dictionary);
			for (int i = 0; i < neighbours.size(); i++)
			{
				stack<string> copyStack = activeStack;
				copyStack.push(neighbours[i]);
				queue.push(copyStack);
			}
        }
    }
}

// returns a vector of all neighbours of the currentWord and removes it from the dictionary
vector<string> getNeighbours(const string& currentWord, unordered_set<string>& dictionary){
	vector<string> potentionalNeighbours;
    
    for (int i = 0; i < currentWord.size(); i++)
	{
		for (int j = 0; j < ALPHABET.size(); j++)
		{
			// prevent duplicates
            if(currentWord[i] != ALPHABET[j]){
				potentionalNeighbours.push_back(replaceLetter(currentWord, ALPHABET[j], i));
			}
		}
	}
	
	vector<string> neighbours;

	for (int i = 0; i < potentionalNeighbours.size(); i++)
	{
		auto it = dictionary.find(potentionalNeighbours[i]);
		if(it != dictionary.end()){
			neighbours.push_back(potentionalNeighbours[i]);
			dictionary.erase(it);
			
			// remove element in constant time complexity
			// move to last element
			potentionalNeighbours[i] = potentionalNeighbours.back();
			// delete last element
			potentionalNeighbours.pop_back();
			continue;
		}
	}

	//printVector(neighbours);
	
	return neighbours;
}

// replaces the char at position index with the char letter
string replaceLetter(const string& input, const char& letter, const int& index){
	string temp = input;

	temp[index] = letter;
	return temp;
}

// print each element in a vector<string>
void printVector(const vector<string>& vect){
	cout << "{";
	for(vector<string>::const_iterator it = vect.cbegin(); it != vect.cend(); ++it){
		cout << *it << ",";
	}
    cout << "}" << endl;
}
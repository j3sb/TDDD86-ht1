// alges694 and jonbo278
// Implementation of Huffman compression and decompression

#include "encoding.h"
#include <queue>

#define NOT_HERE "A"

// creates a map with the frequency of each byte in the file
map<int, int> buildFrequencyTable(istream &input)
{
	map<int, int> freqTable;
	// process words
	char c;
	while (input.get(c))
	{
		freqTable[int(c)]++;
	}
	freqTable[PSEUDO_EOF] = 1;
	return freqTable;
}

// simple structure to compare 2 huffmanNodes
struct huffmanComp
{
	bool operator()(
		HuffmanNode *&a,
		HuffmanNode *&b)
		const noexcept
	{
		return *a < *b;
	}
};

// returns the root of the tree used in huffmanencoding
HuffmanNode *buildEncodingTree(const map<int, int> &freqTable)
{
	// first is the key (char) and second is it's frequency.
	priority_queue<HuffmanNode *, vector<HuffmanNode *>, huffmanComp> queue;
	for (auto element : freqTable)
	{
		queue.push(new HuffmanNode(element.first, element.second, nullptr, nullptr));
	}

	while (queue.size() != 1)
	{
		HuffmanNode *zero = queue.top();
		queue.pop();
		HuffmanNode *one = queue.top();
		queue.pop();

		HuffmanNode *parent = new HuffmanNode(NOT_A_CHAR, zero->count + one->count, zero, one);
		queue.push(parent);
	}
	return queue.top();
}

// prepends s to every value in map
void prepend(const string &s, map<int, string> &map)
{
	auto it = map.begin();
	while (it != map.end())
	{
		it->second.insert(0, s);
		it++;
	}
}

// merges a and b into a
void merge(map<int, string> &a, map<int, string> &b)
{
	for (pair<int, string> el : b)
	{
		a[el.first] = el.second;
	}
}

// Handles a single node
void handleChild(HuffmanNode *&child, string value, map<int, string> &encodingMap)
{
	if (child->isLeaf())
	{
		encodingMap[child->character] = value;
	}
	else
	{
		map<int, string> temp = buildEncodingMap(child);
		prepend(value, temp);
		merge(encodingMap, temp);
	}
}

// map the binary representation of the huffmanTree
map<int, string> buildEncodingMap(HuffmanNode *encodingTree)
{
	map<int, string> encodingMap;

	HuffmanNode *&left = encodingTree->zero;
	handleChild(left, "0", encodingMap);

	HuffmanNode *&right = encodingTree->one;
	handleChild(right, "1", encodingMap);

	return encodingMap;
}

// bits is a string containing only 0's and 1's
void sendBits(const string &bits, obitstream &output)
{
	for (const char &bit : bits)
	{
		output.writeBit(bit - '0');
	}
}

// Write a binary representation into obitstream
void encodeData(istream &input, const map<int, string> &encodingMap, obitstream &output)
{
	char c;
	while (input.get(c))
	{
		sendBits(encodingMap.at(int(c)), output);
	}
	sendBits(encodingMap.at(PSEUDO_EOF), output);
}

// Decodes a binary representation to ostream
void decodeData(ibitstream &input, HuffmanNode *encodingTree, ostream &output)
{
	int bit = input.readBit();
	HuffmanNode *current = encodingTree;
	while (bit != -1)
	{
		if (current->isLeaf())
		{
			char c = current->character;
			int c1 = current->character;
			if (c1 == PSEUDO_EOF)
			{
				return;
			}

			output.put(c);
			current = encodingTree;
		}
		if (bit == 0)
		{
			current = current->zero;
		}
		else
		{
			current = current->one;
		}
		bit = input.readBit();
	}
}


// converts the huffmantree to a binary output for deeper layers
void sendTreeToOutputHelper(const HuffmanNode *root, obitstream &output)
{
	if (root->isLeaf())
	{
		// skip EOF since it is already encoded using it's path in the tree
		if (root->character == PSEUDO_EOF)
		{
			return;
		}
		
		// mark as child
		// save character
		output.writeBit(1);
		output.put(root->character);
	}
	else
	{
		// mark as internal node
		// continues further down the childnodes of the root
		output.writeBit(0);
		sendTreeToOutputHelper(root->zero, output);
		sendTreeToOutputHelper(root->one, output);
	}
}

// converts the huffmantree to a binary output and EOF to corresponding path in tree
void sendTreeToOutput(const HuffmanNode *root, string EOFencoding, obitstream &output)
{
	// encode EOF's path in the tree
	// fill start with 0s
	for (int i = 0; i < 8 - EOFencoding.length(); i++)
	{
		output.writeBit(0);
	}
	// mark start of path
	output.writeBit(1);
	// send path
	sendBits(EOFencoding, output);
	
	// encode the rest sequentially
	sendTreeToOutputHelper(root, output);
}

// compresses a file using huffmanencoding
void compress(istream &input, obitstream &output)
{
	map<int, int> freqTable = buildFrequencyTable(input);
	input.clear();			  // removes any current eof/failure flags
	input.seekg(0, ios::beg); // tells the stream to seek back to the beginning
	HuffmanNode *encodingTree = buildEncodingTree(freqTable);

	map<int, string> encodingMap = buildEncodingMap(encodingTree);

	sendTreeToOutput(encodingTree, encodingMap[PSEUDO_EOF], output);

	encodeData(input, encodingMap, output);
}


// Creates a Huffmantree from binary input
HuffmanNode *reconstructTreeHelper(ibitstream &input, string EOFpos)
{
	HuffmanNode *root;

	// found EOF node
	if(EOFpos.size() == 0){
		root = new HuffmanNode(PSEUDO_EOF, NULL, NULL, NULL);
		return root;
	}

	// normal sequential tree decoding
	int bit = input.readBit();
	if (bit == 0)
	{
		if (EOFpos != NOT_HERE)
		{
			// update eof for right child
			if (EOFpos[0] == '0')
			{
				root = new HuffmanNode(NOT_A_CHAR, NULL, reconstructTreeHelper(input, EOFpos.erase(0, 1)), reconstructTreeHelper(input, NOT_HERE));
			}
			else
			{
				root = new HuffmanNode(NOT_A_CHAR, NULL, reconstructTreeHelper(input, NOT_HERE), reconstructTreeHelper(input, EOFpos.erase(0, 1)));
			}
		}
		else
		{
			// "normal" case
			root = new HuffmanNode(NOT_A_CHAR, NULL, reconstructTreeHelper(input, NOT_HERE), reconstructTreeHelper(input, NOT_HERE));
		}
	}
	else
	{
		// leaf node
		char c;
		input.get(c);
		root = new HuffmanNode(c, NULL, NULL, NULL);
	}

	return root;
}

HuffmanNode *reconstructTree(ibitstream &input)
{
	HuffmanNode *root;

	// read first 9 bits to reconstruct EOFpos
	int count = 0;
	while (input.readBit() != 1)
		count++;

	string EOFpos;
	for (int i = count; i < 8; i++)
	{
		int bit = input.readBit();
		EOFpos += bit + '0';
	}

	root = reconstructTreeHelper(input, EOFpos);

	return root;
}

// decompresses a file that has been compressed with the compress function
void decompress(ibitstream &input, ostream &output)
{
	HuffmanNode *encodingTree = reconstructTree(input);

	decodeData(input, encodingTree, output);
}

// deletes every node in a post-traversal manner
void freeTree(HuffmanNode *node)
{
	if (!node->isLeaf())
	{
		freeTree(node->zero);
		freeTree(node->one);
	}
	delete node;
}

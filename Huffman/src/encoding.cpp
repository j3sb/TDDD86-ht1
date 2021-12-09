// alges694 and jonbo278

#include "encoding.h"
#include <queue>

map<int, int> buildFrequencyTable(istream &input)
{
	map<int, int> freqTable;
	// process words
	char c;
	while (input.get(c))
	{
		freqTable[int(c)]++;
	}
	freqTable[PSEUDO_EOF] = 1; // freqTable[PSEUDO_EOF]++;
	return freqTable;
}

struct secondComp
{
	constexpr bool operator()(
		pair<int, int> const &a,
		pair<int, int> const &b)
		const noexcept
	{
		return a.second > b.second;
	}
};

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

void prepend(const string &s, map<int, string> &map)
{
	auto it = map.begin();
	while (it != map.end())
	{
		it->second.insert(0, s);
		it++;
	}
}

void merge(map<int, string> &a, map<int, string> &b)
{
	for (pair<int, string> el : b)
	{
		a[el.first] = el.second;
	}
}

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

map<int, string> buildEncodingMap(HuffmanNode *encodingTree)
{
	map<int, string> encodingMap;

	HuffmanNode *&left = encodingTree->zero;
	handleChild(left, "0", encodingMap);

	HuffmanNode *&right = encodingTree->one;
	handleChild(right, "1", encodingMap);

	return encodingMap;
}

void sendBits(const string &bits, obitstream &output)
{
	for (const auto &bit : bits)
	{
		output.writeBit(bit - '0');
	}
}

void encodeData(istream &input, const map<int, string> &encodingMap, obitstream &output)
{
	char c;
	while (input.get(c) && c != EOF)
	{
		sendBits(encodingMap.at(int(c)), output);
	}
	sendBits(encodingMap.at(PSEUDO_EOF), output);
}

void decodeData(ibitstream &input, HuffmanNode *encodingTree, ostream &output)
{
	int bit = input.readBit();
	HuffmanNode *current = encodingTree;
	while (bit != -1)
	{
		if (current->isLeaf())
		{
			char c = current->character;
			// if(c == PSEUDO_EOF){
			// 	// output.put(EOF);
			// 	return;
			// }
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

void mapToString(const map<int, int> &map, string &output)
{
	output.append("{");
	auto it = map.begin();
	while (it != map.end())
	{
		output.append(to_string(it->first));
		output.append(":");
		output.append(to_string(it->second));

		it++;
		if (it != map.end())
		{
			output.append(",");
		}
	}
	output.append("}");
}

void compress(istream &input, obitstream &output)
{
	map<int, int> freqTable = buildFrequencyTable(input);
	input.clear();			  // removes any current eof/failure flags
	input.seekg(0, ios::beg); // tells the stream to seek back to the beginning
	HuffmanNode *encodingTree = buildEncodingTree(freqTable);
	map<int, string> encodingMap = buildEncodingMap(encodingTree);

	string stringMap;
	mapToString(freqTable, stringMap);

	for (const char &el : stringMap)
	{
		output.put(el);
	}

	encodeData(input, encodingMap, output);
}

void decompress(ibitstream &input, ostream &output)
{
	// recreate freqTable
	map<int, int> freqTable;
	char c;

	string value;
	string freq;
	input.get(c);
	while (c != '}')
	{
		value = "";
		freq = "";
		while (input.get(c) && c != ':')
		{
			value += c;
		}
		while (input.get(c) && (c != ',' && c != '}'))
		{
			freq += c;
		}
		freqTable[stoi(value)] = stoi(freq);
	}
	HuffmanNode *encodingTree = buildEncodingTree(freqTable);

	decodeData(input, encodingTree, output);
}

void freeTree(HuffmanNode *node)
{
	// TODO: implement this function
}

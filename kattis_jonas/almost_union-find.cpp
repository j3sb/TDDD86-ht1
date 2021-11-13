// completes all the tests in 1.2-1.3 seconds

#include <iostream>
#include <unordered_set>
#include <vector>
#include <iterator>

using namespace std;

void print(vector<unordered_set<long long>> list, vector<long long> where)
{
	for (size_t i = 0; i < list.size(); i++)
	{
		cout << "{";
		std::copy(list[i].begin(),
				  list[i].end(),
				  std::ostream_iterator<long long>(std::cout, ","));
		cout << "},";
	}
	cout << endl;
	cout << "{";
	for (size_t i = 0; i < where.size(); i++)
	{
		cout << where[i] << ", ";
	}
	cout << "}" << endl;
}

int main(void)
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	
	// list of sets
	vector<unordered_set<long long>> list;
	// keeps track of where which number is in list
	vector<long long> where;
	long long a, b, c;
	long long n, m;

	while (cin >> n >> m)
	{
		// init
		where.clear();
		list.clear();
		where.push_back(-1);
		for (long long i = 1; i <= n; i++)
		{
			unordered_set<long long> temp;
			temp.insert(i);
			list.push_back(temp);
			where.push_back(i - 1);
		}
		//print(list, where);

		while(m--)
		{
			cin >> a >> b;
			if (a == 1)
			{
				cin >> c;

				if (where[b] == where[c])
				{
					continue;
				}

				unordered_set<long long> *first;
				first = &list[where[b]];

				unordered_set<long long> *second;
				second = &list[where[c]];

				// choose shortest for fastest copying
				if (first->size() >= second->size())
				{
					for (const auto &el : *second)
					{
						first->insert(el);
						where[el] = where[b];
					}

					second->clear();
				}
				else
				{
					for (const auto &el : *first)
					{
						second->insert(el);
						where[el] = where[c];
					}

					first->clear();
				}
			}
			else if (a == 2)
			{
				cin >> c;

				if (where[b] == where[c])
				{
					continue;
				}

				unordered_set<long long> *first;
				first = &list[where[b]];

				auto el = first->find(b);
				first->erase(el);

				unordered_set<long long> *second;
				second = &list[where[c]];

				second->insert(b);
				where[b] = where[c];
			}
			else if (a == 3)
			{
				// calc sum
				long long sum = 0;
				for (const auto &val : list[where[b]])
				{
					sum += val;
				}
				cout << list[where[b]].size() << " " << sum << endl;
			}
			//print(list, where);
		}
	}
}
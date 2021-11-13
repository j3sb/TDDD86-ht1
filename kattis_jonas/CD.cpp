#include <iostream>
#include <unordered_set>

using namespace std;

int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	unordered_set<int> saved;
	int a, b;
	while (cin >> a >> b)
	{
		if (a == 0 && b == 0)
		{
			return 0;
		}
		
		// reset
		int count = 0;
		saved.clear();

		// a
		for (int i = 0; i < a; i++)
		{
			int n;
			cin >> n;
			saved.insert(n);
		}

		// b
		for (int i = 0; i < b; i++)
		{
			int n;
			cin >> n;
			if (saved.find(n) != saved.end())
			{
				count++;
			}
		}
		cout << count << '\n';
	}
}
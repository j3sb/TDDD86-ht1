#include <iostream>
#include <vector>

using namespace std;

int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	int values[1000000];

	int n;
	cin >> n;
	int last_value = 0;
	int swaps_needed = 0;
	while (n--)
	{
		int value;
		cin >> value;

		if (value < last_value)
		{
			swaps_needed++;
		}
		else
		{
			last_value = value;
		}
	}
	cout << swaps_needed;
}
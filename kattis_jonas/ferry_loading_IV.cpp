#include <iostream>
#include <vector>

using namespace std;

int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);

	int test_cases;
	cin >> test_cases;
	for (int i = 0; i < test_cases; i++)
	{
		int l, m;
		cin >> l >> m;
		l *= 100; // convert to cm

		vector<int> left, right;
		for (int j = 0; j < m; j++)
		{
			int length;
			string side;
			cin >> length >> side;
			if (side[0] == 'l')
			{
				left.push_back(length);
			}
			else
			{
				right.push_back(length);
			}
		}

		int loads_left = 0;
		int space_left = 0;
		for (int car_length : left)
		{
			if (space_left - car_length > 0)
			{
				space_left -= car_length;
			}
			else
			{
				loads_left++;
				space_left = l - car_length;
			}
		}

		int loads_right = 0;
		space_left = 0;
		for (int car_length : right)
		{
			if (space_left - car_length > 0)
			{
				space_left -= car_length;
			}
			else
			{
				loads_right++;
				space_left = l - car_length;
			}
		}

		int crosses_left = loads_left * 2 - 1;
		int crosses_right = loads_right * 2;

		if (crosses_left < 0)
		{
			crosses_left = 0;
		}

		if (crosses_left < crosses_right)
		{
			cout << crosses_right << endl;
		}
		else
		{
			cout << crosses_left << endl;
		}
	}
}
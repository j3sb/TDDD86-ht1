#include <iostream>
#include <vector>

using namespace std;

int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	int case_no = 1;
	int values_amount;
	while (cin >> values_amount)
	{
		int values[values_amount];
		for (int i = 0; i < values_amount; i++)
		{
			int a;
			cin >> a;
			values[i] = a;
		}

		cout << "Case " << case_no << ":\n";
		case_no++;

		int sums_amount;
		cin >> sums_amount;
		for (int i = 0; i < sums_amount; i++)
		{
			int result;
			cin >> result;
			unsigned int best_diff = -1;
			int best_sum;
			for (int a = 0; a < values_amount - 1; a++)
			{
				for (int b = a + 1; b < values_amount; b++)
				{
					int sum = values[a] + values[b];
					int difference = sum - result;
					if (difference < 0)
					{
						difference *= -1;
					}
					if (difference < best_diff)
					{
						best_sum = sum;
						best_diff = difference;
					}
				}
			}
			cout << "Closest sum to " << result << " is " << best_sum << ".\n";
		}
	}
}
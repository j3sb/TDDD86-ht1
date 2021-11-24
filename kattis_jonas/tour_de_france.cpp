#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main()
{

	//ios_base::sync_with_stdio(false);
	//cin.tie(NULL);

	int front, back;
	while (cin >> front >> back)
	{
		vector<double> front_gears;
		vector<double> ratios;
		for (int i = 0; i < front; i++)
		{
			double gear;
			cin >> gear;
			front_gears.push_back(gear);
		}

		for (int i = 0; i < back; i++)
		{
			double back_gear;
			cin >> back_gear;
			for (int gear : front_gears)
			{
				double ratio = gear / back_gear;
				ratios.push_back(ratio);
			}
		}
		sort(ratios.begin(), ratios.end());

		double biggest_spread = 1;
		for (int i = 1; i < ratios.size(); i++)
		{
			double spread = ratios[i] / ratios[i - 1];
			if (spread > biggest_spread)
			{
				biggest_spread = spread;
			}
		}

		printf("%.2f\n", biggest_spread);
	}
}
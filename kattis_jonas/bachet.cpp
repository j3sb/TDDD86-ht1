#include <iostream>

using namespace std;

int main()
{
	ios_base::sync_with_stdio(false);
	cin.tie(NULL);
	bool win[1000000];
	win[0] = false;
	int numbers[10];
	int n;
	while (cin >> n)
	{
		int m;
		cin >> m;
		int a;
		for (int i = 0; i < m; i++)
		{
			cin >> a;
			numbers[i] = a;
		}
		int result;
		for (int i = 1; i <= n; i++)
		{
			for (int j = 0; j < m; j++)
			{
				result = i - numbers[j];
				if (result >= 0)
				{
					if (!win[result])
					{
						win[i] = true;
						goto next;
					}
				}
			}
			win[i] = false;
		next:;
		}
		if (win[n])
		{
			cout << "Stan wins\n";
		}
		else
		{
			cout << "Ollie wins\n";
		}
	}
}
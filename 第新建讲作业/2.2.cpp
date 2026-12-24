#include<iostream>
using namespace std;
int main()
{
	int x;
	cin >> x;
	bool last = true;
	for(int i=2; i<=x/2; i++)
	{
		if (x % i == 0)
			last = false;
		else
			0;
	}
	cout << "last=" << last << endl;
	return 0;
}
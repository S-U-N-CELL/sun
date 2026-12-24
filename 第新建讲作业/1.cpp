#include<iostream>
using namespace std;

int main()
{
	unsigned short int a, b;
	int last;
	cin >> a >> b;
	if (b != 0)
	{
		last= a / b;
	}
	else
		last= -1;
	cout << "The result of division is: " << last << endl;
	return 0;
}


#include<iostream>
using namespace std;
int main()
{
	while (true)
	{
		int n;
		cin >> n;
		if (n == 0)
			break;
		else
			cout << "Fibonacci(" << n << ") = ";
	int F[100];
	F[1] = 1;
	F[2] = 1;
	F[n] = F[n - 1] + F[n - 2];
	cout << F[n];
	return 0;

}
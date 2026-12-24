#include<iostream>
using namespace std;
int yin()
{
	int a, b;
	int r;
	cout << "Enter two numbers : ";
	cin >> a >> b;
	int m = a, n = b;
	while (n != 0)
	{
		r = m % n;
		m = n;
		n = r;
	}
	return m;
 }	
int bei()
{
	int a, b;
	int r;
	cout << "Enter two numbers : ";
	cin >> a >> b;
	int m = a, n = b;
	while (n != 0)
	{
		r = m % n;
		m = n;
		n = r;
	}
	return (a * b) / m;
}
int main()
{
	int c;
	cout << "Enter 1 for GCD and 2 for LCM : ";
	cin >> c;
	if (c == 1)
		cout << "GCD is : " << yin() << endl;
	else if (c == 2)
		cout << "LCM is : " << bei() << endl;
	else
		cout << "Invalid input" << endl;
	return 0;
}
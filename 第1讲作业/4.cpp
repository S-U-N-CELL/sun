/*
 * 第1讲作业 - 题号 4
 * 题目：水仙花数（三位数的各位数字立方和等于自身）
 */

#include <iostream>
using namespace std;

int main()
{
	int i;
	for (i = 100;i <= 999;i++)
	{
		int a, b, c;
		a = i / 100;
		b = i / 10 % 10;
		c = i % 10;
		if (i == a * a * a + b * b * b + c * c * c)
		{
			cout << i << endl;
		}
	}
	return 0;
}
/*
 * 第1讲作业 - 题号 1
 * 题目：企业利润奖金计算（分段计算不同利润率）
 */

#include <iostream>
using namespace std;
int main()
{
	double profit;
	double bonus = 0;
	cout << "请输入当月利润：";
	cin >> profit;
	if(profit<=100000)
	{
		bonus = profit * 0.1;
	}
	else if (profit <= 200000)
	{
		bonus = 100000 * 0.1 + (profit - 100000) * 0.075;
	}
	else if (profit <= 400000)
	{
		bonus = 100000 * 0.1 + 100000 * 0.075 + (profit - 200000) * 0.05;
	}
	else if (profit <= 600000)
	{
		bonus = 100000 * 0.1 + 100000 * 0.075 + 200000 * 0.05 + (profit - 400000) * 0.03;
	}
	else if (profit <= 1000000)
	{
		bonus = 100000 * 0.1 + 100000 * 0.075 + 200000 * 0.05 + 200000 * 0.03 + (profit - 600000) * 0.015;
	}
	else
	{
		bonus = 100000 * 0.1 + 100000 * 0.075 + 200000 * 0.05 + 200000 * 0.03 + 400000 * 0.015 + (profit - 1000000) * 0.01;
	}
	cout << "当月奖金为：" << bonus << endl;
	return 0;
}
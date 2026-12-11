/*
 * 第1讲作业 - 题号 3
 * 题目：回文字符串判断
 */

#include<iostream>
#include<string>
using namespace std;
int main()
{
	string s;
	cin >> s;
	int len = s.size();
	bool flag = true;
	for (int i = 0; i < len / 2; i++)
	{
		if (s[i] != s[len - 1 - i])
		{
			flag = false;
			break;
		}
	}
		if(flag)
			cout<<"yes"<<endl;
		else
			cout<<"no"<<endl;
		return 0;
}	
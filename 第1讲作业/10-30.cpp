/*
 * 第1讲作业 - 题号 10-30
 * 题目：两数相除函数 chu()，除数为 0 返回 -1
 */

#include<iostream>
using namespace std;
int chu(short int x, short int y) 
{
    if (y != 0)
    {
        cout<<x / y;
        return 0;
    }
    else
    {
        cout << -1<< endl;
        return 0;
    }
}
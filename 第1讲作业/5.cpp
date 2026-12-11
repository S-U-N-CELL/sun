/*
 * 第1讲作业 - 题号 5
 * 题目：数列求和（如 1+11+111+...）
 */

#include <iostream>
using namespace std;

int main()
{
    int n, a;
    cin >> n >> a;
    int sum = 0;
    int item = 0; 
    for (int i = 0; i < n; i++)
    {
        item = item * 10 + a;
        sum = sum + item;
    }
    cout << sum << endl;
    return 0;
}
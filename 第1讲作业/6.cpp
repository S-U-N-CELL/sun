/*
 * 第1讲作业 - 题号 6
 * 题目：输出九九乘法表
 */

#include <iostream>
using namespace std;

int main()
{
    for (int i = 1; i <= 9; i++)       // i 代表行（第一个数）
    {
        for (int j = 1; j <= i; j++)   // j 代表列（第二个数），j不超过i，避免重复
        {
            cout << j << "*" << i << "=" << i * j << "\t";
        }
        cout << endl;   // 一行结束换行
    }
    return 0;
}
/*
 * 第1讲作业 - 题号 8
 * 题目：猴子吃桃问题（倒推）
 */

#include <iostream>
using namespace std;

int main()
{
    int peach = 1;  // 第10天剩下1个
    // 倒推9次，算出第一天
    for (int i = 9; i >= 1; i--)
    {
        peach = (peach + 1) * 2;
    }
    cout << "第一天摘的桃子数量：" << peach << endl;
    return 0;
}

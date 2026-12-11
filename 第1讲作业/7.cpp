/*
 * 第1讲作业 - 题号 7
 * 题目：兔子繁殖问题（斐波那契数列）
 */

#include <iostream>
using namespace std;
int main()
{
    int f1 = 1, f2 = 1;
    int next;
    cout << "第1个月：" << f1 << "对" << endl;
    cout << "第2个月：" << f2 << "对" << endl;
    for (int i = 3; i <= 20; i++)
    {
        next = f1 + f2;
        cout << "第" << i << "个月：" << next << "对" << endl;
        f1 = f2;
        f2 = next;
    }
    return 0;
}
/*
 * 第6讲作业 - 题号 6-22
 * 题目：编写函数 void reverse(string &s)，用递归函数使字符串 s 倒序。
 */

#include <iostream>
#include <string>
using namespace std;

// 递归辅助函数：交换 s[left] 与 s[right]，再处理中间部分
void reverseRec(string &s, int left, int right)
{
    if (left >= right)      // 递归终止条件
        return;

    char temp = s[left];
    s[left] = s[right];
    s[right] = temp;

    reverseRec(s, left + 1, right - 1);
}

void reverse(string &s)
{
    reverseRec(s, 0, static_cast<int>(s.length()) - 1);
}

int main()
{
    string s;

    cout << "请输入一个字符串：";
    cin >> s;

    cout << "原字符串：" << s << endl;
    reverse(s);
    cout << "倒序之后：" << s << endl;

    return 0;
}

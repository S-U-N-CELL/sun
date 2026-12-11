/*
 * 第6讲作业 - 题号 6-21
 * 题目：编写一个函数，统计一条英文句子中字母的个数，
 *       在主程序中实现输入输出。
 */

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

// 统计英文句子中字母的个数
int countLetters(const string &s)
{
    int count = 0;
    for (size_t i = 0; i < s.length(); ++i)
    {
        if (isalpha(static_cast<unsigned char>(s[i])))
            ++count;
    }
    return count;
}

int main()
{
    string sentence;

    cout << "请输入一条英文句子：";
    getline(cin, sentence);

    cout << "句子中字母的个数为：" << countLetters(sentence) << endl;

    return 0;
}

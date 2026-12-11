/*
 * 第4讲作业 - 题号 4-14
 * 题目：定义一个 Tree（树）类，有成员 ages（树龄），
 *       成员函数 grow(int years) 对 ages 加上 years，
 *       age() 显示 Tree 对象的 ages 值。
 */

#include <iostream>
using namespace std;

class Tree
{
private:
    int ages;

public:
    Tree(int a = 0) : ages(a) {}

    void grow(int years)
    {
        ages += years;
    }

    void age() const
    {
        cout << "树龄 = " << ages << " 年" << endl;
    }
};

int main()
{
    Tree t(5);
    cout << "初始状态：";
    t.age();

    t.grow(3);
    cout << "生长 3 年后：";
    t.age();

    return 0;
}

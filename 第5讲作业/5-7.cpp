/*
 * 第5讲作业 - 题号 5-7
 * 题目：定义一个 Cat 类，拥有静态数据成员 numOfCats，记录 Cat 的个体数目；
 *       静态成员函数 getNumOfCats()，读取 numOfCats。
 *       设计程序测试这个类，体会静态数据成员和静态成员函数的用法。
 */

#include <iostream>
using namespace std;

class Cat
{
private:
    static int numOfCats;   // 静态数据成员：所有对象共享

public:
    Cat()
    {
        ++numOfCats;
    }

    Cat(const Cat &other)
    {
        ++numOfCats;
    }

    ~Cat()
    {
        --numOfCats;
    }

    static int getNumOfCats()   // 静态成员函数
    {
        return numOfCats;
    }
};

// 静态数据成员必须在类外初始化
int Cat::numOfCats = 0;

int main()
{
    cout << "初始猫的数量：" << Cat::getNumOfCats() << endl;

    Cat c1, c2;
    cout << "创建 c1、c2 后：" << Cat::getNumOfCats() << endl;

    Cat c3(c1);
    cout << "复制创建 c3 后：" << Cat::getNumOfCats() << endl;

    {
        Cat c4;
        cout << "创建 c4 后：" << Cat::getNumOfCats() << endl;
    }
    cout << "c4 离开作用域后：" << Cat::getNumOfCats() << endl;

    return 0;
}

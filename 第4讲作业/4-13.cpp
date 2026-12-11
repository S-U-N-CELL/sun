/*
 * 第4讲作业 - 题号 4-13
 * 题目：定义一个 Circle 类，有数据成员 radius（半径），
 *       成员函数 getArea() 计算圆的面积。构造一个 Circle 的对象进行测试。
 */

#include <iostream>
using namespace std;

const double PI = 3.141592653589793;

class Circle
{
private:
    double radius;

public:
    Circle(double r = 0) : radius(r) {}

    double getArea() const
    {
        return PI * radius * radius;
    }

    void show() const
    {
        cout << "半径 = " << radius << ", 面积 = " << getArea() << endl;
    }
};

int main()
{
    Circle c(5.0);
    c.show();

    return 0;
}
